-- reputatia
IF DB_ID(N'StackOverflowLab2') IS NULL
    CREATE DATABASE StackOverflowLab2;
GO
USE StackOverflowLab2;
GO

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

-- Se umple o singura data, direct din baza mica (StackOverflowMini)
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
SET f.Reputation = u.Reputation
FROM dbo.UserFeed AS f
INNER JOIN StackOverflowMini.dbo.Users AS u ON u.Id = f.UserId
WHERE f.UserId = (SELECT MIN(UserId) FROM dbo.UserFeed WHERE UserId > 0);
GO

IF OBJECT_ID(N'dbo.UserReputationHistory', N'U') IS NOT NULL
    DROP TABLE dbo.UserReputationHistory;
GO
CREATE TABLE dbo.UserReputationHistory
(
    HistoryId int          IDENTITY(1,1) NOT NULL PRIMARY KEY, -- cheie surogat
    UserId    int          NOT NULL,     -- Id-ul real al utilizatorului Stack Overflow
    Reputation int         NOT NULL,     -- reputatia acestei versiuni
    ValidFrom datetime2(0) NOT NULL,     -- versiunea este valabila de la ...
    ValidTo   datetime2(0) NULL,         -- ... pana la (NULL = inca curenta)
    IsCurrent bit         NOT NULL       -- 1 = reputatie curenta, 0 = valoare veche
);
GO

-- PASUL 3. Procedura stocata. O singura tranzactie = totul sau nimic.
CREATE OR ALTER PROCEDURE dbo.LoadUserReputationHistory
AS
BEGIN
    SET NOCOUNT ON;
    SET XACT_ABORT ON;
    DECLARE @Now datetime2(0) = SYSUTCDATETIME();  -- momentul curent al incarcarii

    BEGIN TRY
        BEGIN TRANSACTION;

        SELECT
            UserId,
            ISNULL(Reputation, 0) AS Reputation
        INTO #Clean
        FROM dbo.UserFeed;

        -- 3b. SCD TIP 2: reputatia s-a schimbat -> INCHIDEM versiunea veche.
        UPDATE h
        SET h.ValidTo   = @Now,   -- reputatia veche a fost valabila pana acum
            h.IsCurrent = 0       -- si nu mai este curenta
        FROM dbo.UserReputationHistory AS h
        INNER JOIN #Clean AS c ON c.UserId = h.UserId
        WHERE h.IsCurrent = 1
          AND h.Reputation <> c.Reputation;   -- intr-adevar s-a schimbat

        INSERT INTO dbo.UserReputationHistory (UserId, Reputation, ValidFrom, ValidTo, IsCurrent)
        SELECT c.UserId, c.Reputation, @Now, NULL, 1
        FROM #Clean AS c
        WHERE NOT EXISTS
        (
            SELECT 1
            FROM dbo.UserReputationHistory AS h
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

SELECT COUNT(*) AS RowsBeforeFirstLoad FROM dbo.UserReputationHistory;   -- asteptat: 0

EXEC dbo.LoadUserReputationHistory;

SELECT COUNT(*) AS RowsAfterFirstLoad FROM dbo.UserReputationHistory;    -- asteptat: toti utilizatorii din feed

EXEC dbo.LoadUserReputationHistory;

SELECT COUNT(*) AS RowsAfterSecondLoad FROM dbo.UserReputationHistory;   -- trebuie sa fie egal cu cel de sus

DECLARE @DemoUserId int = (SELECT MIN(UserId) FROM dbo.UserFeed WHERE UserId > 0);

UPDATE dbo.UserFeed
SET Reputation = ISNULL(Reputation, 0) + 500
WHERE UserId = @DemoUserId;

WAITFOR DELAY '00:00:01';   -- 1 secunda, ca versiunile veche si noua sa aiba timestamp-uri diferite

EXEC dbo.LoadUserReputationHistory;

SELECT HistoryId, UserId, Reputation, ValidFrom, ValidTo, IsCurrent
FROM dbo.UserReputationHistory
WHERE UserId = @DemoUserId
ORDER BY ValidFrom;

SELECT
    (SELECT COUNT(*) FROM dbo.UserReputationHistory)                      AS TotalRows,
    (SELECT COUNT(*) FROM dbo.UserReputationHistory WHERE IsCurrent = 1)  AS CurrentRows,
    (SELECT COUNT(*) FROM dbo.UserReputationHistory WHERE IsCurrent = 0)  AS OldVersions;
GO
