USE StackOverflow2013;
GO
-- stergem view-ul daca exista deja, ca scriptul sa poata fi rulat din nou
IF OBJECT_ID(N'dbo.vw_UserLeaderboardPerYear', N'V') IS NOT NULL
    DROP VIEW dbo.vw_UserLeaderboardPerYear;
GO

-- ============================================================
-- VIEW 5: "Leaderboard" - cata reputatie a "castigat" fiecare
-- user in fiecare an, calculata din voturile primite pe posturile
-- proprii (+10 upvote, +15 acceptat, -10 downvote, vezi
-- 07_Build_UserRepGain.sql). Returneaza TOP 10 useri per an.
-- In PowerBI: tabel cu YearVoted, DisplayName, RepGained, sortat.
-- ============================================================
CREATE VIEW dbo.vw_UserLeaderboardPerYear
AS
WITH
-- Blocul 1: scorul de reputatie per user per an.
RepGained AS (
    SELECT
        UserId,
        YearVoted,
        10 * UpVotes + 15 * AcceptedAnswers - 10 * DownVotes AS RepGained
    FROM dbo.UserRepGain
),
-- Blocul 2: clasament in interiorul fiecarui an.
Ranked AS (
    SELECT
        UserId,
        YearVoted,
        RepGained,
        ROW_NUMBER() OVER (
            PARTITION BY YearVoted
            ORDER BY RepGained DESC, UserId ASC) AS RankNumber
    FROM RepGained
)
-- Blocul 3: top 10 per an + datele userului.
SELECT
    r.RankNumber,
    r.YearVoted,
    r.UserId,
    u.DisplayName,
    u.Reputation AS ReputationTotal2013,
    r.RepGained
FROM Ranked r
JOIN dbo.Users u ON u.Id = r.UserId
WHERE r.RankNumber <= 10;
GO
