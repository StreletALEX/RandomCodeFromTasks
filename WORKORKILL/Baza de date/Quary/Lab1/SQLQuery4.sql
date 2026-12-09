USE StackOverflow2013;
GO

-- q3: top 10 cele mai vazute posturi
SELECT TOP 10
    Title,
    ViewCount,
    Score,
    CreationDate
FROM dbo.Posts
WHERE PostTypeId = 1
ORDER BY ViewCount DESC;
