import java.time.LocalTime;
import java.time.format.DateTimeFormatter;

// Turns the message into ONE JSON object on one line (a structured log).
// No JSON library is used, just a string - so every value inside the JSON
// must be escaped by hand (a message containing a " would otherwise break it).
public class JsonFormatter implements Formatter {
    @Override
    public String format(LogLevel level, String name, String message, Object... args) {
        // Same placeholder logic as the pattern formatter, so "%" arguments work here too
        String msg = PatternFormatter.fillArgs(message, args);
        return "{\"time\": \"" + LocalTime.now().format(DateTimeFormatter.ofPattern("HH:mm:ss"))
                + "\", \"level\": \"" + level
                + "\", \"logger\": \"" + escape(name)
                + "\", \"message\": \"" + escape(msg) + "\"}";
    }

    // Escapes the characters that would break the JSON string:
    // \ first (so we do not double the backslashes we add), then ", then newlines
    private static String escape(String value) {
        return value.replace("\\", "\\\\")
                    .replace("\"", "\\\"")
                    .replace("\n", "\\n");
    }
}
