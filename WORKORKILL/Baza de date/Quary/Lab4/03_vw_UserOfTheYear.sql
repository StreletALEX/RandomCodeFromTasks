USE StackOverflow2013;
GO
-- stergem view-ul daca exista deja, ca scriptul sa poata fi rulat din nou
IF OBJECT_ID(N'dbo.vw_UserOfTheYear', N'V') IS NOT NULL
    DROP VIEW dbo.vw_UserOfTheYear;
GO

-- ============================================================
-- VIEW 3: "Userul anului" - utilizatorii cu cea mai mare
-- contributie pe site in fiecare an.
--
-- Contributia = intrebari + raspunsuri (Posts) + comentarii (Comments),
-- calculate pe anul crearii. View-ul returna TOP 5 useri per an,
-- cu locul lor (RankNumber), ca in PowerBI sa putem filtra
-- RankNumber = 1 si sa afisam "Userul anului", iar podiumul (2-5)
-- sa fie un bonus pentru o pagina de detalii.
-- ============================================================
CREATE VIEW dbo.vw_UserOfTheYear
AS
WITH
-- Blocul 1: cate intrebari si raspunsuri a facut fiecare user pe an.
PostActivity AS (
    SELECT
        p.OwnerUserId                                    AS UserId,
        DATEPART(YEAR, p.CreationDate)                   AS YearPosted,
        SUM(CASE WHEN p.PostTypeId = 1 THEN 1 ELSE 0 END) AS Questions,
        SUM(CASE WHEN p.PostTypeId = 2 THEN 1 ELSE 0 END) AS Answers
    FROM dbo.Posts p
    WHERE p.OwnerUserId > 0
    GROUP BY
        p.OwnerUserId,
        DATEPART(YEAR, p.CreationDate)
),
-- Blocul 2: cate comentarii a scris fiecare user pe an.
CommentActivity AS (
    SELECT
        c.UserId                        AS UserId,
        DATEPART(YEAR, c.CreationDate)  AS YearPosted,
        COUNT(*)                        AS Comments
    FROM dbo.Comments c
    WHERE c.UserId > 0
    GROUP BY
        c.UserId,
        DATEPART(YEAR, c.CreationDate)
),
-- Blocul 3: unim posturile cu comentariile (FULL OUTER JOIN, ca un
-- user care a facut doar comentarii sau doar posturi sa nu dispara)
-- si calculam scorul de contributie.
-- Nota: OwnerUserId/UserId = 0 sunt intrari de sistem ("Community"),
-- nu useri reali (nu exista in dbo.Users), deci le excludem mai sus.
Contributions AS (
    SELECT
        ISNULL(pa.UserId, ca.UserId)  AS UserId,
        ISNULL(pa.YearPosted, ca.YearPosted) AS YearPosted,
        ISNULL(pa.Questions, 0)       AS Questions,
        ISNULL(pa.Answers, 0)         AS Answers,
        ISNULL(ca.Comments, 0)        AS Comments,
        ISNULL(pa.Questions, 0)
        + ISNULL(pa.Answers, 0)
        + ISNULL(ca.Comments, 0)      AS TotalContributions
    FROM PostActivity pa
    FULL OUTER JOIN CommentActivity ca
        ON ca.UserId = pa.UserId
       AND ca.YearPosted = pa.YearPosted
),
-- Blocul 4: clasam userii in interiorul fiecarui an dupa contributie.
Ranked AS (
    SELECT
        UserId,
        YearPosted,
        Questions,
        Answers,
        Comments,
        TotalContributions,
        ROW_NUMBER() OVER (
            PARTITION BY YearPosted
            ORDER BY TotalContributions DESC, UserId ASC) AS RankNumber
    FROM Contributions
    WHERE YearPosted IS NOT NULL
)
-- Blocul 5: pastram doar top 5 per an si adaugam datele userului
-- (join facut aici, la final, ca sa nu uneasca 2.4 mil. useri de la inceput).
SELECT
    r.RankNumber,
    r.YearPosted,
    r.UserId,
    u.DisplayName,
    u.Reputation,
    r.Questions,
    r.Answers,
    r.Comments,
    r.TotalContributions
FROM Ranked r
JOIN dbo.Users u ON u.Id = r.UserId
WHERE r.RankNumber <= 5;
GO
