USE StackOverflow2013;
GO

-- q1: Top 10 useri cu cea mai mare reputatie
SELECT TOP 10
    Id,
    DisplayName,
    Reputation,
    Location
FROM dbo.Users
ORDER BY Reputation DESC;
