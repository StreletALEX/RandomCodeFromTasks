USE StackOverflow2013;
GO
-- stergem view-ul daca exista deja, ca scriptul sa poata fi rulat din nou
IF OBJECT_ID(N'dbo.vw_ActivityPerHalfHour', N'V') IS NOT NULL
    DROP VIEW dbo.vw_ActivityPerHalfHour;
GO

-- ============================================================
-- VIEW 6: Activitatea comunitatii pe intervale de 30 de minute,
-- intr-un singur tabel: intrebari + raspunsuri + comentarii.
-- In PowerBI:
--   * line chart - activitatea totala (comentarii) per interval;
--   * clustered bar chart - intrebari vs raspunsuri per interval
--     (la ce ora se scriu intrebarile si la ce ora se raspunde).
-- ============================================================
CREATE VIEW dbo.vw_ActivityPerHalfHour
AS
WITH
-- Blocul 1: generam cele 48 de intervale (00:00 ... 23:30), ca cele
-- goale sa apara cu 0 si ora sa fie ordonata corect in grafic.
Slots AS (
    SELECT 0 AS SlotMinutes
    UNION ALL
    SELECT SlotMinutes + 30
    FROM Slots
    WHERE SlotMinutes < 1410
),
-- Blocul 2: intrebarile si raspunsurile pe fiecare interval de 30 min.
PostsBySlot AS (
    SELECT
        (DATEPART(HOUR, CreationDate) * 60
       + DATEPART(MINUTE, CreationDate)) / 30 * 30 AS SlotMinutes,
        SUM(CASE WHEN PostTypeId = 1 THEN 1 ELSE 0 END) AS Questions,
        SUM(CASE WHEN PostTypeId = 2 THEN 1 ELSE 0 END) AS Answers
    FROM dbo.Posts
    GROUP BY
        (DATEPART(HOUR, CreationDate) * 60
       + DATEPART(MINUTE, CreationDate)) / 30 * 30
),
-- Blocul 3: comentariile pe interval (reutilizam view-ul din Lab3).
CommentsBySlot AS (
    SELECT SlotMinutes, NumberOfComments
    FROM dbo.vw_CommentsPerHalfHour
)
-- Rezultatul: un rand per interval, toate cele 3 tipuri de activitate.
-- Eticheta "HH:MM - HH:MM" e aceeasi ca in view-ul din Lab3.
SELECT
    s.SlotMinutes,
    RIGHT('0' + CONVERT(varchar(2),  s.SlotMinutes / 60), 2)
    + ':' +
    RIGHT('0' + CONVERT(varchar(2),  s.SlotMinutes % 60), 2)
    + ' - ' +
    RIGHT('0' + CONVERT(varchar(2), (s.SlotMinutes + 30) / 60), 2)
    + ':' +
    RIGHT('0' + CONVERT(varchar(2), (s.SlotMinutes + 30) % 60), 2) AS [Interval],
    ISNULL(p.Questions, 0) AS Questions,
    ISNULL(p.Answers, 0)   AS Answers,
    ISNULL(c.NumberOfComments, 0) AS Comments
FROM Slots s
LEFT JOIN PostsBySlot p ON p.SlotMinutes = s.SlotMinutes
LEFT JOIN CommentsBySlot c ON c.SlotMinutes = s.SlotMinutes;
GO
