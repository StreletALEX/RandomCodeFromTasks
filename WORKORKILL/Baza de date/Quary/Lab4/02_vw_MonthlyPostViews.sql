USE StackOverflow2013;
GO
-- stergem view-ul daca exista deja, ca scriptul sa poata fi rulat din nou
IF OBJECT_ID(N'dbo.vw_MonthlyPostViews', N'V') IS NOT NULL
    DROP VIEW dbo.vw_MonthlyPostViews;
GO

-- ============================================================
-- VIEW 2: Trend-ul lunilor - cat de "vazute" au fost posturile
-- create in fiecare luna.
--
-- Problema pe care o rezolva: baza are doar ViewCount pe toata
-- viata postului, deci daca facem SUM(ViewCount) pe luna, lunile
-- vechi castiga mereu (au avut mai mult timp sa adune views).
-- De aceea view-ul da 3 masuri:
--   * PostsCreated    - cate posturi au aparut in luna (volum)
--   * TotalViews      - suma views (arata efect "batranete", doar
--                       pentru comparatie)
--   * AvgViewsPerPost - views medii pe post => trend corect de
--                       comparat intre luni (foloseste asta in grafic)
--
-- In PowerBI: combo chart (line + column) pe axa de timp:
--   coloane = PostsCreated, linie = AvgViewsPerPost.
-- ============================================================
CREATE VIEW dbo.vw_MonthlyPostViews
AS
WITH
-- Blocul 1: agregam toate posturile pe luna crearii.
Monthly AS (
    SELECT
        DATEPART(YEAR,  CreationDate) AS YearPosted,
        DATEPART(MONTH, CreationDate) AS MonthNumber,
        DATENAME(MONTH, CreationDate) AS MonthName,
        COUNT(*)                            AS PostsCreated,
        SUM(ViewCount)                      AS TotalViews,
        AVG(CAST(ViewCount AS decimal(15,2))) AS AvgViewsPerPost
    FROM dbo.Posts
    GROUP BY
        DATEPART(YEAR,  CreationDate),
        DATEPART(MONTH, CreationDate),
        DATENAME(MONTH, CreationDate)
)
-- Blocul 2: formatam rezultatul. DateKey ("2012-05") e o cheie
-- comodă de sortare / relatie in PowerBI; MonthLabel e eticheta.
SELECT
    m.YearPosted,
    m.MonthNumber,
    m.MonthName,
    CONVERT(varchar(6), m.YearPosted * 100 + m.MonthNumber) AS DateKey,
    m.MonthName + ' ' + CONVERT(varchar(4), m.YearPosted)   AS MonthLabel,
    m.PostsCreated,
    m.TotalViews,
    CAST(m.AvgViewsPerPost AS decimal(15,2))                AS AvgViewsPerPost
FROM Monthly m;
GO
