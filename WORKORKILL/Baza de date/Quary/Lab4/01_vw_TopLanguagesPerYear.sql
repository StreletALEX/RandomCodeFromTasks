USE StackOverflow2013;
GO
-- Optiunile de sesiune trebuie sa fie ON pentru consistenta.
SET ANSI_NULLS ON;
SET QUOTED_IDENTIFIER ON;
GO

-- ============================================================
-- VIEW 1: Cele mai folosite limbaje (tag-uri) in fiecare an.
-- Pentru fiecare an returnam locul 1 si locul 2, ca in PowerBI
-- sa putem face un bar chart cu 2 bare langa fiecare an.
--
-- Nota: tag-urile ("limbaje") sunt de fapt toate tag-urile
-- primelor intrebari (java, javascript, c#, android, ...), pe
-- PostTypeId = 1. Toate calculele grele sunt in view (checkpoint 3),
-- in PowerBI doar importam view-ul si facem chart-ul.
--
-- Performanta: parsarea sirurilor "<tag1><tag2>" cu XML este foarte
-- lenta (peste 10 minute pe baza medie, si se blocheaza in plan
-- paralel). De aceea tag-urile sunt parsate O SINGURA DATA in tabelul
-- dbo.PostTags (an, tag, de cate ori a fost folosit) cu scriptul
-- 05_Build_PostTags.sql / procedura dbo.usp_BuildPostTags, iar acest
-- view agregheaza din el in secunde.
-- ============================================================

-- stergem view-ul daca exista deja, ca scriptul sa poata fi rulat din nou
IF OBJECT_ID(N'dbo.vw_TopLanguagesPerYear', N'V') IS NOT NULL
    DROP VIEW dbo.vw_TopLanguagesPerYear;
GO

CREATE VIEW dbo.vw_TopLanguagesPerYear
AS
WITH
-- Blocul 1: de cate ori a fost folosit fiecare tag in fiecare an.
-- PostTags are un rand per (an, combinatie de tag-uri), deci
-- insumam peste toate combinatiile care contin tag-ul respectiv.
TagCountsPerYear AS (
    SELECT
        YearPosted,
        Tag,
        SUM(TimesUsed) AS TimesUsed
    FROM dbo.PostTags
    GROUP BY YearPosted, Tag
),
-- Blocul 2: totalul utilizarilor de tag-uri pe an, pentru procent.
TotalsPerYear AS (
    SELECT
        YearPosted,
        SUM(TimesUsed) AS TotalTagUses
    FROM dbo.PostTags
    GROUP BY YearPosted
),
-- Blocul 3: clasam tag-urile in interiorul fiecarui an.
Ranked AS (
    SELECT
        tc.YearPosted,
        tc.Tag,
        tc.TimesUsed,
        tot.TotalTagUses,
        ROW_NUMBER() OVER (
            PARTITION BY tc.YearPosted
            ORDER BY tc.TimesUsed DESC, tc.Tag ASC) AS RankNumber
    FROM TagCountsPerYear tc
    JOIN TotalsPerYear tot ON tot.YearPosted = tc.YearPosted
)
-- Rezultatul: 2 randuri pe an (locul 1 si locul 2).
-- In PowerBI: bar chart, axa = YearPosted, legenda = RankLabel,
-- valori = TimesUsed.
SELECT
    r.YearPosted,
    r.RankNumber,
    CASE r.RankNumber WHEN 1 THEN N'Top 1' ELSE N'Top 2' END AS RankLabel,
    r.Tag,
    r.TimesUsed,
    CAST(100.0 * r.TimesUsed / r.TotalTagUses AS decimal(5,2)) AS ShareOfAllTagUsesPct
FROM Ranked r
WHERE r.RankNumber <= 2;
GO
