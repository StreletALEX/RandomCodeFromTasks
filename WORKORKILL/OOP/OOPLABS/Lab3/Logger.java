// The Logger decides IF a message is logged (level check).
// It does not know how a line looks (Formatter) or where it goes (Sink).
public class Logger {
    private final String name;           // name of this logger, shown with %n
    private LogLevel level;              // minimum level of THIS logger (per logger now)
    private final Formatter formatter;   // builds the line
    private final Sink sink;             // receives the finished line (console, file, multi...)

    // Aggregation: formatter and sink are created outside and can be shared.
    // Logger knows only the Formatter and Sink interfaces, and receives its level
    // through the constructor (usually from the LoggerFactory and the config file).
    public Logger(String name, LogLevel level, Formatter formatter, Sink sink) {
        this.name = name;
        this.level = level;
        this.formatter = formatter;
        this.sink = sink;
    }

    // Change the minimum level of this logger later
    public void setLevel(LogLevel newLevel) { level = newLevel; }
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
