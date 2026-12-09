# Laboratory Report - Formatters, Sinks, and Display Shop

**Student:** Strelet Alexandru
**Programming language:** Java
**Track:** Display Shop

## 1. The logger, split in three

`Logger` has one job: it keeps the name and the shared minimum level, and decides if a message should be logged. `Formatter` owns the format string and turns the level, name and message into a finished line. It never prints. `ConsoleSink` receives a finished line and prints it.

The pipeline is `logger.info(...)` -> level check -> `formatter.format(...)` -> `sink.write(line)`.

If the message itself contains `%n`, it is not replaced by the logger name. The formatter first fills the message arguments, then replaces `%t`, `%l`, `%n`, `%r`, and `%m` last, so the text that comes from the message is never scanned again:

```java
output = output.replace("%n", name);
output = output.replace("%r", randomMessage(level));
output = output.replace("%m", msg); // last
```

I think this is the right behavior, because the message belongs to the user and should be printed as written.

The `System.out.println` that was in `Logger.log` was removed and now lives only in `ConsoleSink.write(line)`. The `compare...` methods in `Display` still print their result with `System.out`, because that is the output of the shop (the answer to a command), not a log message.

## 2. Composition and aggregation

```java
public Logger(String name) {
    this(name, new Formatter(), new ConsoleSink());
}

public Logger(String name, Formatter formatter, ConsoleSink sink) {
    this.name = name;
    this.formatter = formatter;
    this.sink = sink;
}
```

The first constructor is composition: the logger creates its own formatter and sink, nobody else has a reference to them, so they live and die with the logger. The second is aggregation: the formatter and sink are created outside and can outlive the logger or be shared by many loggers.

Other examples in the shop:

- Composition: `ParenthesesValidator` has `new Logger("Parentheses")`, so it gets a private formatter and sink.
- Aggregation: `Main` creates one `Formatter` and one `ConsoleSink` and gives them to two loggers, `Parser` and `Manager`. Then `DisplayManager` receives the manager logger in its constructor (`new DisplayManager(name, managerLog)`), it does not create it.
- Aggregation also describes managers and displays: a `Display` is created in `Main` first and only later assigned, so it exists before any manager knows about it. The manager only keeps a reference in its list.

In `input.txt`, the Dell display is assigned to both Bob and Alice, and Bob sells it. Alice still shows it. `buyDisplay` removes the reference only from Bob's list, and Alice's list still holds a reference to the same `Display` object, so it is not destroyed. `ASSIST Alice` compares the Apple and the Dell display.

## 3. Static vs shared objects

In Lab 1 the format was static, so every logger used the same one. Now the format is an object. I gained flexibility: loggers can share one formatter (`Parser` and `Manager`) or have a different one (`new Logger("Special", new Formatter("%l >> %m"), console)`), and the formatter can be tested without printing. I lost the single place to change the format for every logger at once; now I would have to call `setFormat` on every formatter that exists.

The level is still static because the minimum level is normally one global setting for the whole program, and it is useful to switch everything to TRACE with one line. I would keep it static here. If I needed Parser at TRACE and Manager at INFO, I would move it into the logger.

## 4. Track 1: Display Shop

`Main` reads the file with `CommandReader.readLines`, then calls `parseCommand(lineNo, line)` for every line. The method trims the line, ignores empty lines and comments, splits it on whitespace, and uses a `switch` on the first word. `expect(words, n)` checks the number of words, and `requireDisplay` / `requireManager` search the lists and throw an `IllegalArgumentException` if the object does not exist. The loop in `main` catches the exception and logs one ERROR with the line number, then continues with the next line. `NumberFormatException` is caught first, because it is a subclass of `IllegalArgumentException`. If the file does not exist, an ERROR is logged and the program stops without a crash.

Commands are case-sensitive, so `assist carol` is an unknown command.

Problems in `shop-tuesday.txt` (line numbers are from the file):

| Line | Problem | Level |
|---|---|---|
| 5 | ppi `abc` is not a number | ERROR |
| 6 | `DISPLAY` has a missing ppi | ERROR |
| 7 | manager Carol already exists | WARN |
| 9 | manager Dave does not exist | ERROR |
| 10 | display Philips-Evnia does not exist | ERROR |
| 12 | BenQ is already assigned to Carol | WARN |
| 14 | `BUY` of Asus, which was never created (line 6 failed) | ERROR |
| 15 | `SELL` is an unknown command | ERROR |
| 16 | `assist` in lowercase is unknown | ERROR |
| 19 | second `BUY` of BenQ, no longer assigned to Carol | ERROR |
| 20 | `ASSIST Carol` with fewer than 2 displays | WARN |
| 21 | `COMPARE` has only one argument | ERROR |

I used WARN when the program state is still correct and nothing is lost: a duplicate manager or duplicate assignment changes nothing, and a manager with no displays has simply nothing to compare. I used ERROR when the command cannot be executed at all. Line 18 also gives a WARN, `Carol has no displays left`, which is my own suggestion from the handout.

How each class gets its logger: `Main` creates the shared formatter and sink and the `Parser` and `Manager` loggers. `DisplayManager` receives its logger from outside (aggregation). `Display` has no logger because it only prints comparison results. `ParenthesesValidator` creates its own (composition), as in Lab 1.

Bonus (varargs): `logger.info("Pair found at % and %", 3, 7)` replaces each `%` with the next argument. If there are more `%` than arguments, the extra `%` stays in the text. If there are more arguments than `%`, the extra arguments are ignored. A literal `%` is written as `%%`. The message is formatted after the level check, because `Logger.log` returns before calling the formatter, so a filtered message costs no formatting work.

## 5. Reflection

I stared the longest at the parser. My first version put all words of the file in one list and moved an index `i` through it, so one bad line created several errors, because the words that were not consumed were read as new commands. What fixed it was parsing line by line, which also matches the handout (`parseCommand(line)`) and removed the index.

With more time I would replace the `findManager` / `findDisplay` loops with maps, add tests for each command and for the formatter, and move the level into the logger so different loggers can have different levels.

**How to run:** `javac *.java && java Main input2.txt` (default file is `input.txt`). `java Main --validate` runs the parentheses validator with the new logger.
