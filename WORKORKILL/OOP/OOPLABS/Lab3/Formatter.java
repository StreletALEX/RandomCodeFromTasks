// The Formatter interface: HOW a finished log line looks (pattern, JSON, ...).
// The Logger only knows this interface, never a concrete formatter.
public interface Formatter {
    // Turns level + name + message (+ arguments) into a finished line of text.
    String format(LogLevel level, String name, String message, Object... args);
}
