USE StackOverflow2013;
GO
-- stergem view-ul daca exista deja, ca scriptul sa poata fi rulat din nou
IF OBJECT_ID(N'dbo.vw_CommentsPerHalfHour', N'V') IS NOT NULL
    DROP VIEW dbo.vw_CommentsPerHalfHour;
GO

CREATE VIEW dbo.vw_CommentsPerHalfHour
AS
WITH



-- Blocul 1: genereaza cele 48 de sloturi de 30 de minute (00:00 ... 23:30).
-- Avem nevoie de ele ca si intervalele goale sa apara cu 0, nu cu NULL.
Slots AS (
    SELECT 0 AS SlotMinutes                    -- incepem la 00:00
    UNION ALL
    SELECT SlotMinutes + 30                    -- adaugam cate 30 de minute
    FROM Slots
    WHERE SlotMinutes < 1410                   -- ne oprim la 23:30
),
-- Blocul 2: agrega toate comentariile pe slot de 30 de minute:
-- cate mesaje, cati autori distincti, cat de lungi sunt in medie.
SlotStats AS (
    SELECT
        (DATEPART(HOUR, CreationDate) * 60
       + DATEPART(MINUTE, CreationDate)) / 30 * 30 AS SlotMinutes,
        COUNT(*)                              AS NumberOfComments,
        COUNT(DISTINCT UserId)                AS DistinctAuthors,
        AVG(CAST(LEN(Text) AS decimal(10,2))) AS AvgCommentLength
    FROM dbo.Comments
    GROUP BY
        (DATEPART(HOUR, CreationDate) * 60
       + DATEPART(MINUTE, CreationDate)) / 30 * 30
),
-- Blocul 3: totalul comentariilor, pentru calculul procentului din zi.
Totals AS (
    SELECT SUM(NumberOfComments) AS TotalComments
    FROM SlotStats
)
-- Blocul 4: leaga sloturile de statistici (LEFT JOIN, ca sloturile goale
-- sa ramana in lista) si formateaza eticheta "HH:MM - HH:MM".
-- SlotMinutes se pastreaza ca cheie de sortare pentru grafic.
SELECT
    s.SlotMinutes,
    RIGHT('0' + CONVERT(varchar(2),  s.SlotMinutes / 60), 2)
    + ':' +
    RIGHT('0' + CONVERT(varchar(2),  s.SlotMinutes % 60), 2)
    + ' - ' +
    RIGHT('0' + CONVERT(varchar(2), (s.SlotMinutes + 30) / 60), 2)
    + ':' +
    RIGHT('0' + CONVERT(varchar(2), (s.SlotMinutes + 30) % 60), 2) AS [Interval],
    ISNULL(st.NumberOfComments, 0)                                  AS NumberOfComments,
    ISNULL(st.DistinctAuthors, 0)                                   AS DistinctAuthors,
    st.AvgCommentLength                                             AS AvgCommentLength,
    CAST(100.0 * ISNULL(st.NumberOfComments, 0) / t.TotalComments AS decimal(5,2)) AS ShareOfDayPct
FROM Slots s
LEFT JOIN SlotStats st ON st.SlotMinutes = s.SlotMinutes
CROSS JOIN Totals t;
GO
