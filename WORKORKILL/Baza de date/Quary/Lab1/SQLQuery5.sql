USE StackOverflow2013;
GO

-- q4: 5 cele mai folosite badges
SELECT TOP 5
    Name AS BadgeName,
    COUNT(*) AS TimesAwarded
FROM dbo.Badges
GROUP BY Name
ORDER BY TimesAwarded DESC;
