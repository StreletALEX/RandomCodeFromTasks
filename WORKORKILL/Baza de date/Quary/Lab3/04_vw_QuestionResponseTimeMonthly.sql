USE StackOverflow2013;
GO

-- stergem view-ul daca exista deja
IF OBJECT_ID(N'dbo.vw_QuestionResponseTimeMonthly', N'V') IS NOT NULL
    DROP VIEW dbo.vw_QuestionResponseTimeMonthly;
GO

CREATE VIEW dbo.vw_QuestionResponseTimeMonthly
AS
WITH
-- Blocul 1: pentru fiecare parinte (intrebare) grupam toate raspunsurile
-- (PostTypeId = 2): data primului raspuns si cate raspunsuri au fost in total.
Answers AS (
    SELECT
        ParentId,
        MIN(CreationDate) AS FirstAnswerDate,
        COUNT(*)          AS AnswerCount
    FROM dbo.Posts
    WHERE PostTypeId = 2
    GROUP BY ParentId
)

SELECT
    -- prima zi a lunii, ca axa de timp in Power BI sa fie chiar o data
    DATEADD(month, DATEDIFF(month, 0, q.CreationDate), 0) AS MonthStart,
    COUNT(*)                                               AS QuestionsAsked,
    SUM(CASE WHEN a.FirstAnswerDate IS NULL THEN 1 ELSE 0 END) AS NeverAnswered,
    CAST(100.0 * SUM(CASE WHEN a.FirstAnswerDate IS NOT NULL THEN 1 ELSE 0 END)
         / COUNT(*) AS decimal(5,2))                       AS AnsweredPct,
    AVG(CAST(ISNULL(a.AnswerCount, 0) AS decimal(10,2)))   AS AvgAnswersPerQuestion,
    AVG(CAST(CASE WHEN a.FirstAnswerDate >= q.CreationDate
                  THEN DATEDIFF(minute, q.CreationDate, a.FirstAnswerDate)
             END AS decimal(12,2)))                        AS AvgMinutesToFirstAnswer,
    SUM(CASE WHEN q.AcceptedAnswerId > 0 THEN 1 ELSE 0 END) AS AcceptedAnswers,
    CAST(100.0 * SUM(CASE WHEN q.AcceptedAnswerId > 0 THEN 1 ELSE 0 END)
         / COUNT(*) AS decimal(5,2))                       AS AcceptanceRatePct,
    AVG(CAST(CASE WHEN acc.CreationDate >= q.CreationDate
                  THEN DATEDIFF(minute, q.CreationDate, acc.CreationDate)
             END AS decimal(12,2)))                        AS AvgMinutesToAcceptedAnswer
FROM dbo.Posts q
LEFT JOIN Answers a ON a.ParentId = q.Id
LEFT JOIN dbo.Posts acc ON acc.Id = q.AcceptedAnswerId
WHERE q.PostTypeId = 1
GROUP BY DATEADD(month, DATEDIFF(month, 0, q.CreationDate), 0);
GO
