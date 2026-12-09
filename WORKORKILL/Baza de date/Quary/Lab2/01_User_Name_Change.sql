-- istoricul la nume 

IF DB_ID(N'StackOverflowLab2') IS NULL
    CREATE DATABASE StackOverflowLab2;
GO
USE StackOverflowLab2;
GO

IF DB_ID(N'StackOverflowMini') IS NULL
    THROW 50001, N'Source database StackOverflowMini is not attached.', 1;
GO

--crearea dabelului
IF OBJECT_ID(N'dbo.UserFeed', N'U') IS NULL
BEGIN
    CREATE TABLE dbo.UserFeed
    (
        UserId      int           NOT NULL PRIMARY KEY,  -- utilizatori duplicati imposibil
        DisplayName nvarchar(40)  NULL,
        Location    nvarchar(100) NULL,
        Reputation  int           NULL
    );
END;
GO

IF NOT EXISTS (SELECT 1 FROM dbo.UserFeed)
BEGIN
    -- la dublicare pastram numai randul sau
    ;WITH Ranked AS
    (
        SELECT
            u.Id          AS UserId,
            u.DisplayName,
            u.Location,
            u.Reputation,
            ROW_NUMBER() OVER (PARTITION BY u.Id ORDER BY u.LastAccessDate DESC) AS rn
        FROM StackOverflowMini.dbo.Users AS u
    )
    INSERT INTO dbo.UserFeed (UserId, DisplayName, Location, Reputation)
    SELECT UserId, DisplayName, Location, Reputation
    FROM Ranked
    WHERE rn = 1;
END;
GO

--restartarea datelor
UPDATE f
SET f.DisplayName = u.DisplayName
FROM dbo.UserFeed AS f
INNER JOIN StackOverflowMini.dbo.Users AS u ON u.Id = f.UserId
WHERE f.UserId = (SELECT MIN(UserId) FROM dbo.UserFeed WHERE UserId > 0);
GO

IF OBJECT_ID(N'dbo.UserNameHistory', N'U') IS NOT NULL
    DROP TABLE dbo.UserNameHistory;
GO
CREATE TABLE dbo.UserNameHistory
(
    HistoryId   int          IDENTITY(1,1) NOT NULL PRIMARY KEY, -- cheie surogat
    UserId      int          NOT NULL,     -- Id-ul real al utilizatorului Stack Overflow
    DisplayName nvarchar(40) NULL,
    ValidFrom   datetime2(0) NOT NULL,     -- versiunea este valabila de la ...
    ValidTo     datetime2(0) NULL,         -- ... pana la (NULL = inca curenta)
    IsCurrent   bit          NOT NULL      -- 1 = nume curent, 0 = nume vechi
);
GO

CREATE OR ALTER PROCEDURE dbo.LoadUserNameHistory
AS
BEGIN
    SET NOCOUNT ON;
    SET XACT_ABORT ON;
    DECLARE @Now datetime2(0) = SYSUTCDATETIME();  -- momentul curent al incarcarii

    BEGIN TRY
        BEGIN TRANSACTION;

        SELECT
            UserId,
            NULLIF(LEFT(LTRIM(RTRIM(DisplayName)), 40), N'') AS DisplayName
        INTO #Clean
        FROM dbo.UserFeed;

        UPDATE h
        SET h.ValidTo   = @Now,   -- numele vechi a fost valabil pana acum
            h.IsCurrent = 0       -- si nu mai este curent
        FROM dbo.UserNameHistory AS h
        INNER JOIN #Clean AS c ON c.UserId = h.UserId
        WHERE h.IsCurrent = 1
          AND ISNULL(h.DisplayName, N'') <> ISNULL(c.DisplayName, N''); -- intr-adevar s-a schimbat

        INSERT INTO dbo.UserNameHistory (UserId, DisplayName, ValidFrom, ValidTo, IsCurrent)
        SELECT c.UserId, c.DisplayName, @Now, NULL, 1
        FROM #Clean AS c
        WHERE NOT EXISTS
        (
            SELECT 1
            FROM dbo.UserNameHistory AS h
            WHERE h.UserId = c.UserId
              AND h.IsCurrent = 1
        );

        COMMIT TRANSACTION;
    END TRY
    BEGIN CATCH
        IF @@TRANCOUNT > 0 ROLLBACK TRANSACTION;
        THROW;  -- aratam eroarea
    END CATCH;
END;
GO

--demonstrarea

--cate randuri inainte si dupa
SELECT COUNT(*) AS RowsBeforeFirstLoad FROM dbo.UserNameHistory;   -- asteptat: 0

EXEC dbo.LoadUserNameHistory;

SELECT COUNT(*) AS RowsAfterFirstLoad FROM dbo.UserNameHistory;    -- asteptat: toti utilizatorii din feed

--FARA DUPLICATE
EXEC dbo.LoadUserNameHistory;

SELECT COUNT(*) AS RowsAfterSecondLoad FROM dbo.UserNameHistory;   -- trebuie sa fie egal cu cel de sus

DECLARE @DemoUserId int = (SELECT MIN(UserId) FROM dbo.UserFeed WHERE UserId > 0);

UPDATE dbo.UserFeed
SET DisplayName = N'Renamed User ' + CAST(@DemoUserId AS nvarchar(20))
WHERE UserId = @DemoUserId;

WAITFOR DELAY '00:00:01';   -- 1 secunda, ca versiunile veche si noua sa aiba timestamp-uri diferite

EXEC dbo.LoadUserNameHistory;

SELECT HistoryId, UserId, DisplayName, ValidFrom, ValidTo, IsCurrent
FROM dbo.UserNameHistory
WHERE UserId = @DemoUserId
ORDER BY ValidFrom;

SELECT
    (SELECT COUNT(*) FROM dbo.UserNameHistory)                      AS TotalRows,
    (SELECT COUNT(*) FROM dbo.UserNameHistory WHERE IsCurrent = 1)  AS CurrentRows,
    (SELECT COUNT(*) FROM dbo.UserNameHistory WHERE IsCurrent = 0)  AS OldVersions;
GO
