// The Sink interface: WHERE a log line goes (console, file, many sinks at once...).
// The Logger only knows this interface, never a concrete sink.
public interface Sink {
    void write(String line);
}
