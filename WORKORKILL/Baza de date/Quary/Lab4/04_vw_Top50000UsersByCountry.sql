USE StackOverflow2013;
GO
-- stergem view-ul daca exista deja, ca scriptul sa poata fi rulat din nou
IF OBJECT_ID(N'dbo.vw_Top50000UsersByCountry', N'V') IS NOT NULL
    DROP VIEW dbo.vw_Top50000UsersByCountry;
GO

-- ============================================================
-- VIEW 4: Harta mondiala (world map) - din cati useri provin
-- cei mai buni 50.000 de useri (dupa Reputation).
--
-- Logica:
--  * luam TOP 50000 useri dupa Reputation ( acestia sunt "top" userii);
--  * Location e text liber ("Sofia, Bulgaria", "New York, NY", "USA"),
--    deci il normalizam (spatiu la inceput + virgula la final) si il
--    cautam intr-o lista de alias-uri de tari/regiuni;
--  * cand mai multe alias-uri se potrivesc (ex. "Santa Fe, New Mexico"
--    contine si "mexico"), castiga alias-ul cel mai lung, ca sa nu
--    confundam "New Mexico" (SUA) cu "Mexico";
--  * la final numaram userii pe tara.
--
-- In PowerBI: Map visual (cu buline), Location = Country,
-- Size = UsersInTop50k. Pe coloana Country setati
-- Data Category = Country ca sa se poziționeze corect bulinele.
-- ============================================================
CREATE VIEW dbo.vw_Top50000UsersByCountry
AS
WITH
-- Blocul 1: top 50000 useri dupa reputatie, cu locatia normalizata.
-- Normalizarea: LOWER, fara spatii de la capete, plus un spatiu in
-- fata si o virgula la final, ca pattern-urile de mai jos sa mearga
-- la orice pozitie in text (inclusiv primul/ultimul cuvant).
TopUsers AS (
    SELECT TOP (50000)
        ' ' + LOWER(LTRIM(RTRIM(u.Location))) + ',' AS NormLocation
    FROM dbo.Users u
    WHERE u.Location IS NOT NULL AND LTRIM(RTRIM(u.Location)) <> ''
    ORDER BY u.Reputation DESC
),
-- Blocul 2: lista de alias-uri (tara sau regiune -> tara). O pastram
-- inline in view (nu avem voie cu tabele temporare intr-un view).
CountryAliases AS (
    SELECT alias.Country, alias.Alias
    FROM (VALUES
        (N'United States',  N'usa'),
        (N'United States',  N'u.s.'),
        (N'United States',  N'u.s.a.'),
        (N'United States',  N'us'),
        (N'United States',  N'united states'),
        (N'United States',  N'america'),
        (N'United States',  N'new york'),
        (N'United States',  N'california'),
        (N'United States',  N'texas'),
        (N'United States',  N'florida'),
        (N'United States',  N'illinois'),
        (N'United States',  N'ohio'),
        (N'United States',  N'michigan'),
        (N'United States',  N'massachusetts'),
        (N'United States',  N'pennsylvania'),
        (N'United States',  N'virginia'),
        (N'United States',  N'oregon'),
        (N'United States',  N'arizona'),
        (N'United States',  N'colorado'),
        (N'United States',  N'washington state'),
        (N'United States',  N'new mexico'),      -- prioritate fata de "mexico"
        (N'United Kingdom', N'uk'),
        (N'United Kingdom', N'united kingdom'),
        (N'United Kingdom', N'great britain'),
        (N'United Kingdom', N'england'),
        (N'United Kingdom', N'scotland'),
        (N'United Kingdom', N'wales'),
        (N'United Kingdom', N'northern ireland'),
        (N'Canada',         N'canada'),
        (N'Canada',         N'ontario'),
        (N'Canada',         N'quebec'),
        (N'Canada',         N'alberta'),
        (N'Canada',         N'british columbia'),
        (N'Canada',         N'manitoba'),
        (N'Canada',         N'nova scotia'),
        (N'India',          N'india'),
        (N'India',          N'bharat'),
        (N'Germany',        N'germany'),
        (N'Germany',        N'deutschland'),
        (N'France',         N'france'),
        (N'Netherlands',    N'netherlands'),
        (N'Netherlands',    N'the netherlands'),
        (N'Netherlands',    N'holland'),
        (N'Russia',         N'russia'),
        (N'Russia',         N'russian federation'),
        (N'Australia',      N'australia'),
        (N'Australia',      N'nsw'),
        (N'Australia',      N'queensland'),
        (N'Brazil',         N'brazil'),
        (N'Brazil',         N'brasil'),
        (N'Poland',         N'poland'),
        (N'Poland',         N'polska'),
        (N'Spain',          N'spain'),
        (N'Spain',          N'espana'),
        (N'Spain',          N'españa'),
        (N'Italy',          N'italy'),
        (N'Italy',          N'italia'),
        (N'Japan',          N'japan'),
        (N'Ukraine',        N'ukraine'),
        (N'Ukraine',        N'ukraina'),
        (N'China',          N'china'),
        (N'Sweden',         N'sweden'),
        (N'Sweden',         N'sverige'),
        (N'Switzerland',    N'switzerland'),
        (N'Switzerland',    N'schweiz'),
        (N'Switzerland',    N'suisse'),
        (N'Israel',         N'israel'),
        (N'Romania',        N'romania'),
        (N'Romania',        N'roumania'),
        (N'Hungary',        N'hungary'),
        (N'Czech Republic', N'czech republic'),
        (N'Czech Republic', N'czechia'),
        (N'Czech Republic', N'czech'),
        (N'Austria',        N'austria'),
        (N'Belgium',        N'belgium'),
        (N'Belgium',        N'belgie'),
        (N'Belgium',        N'belgique'),
        (N'Denmark',        N'denmark'),
        (N'Denmark',        N'danmark'),
        (N'Norway',         N'norway'),
        (N'Norway',         N'norge'),
        (N'Finland',        N'finland'),
        (N'Finland',        N'suomi'),
        (N'Ireland',        N'ireland'),
        (N'Turkey',         N'turkey'),
        (N'Turkey',         N'turkiye'),
        (N'Mexico',         N'mexico'),
        (N'Argentina',      N'argentina'),
        (N'Indonesia',      N'indonesia'),
        (N'Pakistan',       N'pakistan'),
        (N'Philippines',    N'philippines'),
        (N'Malaysia',       N'malaysia'),
        (N'Singapore',      N'singapore'),
        (N'South Africa',   N'south africa'),
        (N'Greece',         N'greece'),
        (N'Portugal',       N'portugal'),
        (N'New Zealand',    N'new zealand'),
        (N'Iran',           N'iran'),
        (N'Bangladesh',     N'bangladesh'),
        (N'Vietnam',        N'vietnam'),
        (N'Thailand',       N'thailand'),
        (N'Bulgaria',       N'bulgaria'),
        (N'Serbia',         N'serbia'),
        (N'Croatia',        N'croatia'),
        (N'Slovakia',       N'slovakia'),
        (N'Slovenia',       N'slovenia'),
        (N'Lithuania',      N'lithuania'),
        (N'Latvia',          N'latvia'),
        (N'Estonia',        N'estonia'),
        (N'Moldova',        N'moldova'),
        (N'Belarus',        N'belarus'),
        (N'Colombia',       N'colombia'),
        (N'Chile',          N'chile'),
        (N'Egypt',          N'egypt'),
        (N'Nigeria',        N'nigeria'),
        (N'Kenya',          N'kenya'),
        (N'Sri Lanka',      N'sri lanka'),
        (N'Nepal',          N'nepal'),
        (N'United Arab Emirates', N'united arab emirates'),
        (N'United Arab Emirates', N'uae'),
        (N'United Arab Emirates', N'dubai'),
        (N'Qatar',          N'qatar'),
        (N'Saudi Arabia',   N'saudi arabia'),
        (N'South Korea',    N'south korea'),
        (N'South Korea',    N'korea')
    ) alias(Country, Alias)
),
-- Blocul 3: pentru fiecare user gasim cea mai lunga potrivire
-- (ORDER BY LEN DESC), ca sa evitam confuzii de tipul "New Mexico".
Matched AS (
    SELECT
        t.NormLocation,
        ca.Country
    FROM TopUsers t
    OUTER APPLY (
        SELECT TOP (1) a.Country
        FROM CountryAliases a
        WHERE t.NormLocation LIKE '% ' + a.Alias + ',%'   -- "sofia, bulgaria,"
           OR t.NormLocation LIKE '% ' + a.Alias + ' %'   -- "bulgaria sofia,"
           OR t.NormLocation LIKE '% ' + a.Alias + ')%'   -- "bulgaria)"
           OR t.NormLocation LIKE '% ' + a.Alias + '.%'   -- "u.s. ..."
        ORDER BY LEN(a.Alias) DESC
    ) ca
)
-- Blocul 4: numaram userii pe tara (doar tarile identificate).
SELECT
    m.Country,
    COUNT(*) AS UsersInTop50k
FROM Matched m
WHERE m.Country IS NOT NULL
GROUP BY m.Country;
GO
