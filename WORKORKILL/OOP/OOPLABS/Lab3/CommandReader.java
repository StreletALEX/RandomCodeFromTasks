import java.io.IOException;
import java.nio.file.Files;
import java.nio.file.Path;
import java.util.List;

public class CommandReader {
    public static List<String> readLines(String path, Logger logger) {
        try {
            return Files.readAllLines(Path.of(path));
        } catch (IOException e) {
            logger.error("Cannot read file: %", path);
            return List.of();
        }
    }
}
