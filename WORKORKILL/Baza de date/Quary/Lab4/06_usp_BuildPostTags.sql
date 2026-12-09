USE StackOverflow2013;
GO
-- Procedura care (re)construieste tabelul ajutator dbo.PostTags:
-- parsarea tag-urilor din dbo.Posts intr-un data mart, o singura data.
-- Rulati-o doar cand au aparut posturi noi (de ex. dupa ce se incarca
-- date cu procedurile din checkpoint #2):
--     EXEC dbo.usp_BuildPostTags;
SET ANSI_NULLS ON;
SET QUOTED_IDENTIFIER ON;
GO
IF OBJECT_ID(N'dbo.usp_BuildPostTags', N'P') IS NOT NULL
    DROP PROCEDURE dbo.usp_BuildPostTags;
GO
CREATE PROCEDURE dbo.usp_BuildPostTags
AS
BEGIN
    SET NOCOUNT ON;

    IF OBJECT_ID(N'dbo.PostTags', N'U') IS NULL
    BEGIN
        CREATE TABLE dbo.PostTags
        (
            PostId     int           NOT NULL,
            YearPosted int           NOT NULL,
            Tag        nvarchar(100) NOT NULL
        );
    END
    ELSE
    BEGIN
        TRUNCATE TABLE dbo.PostTags;
    END;

    -- Parsarea XML dureaza ~10 minute pe baza medie si de aceea se face
    -- in procedura (o data), nu in view-ul consumat de PowerBI.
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

    IF NOT EXISTS (SELECT 1 FROM sys.indexes WHERE name = 'IX_PostTags_Year_Tag' AND object_id = OBJECT_ID(N'dbo.PostTags'))
        CREATE INDEX IX_PostTags_Year_Tag ON dbo.PostTags (YearPosted, Tag);

    SELECT COUNT(*) AS TotalRows, COUNT(DISTINCT Tag) AS DistinctTags FROM dbo.PostTags;
END;
GO
