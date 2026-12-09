--locatia
IF DB_ID(N'StackOverflowLab2') IS NULL
    CREATE DATABASE StackOverflowLab2;
GO
USE StackOverflowLab2;
GO

-- Datele de test vin din backup-ul mic, deci acesta trebuie sa fie atasat
IF DB_ID(N'StackOverflowMini') IS NULL
    THROW 50001, N'Source database StackOverflowMini is not attached.', 1;
GO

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

UPDATE f
SET f.Location = u.Location
FROM dbo.UserFeed AS f
INNER JOIN StackOverflowMini.dbo.Users AS u ON u.Id = f.UserId
WHERE f.UserId = (SELECT MIN(UserId) FROM dbo.UserFeed WHERE UserId > 0);
GO

IF OBJECT_ID(N'dbo.UserLocationHistory', N'U') IS NOT NULL
    DROP TABLE dbo.UserLocationHistory;
GO
CREATE TABLE dbo.UserLocationHistory
(
    HistoryId int           IDENTITY(1,1) NOT NULL PRIMARY KEY, -- cheie surogat
    UserId    int           NOT NULL,     -- Id-ul real al utilizatorului Stack Overflow
    Location  nvarchar(100) NULL,
    ValidFrom datetime2(0)  NOT NULL,     -- versiunea este valabila de la ...
    ValidTo   datetime2(0)  NULL,         -- ... pana la (NULL = inca curenta)
    IsCurrent bit           NOT NULL      -- 1 = locatie curenta, 0 = locatie veche
);
GO

CREATE OR ALTER PROCEDURE dbo.LoadUserLocationHistory
AS
BEGIN
    SET NOCOUNT ON;
    SET XACT_ABORT ON;
    DECLARE @Now datetime2(0) = SYSUTCDATETIME();  -- momentul curent al incarcarii

    BEGIN TRY
        BEGIN TRANSACTION;

        SELECT
            UserId,
            NULLIF(LEFT(LTRIM(RTRIM(Location)), 100), N'') AS Location
        INTO #Clean
        FROM dbo.UserFeed;

        UPDATE h
        SET h.ValidTo   = @Now,   -- locatia veche a fost valabila pana acum
            h.IsCurrent = 0       -- si nu mai este curenta
        FROM dbo.UserLocationHistory AS h
        INNER JOIN #Clean AS c ON c.UserId = h.UserId
        WHERE h.IsCurrent = 1
          AND ISNULL(h.Location, N'') <> ISNULL(c.Location, N''); -- intr-adevar s-a schimbat

        INSERT INTO dbo.UserLocationHistory (UserId, Location, ValidFrom, ValidTo, IsCurrent)
        SELECT c.UserId, c.Location, @Now, NULL, 1
        FROM #Clean AS c
        WHERE NOT EXISTS
        (
            SELECT 1
            FROM dbo.UserLocationHistory AS h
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

SELECT COUNT(*) AS RowsBeforeFirstLoad FROM dbo.UserLocationHistory;   -- asteptat: 0

EXEC dbo.LoadUserLocationHistory;

SELECT COUNT(*) AS RowsAfterFirstLoad FROM dbo.UserLocationHistory;    -- asteptat: toti utilizatorii din feed
EXEC dbo.LoadUserLocationHistory;

SELECT COUNT(*) AS RowsAfterSecondLoad FROM dbo.UserLocationHistory;   -- trebuie sa fie egal cu cel de sus

DECLARE @DemoUserId int = (SELECT MIN(UserId) FROM dbo.UserFeed WHERE UserId > 0);

UPDATE dbo.UserFeed
SET Location = N'Chisinau, Republic of Moldova (demo)'
WHERE UserId = @DemoUserId;

WAITFOR DELAY '00:00:01';   -- 1 secunda, ca versiunile veche si noua sa aiba timestamp-uri diferite

EXEC dbo.LoadUserLocationHistory;

SELECT HistoryId, UserId, Location, ValidFrom, ValidTo, IsCurrent
FROM dbo.UserLocationHistory
WHERE UserId = @DemoUserId
ORDER BY ValidFrom;

SELECT
    (SELECT COUNT(*) FROM dbo.UserLocationHistory)                      AS TotalRows,
    (SELECT COUNT(*) FROM dbo.UserLocationHistory WHERE IsCurrent = 1)  AS CurrentRows,
    (SELECT COUNT(*) FROM dbo.UserLocationHistory WHERE IsCurrent = 0)  AS OldVersions;
GO
