USE StackOverflow2013;
GO

-- Numarul de comentarii pe jumate ora

WITH Slots AS (
    SELECT 0 AS SlotMinutes                       -- start at 00;00
    UNION ALL
    SELECT SlotMinutes + 30                       -- +30 minute
    FROM Slots
    WHERE SlotMinutes < 1410                      -- stop la 23:30
),
Counts AS (
    SELECT
        (DATEPART(HOUR, CreationDate) * 60
       + DATEPART(MINUTE, CreationDate)) / 30 * 30 AS SlotMinutes,
        COUNT(*) AS NumberOfMessages
    FROM dbo.Comments
    GROUP BY
        (DATEPART(HOUR, CreationDate) * 60
       + DATEPART(MINUTE, CreationDate)) / 30 * 30
)
SELECT
    -- formatu la timp
    RIGHT('0' + CONVERT(varchar(2), s.SlotMinutes / 60), 2)
    + ':' +
    RIGHT('0' + CONVERT(varchar(2), s.SlotMinutes % 60), 2)
    + ' - ' +
    RIGHT('0' + CONVERT(varchar(2), (s.SlotMinutes + 30) / 60), 2)
    + ':' +
    RIGHT('0' + CONVERT(varchar(2), (s.SlotMinutes + 30) % 60), 2) AS [Interval],
    ISNULL(c.NumberOfMessages, 0) AS NumberOfMessages
FROM Slots s
LEFT JOIN Counts c ON c.SlotMinutes = s.SlotMinutes
ORDER BY s.SlotMinutes;
