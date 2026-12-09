import java.util.ArrayList;
import java.util.List;

// Builds Loggers from the config file: level, formatter and sinks all come from it.
// Change the file, you change the runtime - no code changes, no recompiling.
// This is the place where the concrete sink and formatter classes are chosen.
public class LoggerFactory {
    private final Config config;
    private final LogLevel level;

    public LoggerFactory(Config config) {
        this.config = config;
        // The level is needed before any logger exists, so read it here.
        // A missing log.level is a small problem: default INFO.
        // A bad level (log.level = LOUD) is a real error: ConfigException.
        String levelText = config.getOr("log.level", "INFO").trim();
        try {
            this.level = LogLevel.valueOf(levelText);
        } catch (IllegalArgumentException e) {
            throw new ConfigException("log.level: unknown level \"" + levelText + "\"");
        }
    }

    // Creates a logger with the given name; everything else comes from the file
    public Logger create(String name) {
        return new Logger(name, level, buildFormatter(), buildSink());
    }

    // log.format = pattern (with an optional log.pattern) or json / structured
    private Formatter buildFormatter() {
        String format = config.getOr("log.format", "pattern").trim();
        return switch (format) {
            case "pattern" -> new PatternFormatter(config.getOr("log.pattern", "[%t] [%l] %n: %m"));
            case "json", "structured" -> new JsonFormatter();
            default -> throw new ConfigException("log.format: unknown format \"" + format + "\" (use pattern or json)");
        };
    }

    // log.sinks = console, file (comma separated). "file" needs the log.file key.
    private Sink buildSink() {
        String sinksText = config.getOr("log.sinks", "console");
        List<Sink> sinks = new ArrayList<>();
        for (String part : sinksText.split(",")) {
            String sinkName = part.trim();
            if (sinkName.isEmpty()) continue;
            switch (sinkName) {
                case "console" -> sinks.add(new ConsoleSink());
                case "file" -> {
                    // Our choice: a missing log.file is an error, not a silent default.
                    // Writing logs to an unexpected default file hides mistakes;
                    // a clear ConfigException tells the user to fix the config.
                    String file = config.get("log.file");
                    if (file == null)
                        throw new ConfigException("log.sinks has \"file\" but the key log.file is missing");
                    sinks.add(new FileSink(file));
                }
                default -> throw new ConfigException("log.sinks: unknown sink \"" + sinkName + "\"");
            }
        }
        if (sinks.isEmpty())
            throw new ConfigException("log.sinks: no sink was configured (\"" + sinksText + "\")");
        // One sink -> use it directly, several sinks -> wrap them in a MultiSink
        return sinks.size() == 1 ? sinks.get(0) : new MultiSink(sinks);
    }
}
