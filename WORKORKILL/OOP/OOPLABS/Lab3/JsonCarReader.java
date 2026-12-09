import java.io.IOException;
import java.nio.file.Files;
import java.nio.file.Path;
import java.util.ArrayList;
import java.util.List;
import java.util.regex.Matcher;
import java.util.regex.Pattern;

// Reads cars from a JSON file produced by the generator (a JSON array of
// flat objects, one per line). No JSON library is used: the objects are flat,
// so every field is found with a small regular expression.
// The file name and the logger come through the constructor.
public class JsonCarReader implements CarReader {
    // finds the raw value of "key": a quoted string, or a bare token (number, boolean, null)
    private static final Pattern FIELD = Pattern.compile("\"([^\"]+)\"\\s*:\\s*(\"[^\"]*\"|[^,}\\]\\s]+)");

    private final String path;
    private final Logger logger;
    private int rejected;

    public JsonCarReader(String path, Logger logger) {
        this.path = path;
        this.logger = logger;
    }

    @Override
    public List<Car> readCars() {
        List<Car> cars = new ArrayList<>();
        String text;
        try {
            text = Files.readString(Path.of(path));
        } catch (IOException e) {
            logger.error("Cannot read car file \"%\": %", path, e.getMessage());
            return cars; // nothing to read, keep the program running
        }

        // The array is [ {...}, {...}, ... ] - walk from '{' to the next '}'
        int i = 0;
        while (true) {
            int start = text.indexOf('{', i);
            if (start < 0) break;
            int end = text.indexOf('}', start);
            if (end < 0) {
                rejected++;
                logger.error("Car rejected: unfinished JSON object after position %", start);
                break;
            }
            String object = text.substring(start + 1, end);
            i = end + 1;
            try {
                Car car = parse(object);
                logger.trace("Read %", car);
                cars.add(car);
            } catch (InvalidCarException e) {
                rejected++;
                logger.error("Car rejected: %", e.getMessage());
            }
        }
        return cars;
    }

    // Parses ONE JSON object into a Car, or throws InvalidCarException with the reason
    Car parse(String object) throws InvalidCarException {
        String id = field(object, "id");
        String type = field(object, "type");
        String passengers = field(object, "passengers");
        String isDining = field(object, "isDining");
        String consumption = field(object, "consumption");

        int carId;
        if (id == null)
            throw new InvalidCarException("car without id: missing field \"id\"");
        try {
            carId = Integer.parseInt(id);
        } catch (NumberFormatException e) {
            throw new InvalidCarException("car id \"" + id + "\" is not a number");
        }

        // "passengers": null gives us the text null, which Car.of rejects.
        // The shared validation (type, passengers, isDining, consumption) lives in Car.of
        return Car.of(carId, unquote(type), "null".equals(passengers) ? null : unquote(passengers),
                unquote(isDining), unquote(consumption));
    }

    // The raw text of "key": value, or null when the field is missing entirely
    private static String field(String object, String key) {
        Matcher m = FIELD.matcher(object);
        while (m.find())
            if (m.group(1).equals(key)) return m.group(2).trim();
        return null;
    }

    // Removes the quotes of a JSON string; null and missing fields stay as they are
    private static String unquote(String value) {
        if (value == null || value.equals("null") || value.length() < 2) return value;
        if (value.startsWith("\"") && value.endsWith("\"")) return value.substring(1, value.length() - 1);
        return value;
    }

    @Override
    public int getRejectedCount() {
        return rejected;
    }
}
