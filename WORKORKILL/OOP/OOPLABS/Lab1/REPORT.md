# Laboratory Report — Logger and Parentheses Validator

**Student:** Strelet Alexandru  
**Programming language:** Java

## 1. Program Structure

The `Logger` class prints messages to the console. It only prints messages that meet the selected log level. It can also change how messages look by using placeholders such as `%t`, `%l`, `%n`, `%m`, and `%r`. The logger only works with messages and their levels. It does not check parentheses.

The `ParenthesesValidator` class checks if parentheses in a string are in the correct order and have matching pairs. It uses a counter called `open` to count opening parentheses that have not been closed yet.

The two classes work together using composition. The validator contains a logger:

`private final Logger logger = new Logger("Parentheses");`

During validation, the validator uses methods such as `logger.trace()`, `logger.info()`, `logger.warn()`, and `logger.error()` to print messages about what is happening.

The connection works in one direction only. The validator uses the logger, but the logger does not depend on the validator.

## 2. Classes and Objects

A class is like a blueprint for creating objects. It describes what an object contains and what it can do.

For example, the `Logger` class has a `name` and methods for printing messages. The `ParenthesesValidator` class contains the code that checks parentheses.

An example of creating an object is:

`new Logger("Parentheses")`

This creates a new logger object with the name `"Parentheses"`. Every time we use `new`, a new object is created with its own instance variables.

The state of a `Logger` object includes its name. The state of a `ParenthesesValidator` object includes the logger it uses.

The `level` and `format` variables are different because they are static. This means they are shared by all logger objects instead of having a separate copy for each object.

## 3. Static and Instance Members

In the `Logger` class, `level` and `format` are static variables. The methods `setLevel()` and `setFormat()` are also static.

```java
private static LogLevel level = LogLevel.INFO;
private static String format = "[%t] [%l] %n: %m";
```

These variables are static because all logger objects must use the same settings. This means they share the same minimum log level and message format.

The `name` variable is an instance variable:

`private final String name;`

Each logger object has its own name. For example, one logger can be called `"Parentheses"` and another can be called `"Demo"`.

When we change the log level, the change affects all logger objects. This is because there is only one shared `level` variable.

In `Main.java`, I demonstrated this with the following code:

```java
Logger.setLevel(LogLevel.TRACE);
// All loggers can now print TRACE messages.

Logger.setLevel(LogLevel.ERROR);
// All loggers now print only ERROR messages.
```

After calling `Logger.setLevel(LogLevel.ERROR)`, the `"Parentheses"` logger no longer prints INFO or TRACE messages. I did not need to change the logger object itself. This shows that the log level is shared by all logger objects.

## 4. Methods and Responsibilities

The `log()` method is the main method in the `Logger` class. It receives a message level and some text. It checks whether the message should be printed. If the message level is too low, it is ignored. Otherwise, the message is formatted and printed.

```java
public void log(LogLevel msgLevel, String message) {
    if (msgLevel.ordinal() < level.ordinal()) {
        return;
    }
    System.out.println(formatMessage(msgLevel, message));
}
```

The log levels are ordered from lowest to highest: TRACE, INFO, WARN, and ERROR. The `ordinal()` method gives each level a number, which allows the program to compare them.

The methods `trace()`, `info()`, `warn()`, and `error()` are shortcuts. Each one calls `log()` with the correct level.

The `ParenthesesValidator` class uses a logger instead of printing messages by itself. This is because checking parentheses and printing messages are two different tasks.

The validator checks the parentheses, while the logger prints messages. This makes the code easier to understand and allows the logger to be used in other classes. We can also change the log level and format without changing the validator.

For example, the validator calls the logger's `info()` method like this:

```java
logger.info("Matching pair found: '(' closed at position " + i);
```

This prints an information message when a matching pair is found.

## 5. Testing and Correctness

A valid input is `"()"`. The program returns `true` because the parentheses match.

An invalid input is `"("`. The program returns `false` because the opening parenthesis has no closing pair. It also prints an ERROR message explaining the problem.

I tested all four cases required by the laboratory: `()`, `)((()))`, `(`, and `(())((()())())`. The results match the expected results shown in the laboratory PDF.

The program checks the string one character at a time. When it finds `'('`, it increases the `open` counter. When it finds `')'`, it decreases the counter, but only if `open` is greater than zero.

If a closing parenthesis appears when `open` is zero, the string is invalid. The program prints a WARN message and stops checking the string.

At the end, if `open` is greater than zero, some opening parentheses were never closed. In this case, the string is also invalid.

A string is valid only when every opening parenthesis has a matching closing parenthesis in the correct order.

One useful test was `")((()))"`. This string starts with a closing parenthesis, so it is invalid.

This test helped me check that the program handles this situation correctly. If I decreased the counter without checking whether `open` was greater than zero, the counter would become `-1`. The final check would not detect the error, and the program could incorrectly return `true`.

By checking `open > 0` before decreasing the counter, I made sure that a closing parenthesis cannot appear before its matching opening parenthesis. The program reports this problem immediately with a WARN message.

## 6. Reflection

The most important thing I learned about object-oriented programming was the difference between static and instance members.

The `level` and `format` variables are shared by all logger objects, while the `name` variable belongs to each individual logger. A single call to `Logger.setLevel()` changes how all loggers work. I demonstrated this in `Main.java` using the TRACE, INFO, and ERROR levels.

If I had more time, I would improve the program in two ways.

First, I would use a stack instead of a counter in the validator. A stack would help me track matching parentheses more easily and support other types of brackets, such as `[]` and `{}`.

Second, I would improve the logger so that it could save messages to a file as well as print them to the console. I would also add a way to print the `%` character in a message without treating it as a placeholder.