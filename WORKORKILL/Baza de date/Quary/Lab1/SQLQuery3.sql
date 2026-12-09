USE StackOverflow2013;
GO

-- q2: numarul de tipuri de posturi
SELECT pt.Type AS PostType,
       COUNT(*) AS TotalPosts
FROM dbo.Posts p
JOIN dbo.PostTypes pt ON pt.Id = p.PostTypeId
GROUP BY pt.Type
ORDER BY TotalPosts DESC;
