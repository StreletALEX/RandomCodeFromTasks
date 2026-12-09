USE StackOverflow2013;
GO

-- q6: varsta medie a conturilor 
DECLARE @RefDate datetime2(0) = (SELECT MAX(CreationDate) FROM dbo.Posts);

SELECT
    AVG(CAST(DATEDIFF(month, CreationDate, @RefDate) / 12 AS decimal(10,2))) AS AverageAccountAge,
    COUNT(*) AS TotalUsers,
    MIN(DATEDIFF(month, CreationDate, @RefDate) / 12) AS MinAge,
    MAX(DATEDIFF(month, CreationDate, @RefDate) / 12) AS MaxAge
FROM dbo.Users;

-- q7: number of users by account age in years
SELECT
    DATEDIFF(month, CreationDate, @RefDate) / 12 AS AccountAgeYears,
    COUNT(*) AS NumberOfUsers
FROM dbo.Users
GROUP BY DATEDIFF(month, CreationDate, @RefDate) / 12
ORDER BY AccountAgeYears;
