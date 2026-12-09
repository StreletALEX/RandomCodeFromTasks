USE StackOverflow2013;
GO
-- Tabel ajutator (data mart): tag-urile parsate o singura data.
-- View-ul vw_TopLanguagesPerYear va citi din acest tabel, ca
-- refresh-ul in PowerBI sa dureze secunde, nu ~10 minute.
SET ANSI_NULLS ON;
SET QUOTED_IDENTIFIER ON;
GO
IF OBJECT_ID(N'dbo.PostTags', N'U') IS NOT NULL
    DROP TABLE dbo.PostTags;
GO
CREATE TABLE dbo.PostTags
(
    PostId     int           NOT NULL,
    YearPosted int           NOT NULL,
    Tag        nvarchar(100) NOT NULL
);
GO
-- Parsam tag-urile o singura data (plan serial, vezi comentariul din view).
INSERT INTO dbo.PostTags (PostId, YearPosted, Tag)
SELECT
    p.Id,
    DATEPART(YEAR, p.CreationDate),
    s.tag.value('.', 'nvarchar(100)')
FROM dbo.Posts p
CROSS APPLY (
    SELECT CAST(
        '<r>' +
        REPLACE(REPLACE(REPLACE(p.Tags, '>', ''), '<', ','), ',', '</r><r>') +
        '</r>' AS XML) AS x
) AS x
CROSS APPLY x.x.nodes('/r') AS s(tag)
WHERE p.PostTypeId = 1
  AND p.Tags IS NOT NULL
  AND LEN(s.tag.value('.', 'nvarchar(100)')) > 0
OPTION (MAXDOP 1);
GO
CREATE INDEX IX_PostTags_Year_Tag ON dbo.PostTags (YearPosted, Tag);
GO
SELECT COUNT(*) AS TotalRows, COUNT(DISTINCT Tag) AS DistinctTags FROM dbo.PostTags;
GO
