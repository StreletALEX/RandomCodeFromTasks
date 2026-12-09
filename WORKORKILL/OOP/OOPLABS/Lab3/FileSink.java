import java.io.FileWriter;
import java.io.IOException;
import java.io.PrintWriter;

// Appends the line to a text file. One implementation of Sink.
// The file name comes through the constructor.
public class FileSink implements Sink {
    private final String path;

    public FileSink(String path) {
        this.path = path;
    }

    @Override
    public void write(String line) {
        // append = true, so the file is never erased between runs
        try (PrintWriter out = new PrintWriter(new FileWriter(path, true))) {
            out.println(line);
        } catch (IOException e) {
            // A failing file must not crash the whole program, just report it
            System.err.println("FileSink " + path + ": " + e.getMessage());
        }
    }
}
