import java.time.LocalTime;
import java.time.format.DateTimeFormatter;

// The Lab 2 formatter, now an implementation of the Formatter interface.
// It turns level + name + message into a finished line of text using a pattern.
// It never prints anything.
public class PatternFormatter implements Formatter {
    // Random texts used by %r, one group for each level
    private static final String[] traceTexts = { "Stepping through the details", "Still following the program flow", "Checking the next step" };
    private static final String[] infoTexts = { "Operation completed", "Everything looks good", "Here is your result" };
    private static final String[] warnTexts = { "Something looks odd, but we can continue", "Unexpected situation detected", "Proceeding with caution" };
    private static final String[] errorTexts = { "Operation failed", "Something went wrong", "Invalid input detected" };

    private String format;

    // %t = time, %l = level, %n = logger name, %m = message, %r = random text for the level
    public PatternFormatter() {
        this("[%t] [%l] %n: %m");
    }

    // Use your own format, for example new PatternFormatter("%l >> %m")
    public PatternFormatter(String format) {
        this.format = format;
    }

    public String getFormat() { return format; }
    public void setFormat(String newFormat) { format = newFormat; } // change the format later

    // Pick a random text that matches the level (used by %r)
    private String randomMessage(LogLevel level) {
        String[] texts = switch (level) {
            case TRACE -> traceTexts;
            case INFO -> infoTexts;
            case WARN -> warnTexts;
            default -> errorTexts;
        };
        return texts[(int) (Math.random() * texts.length)];
    }

    // Replaces every bare "%" with the next argument ("%%" stays one "%").
    // Static so other formatters (like JsonFormatter) reuse the same logic.
    static String fillArgs(String message, Object[] args) {
        StringBuilder sb = new StringBuilder();
        int next = 0; // index of the next argument to use
        for (int i = 0; i < message.length(); i++) {
            char c = message.charAt(i);
            if (c != '%') {
                sb.append(c); // normal character, copy it
            } else if (i + 1 < message.length() && message.charAt(i + 1) == '%') {
                sb.append('%'); // "%%" -> one "%"
                i++;            // skip the second "%"
            } else if (next < args.length) {
                sb.append(args[next++]); // replace "%" with the next argument
            } else {
                sb.append(c); // more % than arguments: keep it
            }
        }
        return sb.toString();
    }

    // Builds the finished line (this is the one method the interface asks for)
    @Override
    public String format(LogLevel level, String name, String message, Object... args) {
        String msg = fillArgs(message, args); // first put the arguments into the message
        String output = format;
        output = output.replace("%t", LocalTime.now().format(DateTimeFormatter.ofPattern("HH:mm:ss")));
        output = output.replace("%l", level.toString());
        output = output.replace("%n", name);
        output = output.replace("%r", randomMessage(level));
        output = output.replace("%m", msg); // last, so a "%n" inside the message is not replaced
        return output;
    }
}
