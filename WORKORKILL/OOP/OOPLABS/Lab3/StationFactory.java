import java.util.ArrayList;
import java.util.List;

// Turns the "station.*" lines of the config file into CarStations:
//     station.north = ELECTRIC PEOPLE circular 8
//     name            fuel    restaurant queue [capacity]
// This is the ONLY place in the program where concrete classes are chosen:
// circular -> CircularQueue, array -> GrowableQueue, NONE -> NoDining...
// Everywhere else the code talks to interfaces.
// A broken station line (unknown fuel, unknown queue type, circular without
// a capacity) is a ConfigException: stations are important, so the program closes.
public class StationFactory {
    private final LoggerFactory loggers;
    private final Stats stats;

    public StationFactory(LoggerFactory loggers, Stats stats) {
        this.loggers = loggers;
        this.stats = stats;
    }

    // Builds ONE station from its name and its config value
    public CarStation create(String name, String spec) {
        Logger log = loggers.create("Station." + name);

        String[] w = spec.trim().split("\\s+");
        if (w.length < 3 || w.length > 4)
            throw new ConfigException("station " + name + ": expected \"fuel restaurant queue [capacity]\", got \"" + spec + "\"");

        // The fuel service: exactly one, electric or gas, never both
        Refuelable fuel = switch (w[0]) {
            case "ELECTRIC" -> new ElectricStation(stats, log);
            case "GAS" -> new GasStation(stats, log);
            default -> throw new ConfigException("station " + name + ": unknown fuel \"" + w[0] + "\" (use ELECTRIC or GAS)");
        };

        // The restaurant: for people, for robots, or none at all
        Dineable dining = switch (w[1]) {
            case "PEOPLE" -> new PeopleDinner(stats, log);
            case "ROBOTS" -> new RobotDinner(stats, log);
            case "NONE" -> new NoDining(); // the Null Object: no null checks later
            default -> throw new ConfigException("station " + name + ": unknown restaurant \"" + w[1] + "\" (use PEOPLE, ROBOTS or NONE)");
        };

        // The queue: the word in the config decides the concrete class
        int capacity = readCapacity(name, spec, w);
        Queue<Car> queue = switch (w[2]) {
            case "circular" -> {
                if (capacity < 0) // circular MUST have a capacity, it is a fixed-size queue
                    throw new ConfigException("station " + name + ": queue circular needs a capacity");
                yield new CircularQueue<>(capacity);
            }
            case "linked" -> new LinkedQueue<>(); // no capacity needed
            case "array" -> capacity > 0 ? new GrowableQueue<>(capacity) : new GrowableQueue<>(); // capacity optional: initial size
            default -> throw new ConfigException("station " + name + ": unknown queue type \"" + w[2] + "\"");
        };

        log.info("Station % built: fuel=% restaurant=% queue=%(%)", name, w[0], w[1], w[2],
                capacity < 0 ? "-" : String.valueOf(capacity));
        return new CarStation(name, queue, fuel, dining, stats, log);
    }

    // Builds every station found in the config, in the order of the file.
    // A broken station line is logged as ERROR and SKIPPED, so the program can
    // continue with the stations it could build (stations-broken.conf must run).
    public List<CarStation> fromConfig(Config config) {
        List<CarStation> stations = new ArrayList<>();
        Logger log = loggers.create("StationFactory");
        for (String key : config.keys())
            if (key.startsWith("station."))
                try {
                    stations.add(create(key.substring("station.".length()), config.get(key)));
                } catch (ConfigException e) {
                    log.error("%", e.getMessage()); // the station is lost, the program is not
                }
        if (stations.isEmpty())
            throw new ConfigException("no station.* lines found in the config");
        return stations;
    }

    // The optional 4th word, -1 when missing. A non-number is a broken config.
    private static int readCapacity(String name, String spec, String[] w) {
        if (w.length < 4) return -1;
        try {
            return Integer.parseInt(w[3]);
        } catch (NumberFormatException e) {
            throw new ConfigException("station " + name + ": capacity \"" + w[3] + "\" is not a number (\"" + spec + "\")");
        }
    }
}
