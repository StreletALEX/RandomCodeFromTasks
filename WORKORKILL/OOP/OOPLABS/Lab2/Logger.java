// The Logger decides IF a message is logged (level check).
// It does not know how a line looks (Formatter) or where it goes (Sink).
public class Logger {
    // Minimum level shared by ALL loggers (static).
    // Default is INFO, but Main changes it with Logger.setLevel(...)
    private static LogLevel level = LogLevel.INFO;

    private final String name;           // name of this logger, shown with %n
    private final Formatter formatter;   // builds the line
    private final ConsoleSink sink;      // prints the line

    // Composition: the logger creates its own formatter and sink.
    // new Formatter() uses the default format "[%t] [%l] %n: %m" (change it in Formatter.java)
    public Logger(String name) {
        this(name, new Formatter(), new ConsoleSink());
    }

    // Aggregation: formatter and sink are created outside and can be shared
    public Logger(String name, Formatter formatter, ConsoleSink sink) {
        this.name = name;
        this.formatter = formatter;
        this.sink = sink;
    }

    // Change the minimum level for all loggers
    public static void setLevel(LogLevel newLevel) { level = newLevel; }
    public String getName() { return name; }

    // Short methods, one for each level. "Object... args" = any number of extra values
    public void trace(String message, Object... args) { log(LogLevel.TRACE, message, args); }
    public void info(String message, Object... args) { log(LogLevel.INFO, message, args); }
    public void warn(String message, Object... args) { log(LogLevel.WARN, message, args); }
    public void error(String message, Object... args) { log(LogLevel.ERROR, message, args); }

    public void log(LogLevel msgLevel, String message, Object... args) {
        // 1. Should it be logged? If the message level is below the minimum, stop here
        if (msgLevel.ordinal() < level.ordinal()) return;
        // 2. Ask the formatter for the finished line, 3. give it to the sink
        sink.write(formatter.format(msgLevel, name, message, args));
    }
}
