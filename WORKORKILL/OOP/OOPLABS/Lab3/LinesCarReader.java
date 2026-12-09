import java.io.IOException;
import java.nio.file.Files;
import java.nio.file.Path;
import java.util.ArrayList;
import java.util.List;

// Reads cars from a text file, one car per line:
//   id type passengers isDining consumption     e.g.  1 GAS PEOPLE true 39
// The file name and the logger come through the constructor.
public class LinesCarReader implements CarReader {
    private final String path;
    private final Logger logger;
    private int rejected;

    public LinesCarReader(String path, Logger logger) {
        this.path = path;
        this.logger = logger;
    }

    @Override
    public List<Car> readCars() {
        List<Car> cars = new ArrayList<>();
        List<String> lines;
        try {
            lines = Files.readAllLines(Path.of(path));
        } catch (IOException e) {
            logger.error("Cannot read car file \"%\": %", path, e.getMessage());
            return cars; // nothing to read, keep the program running
        }

        for (String raw : lines) {
            String line = raw.trim();
            if (line.isEmpty() || line.startsWith("#")) continue; // comments and empty lines
            try {
                Car car = parse(line); // one line = one car, so a bad line cannot spoil the next ones
                logger.trace("Read %", car);
                cars.add(car);
            } catch (InvalidCarException e) {
                rejected++;
                logger.error("Car rejected: %", e.getMessage());
            }
        }
        return cars;
    }

    // Parses ONE line into a Car, or throws InvalidCarException with the reason
    Car parse(String line) throws InvalidCarException {
        String[] w = line.split("\\s+");
        if (w.length != 5)
            throw new InvalidCarException("car " + w[0] + ": expected 5 fields, got " + w.length + " (\"" + line + "\")");

        int id;
        try {
            id = Integer.parseInt(w[0]);
        } catch (NumberFormatException e) {
            throw new InvalidCarException("car id \"" + w[0] + "\" is not a number (\"" + line + "\")");
        }

        // The shared validation (type, passengers, isDining, consumption) lives in Car.of
        return Car.of(id, w[1], w[2].equals("null") ? null : w[2], w[3], w[4]);
    }

    @Override
    public int getRejectedCount() {
        return rejected;
    }
}
