USE StackOverflow2013;
GO
-- Tabel ajutator (data mart): reputatia "castigata" per user per an,
-- calculata din voturile primite pe posturile userului:
--   +10 pentru fiecare upvote (VoteTypeId = 2)
--   +15 pentru raspuns acceptat (VoteTypeId = 1)
--   -10 pentru fiecare downvote (VoteTypeId = 3)
-- (aproximatie a regulilor de reputatie Stack Overflow; nu tine cont
-- de exceptii ca wiki comunitar / bounty)
-- Nota: Useri.Reputation din baza e doar valoarea finala (snapshot 2013),
-- nu istoricul per an - de aceea o calculam din Votes.
SET ANSI_NULLS ON;
SET QUOTED_IDENTIFIER ON;
GO
IF OBJECT_ID(N'dbo.UserRepGain', N'U') IS NOT NULL
    DROP TABLE dbo.UserRepGain;
GO
CREATE TABLE dbo.UserRepGain
(
    UserId           int NOT NULL,
    YearVoted        int NOT NULL,
    UpVotes          int NOT NULL,
    AcceptedAnswers  int NOT NULL,
    DownVotes        int NOT NULL
);
GO
-- Join-ul Votes -> Posts e relational simplu (fara XML), deci planul
-- paralel functioneaza normal aici.
INSERT INTO dbo.UserRepGain (UserId, YearVoted, UpVotes, AcceptedAnswers, DownVotes)
SELECT
    p.OwnerUserId,
    DATEPART(YEAR, v.CreationDate),
    SUM(CASE WHEN v.VoteTypeId = 2 THEN 1 ELSE 0 END),
    SUM(CASE WHEN v.VoteTypeId = 1 THEN 1 ELSE 0 END),
    SUM(CASE WHEN v.VoteTypeId = 3 THEN 1 ELSE 0 END)
FROM dbo.Votes v
JOIN dbo.Posts p ON p.Id = v.PostId
WHERE v.VoteTypeId IN (1, 2, 3)
  AND p.OwnerUserId IS NOT NULL
  AND p.OwnerUserId > 0
GROUP BY
    p.OwnerUserId,
    DATEPART(YEAR, v.CreationDate);
GO
SELECT COUNT(*) AS RowsCount FROM dbo.UserRepGain;
GO
