USE StackOverflow2013;
GO

-- stergem view-ul daca exista deja
IF OBJECT_ID(N'dbo.vw_CommunityActivityByWeekday', N'V') IS NOT NULL
    DROP VIEW dbo.vw_CommunityActivityByWeekday;
GO

CREATE VIEW dbo.vw_CommunityActivityByWeekday
AS
WITH
-- Blocul 1: cele 7 zile ale saptamanii (0 = Luni ... 6 = Duminica).
Days AS (
    SELECT 0 AS DayIndex UNION ALL SELECT 1 UNION ALL SELECT 2 UNION ALL SELECT 3
    UNION ALL SELECT 4 UNION ALL SELECT 5 UNION ALL SELECT 6
),
-- Blocul 2: intrebari (PostTypeId = 1) si raspunsuri (PostTypeId = 2)
-- grupate pe zi a saptamanii.
PostStats AS (
    SELECT
        DATEDIFF(day, 0, CreationDate) % 7 AS DayIndex,
        SUM(CASE WHEN PostTypeId = 1 THEN 1 ELSE 0 END) AS Questions,
        SUM(CASE WHEN PostTypeId = 2 THEN 1 ELSE 0 END) AS Answers,
        COUNT(*)                                        AS TotalPosts
    FROM dbo.Posts
    GROUP BY DATEDIFF(day, 0, CreationDate) % 7
),
-- Blocul 3: comentarile pe zilele saptamanii.
CommentStats AS (
    SELECT
        DATEDIFF(day, 0, CreationDate) % 7 AS DayIndex,
        COUNT(*) AS Comments
    FROM dbo.Comments
    GROUP BY DATEDIFF(day, 0, CreationDate) % 7
),
-- Blocul 4: voturile pozitive si negative pe zile
-- (VoteTypeId: 2 = upvote, 3 = downvote).
VoteStats AS (
    SELECT
        DATEDIFF(day, 0, CreationDate) % 7 AS DayIndex,
        SUM(CASE WHEN VoteTypeId = 2 THEN 1 ELSE 0 END) AS UpVotes,
        SUM(CASE WHEN VoteTypeId = 3 THEN 1 ELSE 0 END) AS DownVotes
    FROM dbo.Votes
    GROUP BY DATEDIFF(day, 0, CreationDate) % 7
)
-- Blocul 5: unim toate sursele pe aceleasi 7 randuri si adaugam metrici
-- derivate: NetVotes (up - down) si UpvoteSharePct (procentul de voturi
-- pozitive din totalul voturilor pe acea zi).
SELECT
    d.DayIndex,
    CASE d.DayIndex
        WHEN 0 THEN 'Monday'    WHEN 1 THEN 'Tuesday'  WHEN 2 THEN 'Wednesday'
        WHEN 3 THEN 'Thursday'  WHEN 4 THEN 'Friday'   WHEN 5 THEN 'Saturday'
        ELSE 'Sunday'
    END AS DayName,
    ISNULL(p.Questions, 0) AS Questions,
    ISNULL(p.Answers, 0)   AS Answers,
    ISNULL(p.TotalPosts, 0) AS TotalPosts,
    ISNULL(c.Comments, 0) AS Comments,
    ISNULL(v.UpVotes, 0)  AS UpVotes,
    ISNULL(v.DownVotes, 0) AS DownVotes,
    ISNULL(v.UpVotes, 0) - ISNULL(v.DownVotes, 0) AS NetVotes,
    CAST(100.0 * ISNULL(v.UpVotes, 0)
         / NULLIF(ISNULL(v.UpVotes, 0) + ISNULL(v.DownVotes, 0), 0) AS decimal(5,2)) AS UpvoteSharePct
FROM Days d
LEFT JOIN PostStats p ON p.DayIndex = d.DayIndex
LEFT JOIN CommentStats c ON c.DayIndex = d.DayIndex
LEFT JOIN VoteStats v ON v.DayIndex = d.DayIndex;
GO
