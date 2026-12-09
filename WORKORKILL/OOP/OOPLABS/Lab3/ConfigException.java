// Thrown when the config itself is invalid (bad level, unknown sink, unreadable file...).
// It is UNCHECKED (extends RuntimeException) because we deliberately never catch it
// deep inside the program: config errors reach main(), which exits with a short message.
public class ConfigException extends RuntimeException {
    public ConfigException(String message) {
        super(message);
    }
}
