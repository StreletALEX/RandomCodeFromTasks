# Laboratory Work: Databases Course
### Software Engineering

This semester you will have 1 laboratory work which is a single project consisting of 4 checkpoints. For each checkpoint you will have a separate mark, and your final mark for laboratory works for this semester will be a medium of marks for those 4 checkpoints.

The laboratory work is a mini Data Engineering project where you will learn how to analyze data, load it into a database applying cleansing and deduplication, create stored procedures and views, prepare data for analysis and drive meaningful conclusions based on it. The final output of your project will be a report in PowerBI; you will have to analyze the data and decide on your own what meaningful insights and metrics can be reported. You will work with the snapshot of Stack Overflow database.

---

## Checkpoint #1

You will have to install MS SQL Server and SSMS on your laptops, restore a backup of Stack Overflow database, explore data and decide what helpful statistics can be driven from the data. Note that this checkpoint will help you in checkpoint #3, so think carefully about the insights/patterns to search for.

### TODOs

- Install MS SQL Server and SSMS on your laptop.
  **Note:** if you are a Linux/Mac user and MS SQL is hard to install for you, you may use Postgres, but remember that it is preferable to build the final report in PowerBI, and you will have either to use PowerBI online or to install it on a VM (where you can also install MS SQL).
- To get familiar with the database, download and restore a tiny backup of the Stack Overflow database and prepare queries for your future metrics or pages for your report. Be unique and try to search for something interesting in data.

**MS SQL Server:**

- **Tiny:** 1.5GB database as of 2009 (1GB direct download from GitHub). Expands to a ~1.5GB database called StackOverflowMini with data from 2008-2009. Useful if you want to quickly deploy a Docker container with SQL Server on a Mac, but not very useful for query tuning demos because the data is so small.
- **Small:** 10GB database as of 2010 (direct download, torrent or magnet). Expands to a ~10GB database called StackOverflow2010 with data from the years 2008 to 2010. If all you need is a quick, easy, friendly database for demos, and to follow along with code samples, this is all you probably need.
- **Medium:** 50GB database as of 2013 (10GB direct download, torrent or magnet). Expands to a ~50GB database called StackOverflow2013 with data from 2008 to 2013. Used in Fundamentals classes because it's big enough that slow queries will actually be kinda slow.

**For Postgres (if you are a Linux/Mac user):**

- **Large:** 202GB database as of 2024-04: 24GB torrent (magnet). Expands to a ~124GB Postgres 18 dump file, which then restores to a ~110GB database. You'll need roughly 250GB free altogether. Because it's so large, it is only distributed with BitTorrent, not direct download links. For more information about how to restore it, read the included readme and the linked post.

### Remaining TODOs

- After getting familiar, install the **medium backup**, run queries again and see how your metrics change, look at data in a timeline, search for outliers and think how to report them. **Note: you will work with the medium backup of the Stack Overflow DB for this project.**
- Prepare at least 5 most interesting queries to report insights you found and be ready to present them and explain your decisions.

**Deadline:** 29.10.2026

**Output:** minimum 5 queries with explained meaningful insights

**Presentation:** in class, 5-7 min per student

---

## Checkpoint #2

You will have to write stored procedures which load new data into your database. Handle cleansing data, deduplication, truncation errors etc. Pick one type of slowly changing dimensions (not type 1, which is the easiest one :)) and apply this logic in your stored procedures to handle historical data.

### TODOs

- Watch the video of SCD types, pick a type of SCD (not type 1).
- Prepare 3 stored procedures and make sure they work.
  **Hint:** to test your SPs you can use data from the tiny Stack Overflow DB to load data into Medium.
- Be ready to present in 5 min your work and execute SPs to show they work.
  **Hint:** you can run counts BEFORE vs AFTER, and run SPs multiple times to load the same data to see that no duplicates appear (otherwise your metric in the future report will be false-positive high or simply incorrect).

**Deadline:** 05.11.2026

**Output:** at least 3 stored procedures to populate 3 different tables in your databases, run them in front of the teacher to prove it works, and explain your decision about the SCD type chosen.

**Presentation:** in class, 5-7 min per student

---

## Checkpoint #3

You will have to create views in your database which will serve your future reporting layer in PowerBI. Those views will be a kind of Data Marts: independent pieces of business logic dedicated to a single-purpose set of metrics. Here you have to remember your checkpoint #1 and transform the queries you prepared there into views.

### TODOs

- Take queries from checkpoint #1 and transform them into views; you can write more queries or even transform them into more complex metrics. You decide on your own how many views you have. **Do not put everything into 1 general-purpose view**, as this is a bad practice. Better to have more views, each for a set of metrics dedicated to 1 piece of business logic (or even 1 metric if it is too complex). Be ready to present and explain your logic and decisions, and start thinking about charts and visuals which help users of your future report to understand the data better.
- Create at least 2 pages in your report. Use measures if you really need them, but all complex calculations should be done in your views from checkpoint #3.

**Deadline:** 12.11.2026

**Output:** views for your reporting layer (you decide how many, but >= 3; if you can/want more, do more)

**Presentation:** in class, 5-7 min per student

---

## Checkpoint #4

You will have to prepare a report in PowerBI. Import views prepared in checkpoint #3 and build visuals on that data.

**Deadline:** 03.12.2026

**Note about deadline:** the presentation will be in front of your teammates, the teacher and Boris; you will have 5-7 min to present your report and explain why the metrics you have are helpful and what business values can be achieved from them. This is why presentations will start on 19.11.2026, to let you all present your work. You will have a document where you will book a slot for presentation. Do not wait until 03.12.2026; if you are ready, present earlier. The lecture of 10.12.2026 is reserved for those students who did not present any checkpoint because of absence, illness, etc.

**Output:** report in PowerBI

**Presentation:** in front of the group, 5-7 min per student

---

## Rules of the Game

- If you are late for a checkpoint by 1 week, you get **-1 point** for your mark for that checkpoint.
- If you are late for a checkpoint by more than 1 week, you will have to do an additional task to get a mark for that checkpoint. If you do not do it, you are not eligible for the final exam and see you on reexamination.
- If you are constantly late or absent from laboratory work sessions, your final mark for laboratory works will be penalised.
- You can use AI to get help with an idea of metrics for your report, but do not rely on it 100%; use it just for routine work.
- If you are a crazy person who likes data and you bring your own analysis/project on any dataset or database you like, you can present it anytime and you will be considered for an **auto 10 for the final exam**. But your project must be similar to our laboratory work: make sure you visualise your analysis (preferably PowerBI, but if not, you can use a Python notebook or any other tool you want) and you have scripts/stored procedures/ETLs to load new data into your database.

---

## Useful Resources

### Checkpoint #1

- MS guide: https://learn.microsoft.com/en-us/sql/database-engine/install-windows/install-sql-server?view=sql-server-ver17
- Install SQL Server: https://www.youtube.com/watch?v=Cr58jAj_YAc
- MS SQL Server essentials: https://www.youtube.com/watch?v=TDKoTItCVMU
- Guide on Stack Overflow DB: https://www.brentozar.com/archive/2018/08/a-presenters-guide-to-the-stack-overflow-database/
- Stack Overflow DB download: https://www.brentozar.com/archive/2015/10/how-to-download-the-stack-overflow-database-via-bittorrent/
- Interesting queries for Stack Overflow DB (to get inspired for reports): https://data.stackexchange.com/stackoverflow/queries

### Checkpoint #2

- Slowly Changing Dimensions: https://www.youtube.com/watch?v=emQM9gYh0Io
- SQL Server Stored Procedures: https://www.youtube.com/watch?v=DX8I5SmB6jo

### Checkpoint #3

- SQL Server views: https://www.youtube.com/watch?v=n17RCiV5xpA

### Checkpoint #4

- PowerBI Download: https://www.microsoft.com/en-us/download/details.aspx?id=58494
- PowerBI course: https://www.youtube.com/watch?v=PDXpM7IvXis&list=PLNcg_FV9n7qZge4KDGqGtqgiuVuhVZWzu
