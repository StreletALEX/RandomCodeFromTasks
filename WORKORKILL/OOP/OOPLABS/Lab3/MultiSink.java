import java.util.List;

// A Sink made of sinks: writes every line to all the sinks it holds.
// It is itself a Sink, so it can even hold other MultiSinks.
public class MultiSink implements Sink {
    private final List<Sink> sinks;

    public MultiSink(List<Sink> sinks) {
        this.sinks = sinks;
    }

    @Override
    public void write(String line) {
        for (Sink sink : sinks) sink.write(line);
    }
}
