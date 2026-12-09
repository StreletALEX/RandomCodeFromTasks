// Prints the line to the console. One implementation of Sink.
public class ConsoleSink implements Sink {
    @Override
    public void write(String line) {
        System.out.println(line);
    }
}
