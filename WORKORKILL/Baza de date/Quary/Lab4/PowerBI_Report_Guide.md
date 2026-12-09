# Checkpoint #4 — Power BI report guide

**The report is already built** — open `C:\WORKORKILL\Baza de date\Quary\Lab4\PowerBI\StackOverflowReport.pbip`
in Power BI Desktop and then **File -> Save As -> `lab4.pbix`** to get the final binary file.

Database: **StackOverflow2013** (server `Regin`, Windows authentication).
Import mode (the 4 views are small result sets, except view 1 which takes a few minutes on first load).

## What the report contains

| Page | View | Visuals |
|---|---|---|
| Monthly Trends | `vw_MonthlyPostViews` | KPI card (posts / views / avg views) + combo chart: columns = posts created per month, line = avg views per post |
| Languages | `vw_TopLanguagesPerYear` | Clustered column chart (2 bars per year: Locul 1 / Locul 2) + detail table with tag names |
| User of the Year | `vw_UserOfTheYear` | Table of the winner per year + bar chart of their contributions (page filter: RankNumber = 1) |
| Geography | `vw_Top50000UsersByCountry` | Azure Map with bubbles sized by number of top-50k users + ranked bar chart |

## Data refresh

Right-click a table -> Refresh (or Home -> Refresh) re-runs the SQL views.

---

(The rest of this file documents each view, for your presentation.)

---

## View 1 — `dbo.vw_TopLanguagesPerYear` (2 bars per year)
Rows: `YearPosted, RankNumber, RankLabel (Locul 1 / Locul 2), Tag, TimesUsed, ShareOfAllTagUsesPct`

Visual: **Clustered column chart** (or clustered bar chart)
- X axis: `YearPosted` (set Summarize = Don't summarize)
- Legend: `RankLabel` (or `RankNumber`)
- Values: `TimesUsed` (Sum)
- Tooltip (optional): `Tag`, `ShareOfAllTagUsesPct`

Alternative with tag names visible on the bars: use **Small multiples** —
X axis = `YearPosted`, Small multiples = `RankNumber`, Y = `TimesUsed`, and put `Tag`
as Data labels -> customize -> field `Tag`.

## View 2 — `dbo.vw_MonthlyPostViews` (monthly trends)
Rows: `YearPosted, MonthNumber, MonthName, DateKey, MonthLabel, PostsCreated, TotalViews, AvgViewsPerPost`

Important business logic: `TotalViews` favors OLD months (a post collects views over its
whole life, and the DB only stores lifetime ViewCount). The fair month-to-month trend is
**AvgViewsPerPost** — it answers "how well did a post created that month perform",
independent of how much time it had to collect views.

Visual: **Line and stacked column chart** (combo)
- X axis: `DateKey` or `MonthLabel` (sort by it; set as categorical, Don't summarize)
- Column values: `PostsCreated` (how much content the community produced)
- Line values: `AvgViewsPerPost` (the actual trend)
- Optional page-level visual: a line chart with `TotalViews` next to it to show why
  we do NOT use it for the trend (great "insight" talking point for the presentation).

## View 3 — `dbo.vw_UserOfTheYear` (user of the year)
Rows: top-5 contributors per year, `RankNumber, YearPosted, UserId, DisplayName, Reputation, Questions, Answers, Comments, TotalContributions`

Visuals:
- **Card / KPI per year**: filter `RankNumber = 1` + a Year slicer -> shows the "User of the Year".
- **Table visual**: `YearPosted, DisplayName, TotalContributions, Reputation` (filter RankNumber = 1).
- **Stacked bar chart** per selected year: `Questions / Answers / Comments` as the
  composition of the contribution for the top-5 (filter RankNumber <= 5).

## View 4 — `dbo.vw_Top50000UsersByCountry` (world map)
Rows: `Country, UsersInTop50k`

Visual: **Map** (or Filled map)
- Location: `Country`  -> IMPORTANT: select the field and set
  **Data category = Country** (Column tools ribbon), otherwise Bing may not geocode it.
- Size: `UsersInTop50k` (Sum)
- Tooltips: `UsersInTop50k`
- Style: keep bubbles ("circle" style), set bubble size scaling sensibly.

Logic to explain: users are ranked by Reputation; the top 50,000 locations are parsed
from the free-text `Location` column via a country-alias list (longest alias wins, e.g.
"New Mexico" -> United States, not Mexico). Locations that cannot be mapped are simply
excluded from the map.

---

## Suggested report structure (3+ pages)
1. **Overview / Activity** — page with View 2 combo chart + a few cards (total posts, avg views).
2. **Languages** — View 1 clustered columns, year slicer.
3. **Top contributors** — View 3 KPI cards + podium table + composition bars.
4. **Geography** — View 4 world map + ranked bar list of countries next to it.

Tip: put slicers (Year) on pages 1-3 and keep them synced where relevant.
