USE StackOverflow2013;
GO

-- stergem view-ul daca exista deja
IF OBJECT_ID(N'dbo.vw_UserAccountAgeDistribution', N'V') IS NOT NULL
    DROP VIEW dbo.vw_UserAccountAgeDistribution;
GO

CREATE VIEW dbo.vw_UserAccountAgeDistribution
AS
WITH
-- Blocul 1: data de referinta = ultima activitate din baza (ultimul post creat),
-- fata de care se masoara varsta fiecarui cont.
RefDate AS (
    SELECT MAX(CreationDate) AS RefDate
    FROM dbo.Posts
),
-- Blocul 2: varsta in ani (luni impartite la 12, impartire intreaga ca in Lab1)
-- plus coloanele de comportament luate din Users.
Ages AS (
    SELECT
        u.Id,
        u.Reputation,
        u.UpVotes,
        u.DownVotes,
        DATEDIFF(month, u.CreationDate, r.RefDate) / 12 AS AccountAgeYears
    FROM dbo.Users u
    CROSS JOIN RefDate r
)
-- Blocul 3: grupam pe ani si calculam procentul din totalul userilor
-- (fereastra SUM(...) OVER() = totalul, fara a mai face al doilea query).
SELECT
    AccountAgeYears,
    COUNT(*)                                                        AS NumberOfUsers,
    CAST(100.0 * COUNT(*) / SUM(COUNT(*)) OVER () AS decimal(5,2))  AS PctOfAllUsers,
    AVG(CAST(Reputation AS decimal(12,2)))                          AS AvgReputation,
    MIN(Reputation)                                                 AS MinReputation,
    MAX(Reputation)                                                 AS MaxReputation,
    AVG(CAST(UpVotes   AS decimal(12,2)))                           AS AvgUpVotes,
    AVG(CAST(DownVotes AS decimal(12,2)))                           AS AvgDownVotes
FROM Ages
GROUP BY AccountAgeYears;
GO
