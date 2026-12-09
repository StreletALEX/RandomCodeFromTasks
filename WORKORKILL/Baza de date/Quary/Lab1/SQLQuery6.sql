USE StackOverflow2013;
GO

-- q5: nr de users din top 10 tari
SELECT TOP 10
    Location,
    COUNT(*) AS NumberOfUsers
FROM dbo.Users
WHERE Location IS NOT NULL
  AND Location <> ''
GROUP BY Location
ORDER BY NumberOfUsers DESC;
