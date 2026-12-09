import java.io.IOException;
import java.nio.file.Files;
import java.nio.file.Path;
import java.util.ArrayList;
import java.util.List;
import java.util.regex.Matcher;
import java.util.regex.Pattern;

public class Main {
    // All managers and displays created from the file are stored in these two lists
    private static final List<DisplayManager> managers = new ArrayList<>();
    private static final List<Display> displays = new ArrayList<>();

    // Two loggers, created in main() and used in the rest of the class
    private static Logger parser;      // logs what the parser does (create, warnings, errors)
    private static Logger managerLog;  // given to every DisplayManager

    public static void main(String[] args) {

        //java Main --run <stations config>                       run the car station (T1.5)
        if (args.length > 0 && args[0].equals("--run")) {
            String confPath = args.length > 1 ? args[1] : "stations-good.conf";
            try {
                runStation(confPath);
            } catch (ConfigException e) {
                // Bad config: a short message, no stack trace, non-zero exit
                System.err.println("Config error: " + e.getMessage());
                System.exit(1);
            }
            return; // stop here, do not run the shop
        }

        //java Main --stations                                    test CarStation + StationFactory (T1.4)
        if (args.length > 0 && args[0].equals("--stations")) {
            testStations();
            return; // stop here, do not run the shop
        }

        //java Main --services                                    test fuel, food and NoDining (T1.3)
        if (args.length > 0 && args[0].equals("--services")) {
            testServices();
            return; // stop here, do not run the shop
        }

        //java Main --queues                                      test the three queues (T1.2)
        if (args.length > 0 && args[0].equals("--queues")) {
            testQueues();
            return; // stop here, do not run the shop
        }

        //java Main --cars <cars file>                            test the car readers (T1.1)
        if (args.length > 0 && args[0].equals("--cars")) {
            String carPath = args.length > 1 ? args[1] : "cars.txt";
            try {
                LoggerFactory factory = new LoggerFactory(Config.load("logger.conf"));
                Logger carLog = factory.create("CarReader");
                // The file name decides the reader; the rest only knows the CarReader interface
                CarReader reader = carPath.endsWith(".json") ? new JsonCarReader(carPath, carLog)
                                                            : new LinesCarReader(carPath, carLog);
                List<Car> cars = reader.readCars();
                carLog.info("Read % valid cars, rejected %", cars.size(), reader.getRejectedCount());
            } catch (ConfigException e) {
                System.err.println("Config error: " + e.getMessage());
                System.exit(1);
            }
            return; // stop here, do not run the shop
        }

        //java Main --conf <config file>                          test the configurable logger (A3)
        if (args.length > 0 && args[0].equals("--conf")) {
            String confPath = args.length > 1 ? args[1] : "logger.conf";
            try {
                // level, formatter and sinks all come from the file
                LoggerFactory factory = new LoggerFactory(Config.load(confPath));
                Logger logger = factory.create("Demo");
                logger.trace("this is a % message", "TRACE");
                logger.info("Hello from the config file %", confPath);
                logger.warn("warning % of the configurable logger", 1);
                logger.error("error % of the configurable logger", 2);
            } catch (ConfigException e) {
                // Bad config: a short message, no stack trace, non-zero exit
                System.err.println("Config error: " + e.getMessage());
                System.exit(1);
            }
            return; // stop here, do not run the shop
        }

        //java Main --validate                                   test parentheses validator
        if (args.length > 0 && args[0].equals("--validate")) {
            for (String s : new String[] { "()", ")((()))", "(", "(())((()())())" })
                ParenthesesValidator.isValid(s);
            return; // stop here, do not run the shop
        }

        // %t = time, %l = level, %n = logger name, %m = message, %r = random text for the level
        Formatter formatter = new PatternFormatter("[%l] %n: %m");
        Sink sink = new ConsoleSink();

        // One formatter and one sink shared by both loggers (aggregation);
        // TRACE = show everything, INFO = hide TRACE, WARN = only WARN + ERROR, ERROR = only ERROR
        parser = new Logger("Parser", LogLevel.TRACE, formatter, sink);
        managerLog = new Logger("Manager", LogLevel.TRACE, formatter, sink);

        // Take the file name from the command line, or use input.txt if none is given
        String path = args.length > 0 ? args[0] : "input.txt";
        List<String> lines = CommandReader.readLines(path, parser);

        // Run the file line by line. A bad line is logged as ERROR and the program continues.
        for (int n = 0; n < lines.size(); n++) {
            try {
                parseCommand(n + 1, lines.get(n).trim()); // n + 1 = line number shown to the user
            } catch (NumberFormatException e) { // must come before IllegalArgumentException
                parser.error("Line %: expected a number (%)", n + 1, e.getMessage());
            } catch (IllegalArgumentException e) {
                parser.error("Line %: %", n + 1, e.getMessage());
            }
        }
    }

    // T1.5: the whole program. Everything is built from ONE config file:
    // the logging, the input file, the reading rhythm and the stations.
    private static void runStation(String confPath) {
        Config config = Config.load(confPath);          // bad config -> ConfigException -> main exits
        LoggerFactory loggers = new LoggerFactory(config);
        Logger log = loggers.create("Station");
        Stats stats = new Stats();

        // The input key decides the reader; the rest of the program only knows CarReader
        String input = config.getOr("input", "cars.txt");
        CarReader reader = input.endsWith(".json")
                ? new JsonCarReader(input, loggers.create("CarReader"))
                : new LinesCarReader(input, loggers.create("CarReader"));
        List<Car> cars = reader.readCars();             // broken cars were logged inside
        stats.countRejected(reader.getRejectedCount());
        stats.setTotal(cars.size() + reader.getRejectedCount());

        // The station lines of the config become real stations (broken lines are skipped)
        List<CarStation> stations = new StationFactory(loggers, stats).fromConfig(config);
        Dispatcher dispatcher = new Dispatcher(stations, log, parseServeEvery(config));

        // Every car goes to the first station that can serve it
        for (Car car : cars) {
            try {
                dispatcher.dispatch(car);
            } catch (NoStationException e) {            // this one car is lost, not the program
                log.error("%", e.getMessage());
                stats.countUnserved();
            }
        }
        dispatcher.finish();                            // serve the cars still waiting

        log.info("Final stats: %", stats.toJson());
        compareWithGenerator(stats, "stats-cars.json", log);
    }

    // serve.every: serve after every N cars. Missing -> 5, bad value -> ConfigException
    private static int parseServeEvery(Config config) {
        String text = config.getOr("serve.every", "5").trim();
        try {
            int n = Integer.parseInt(text);
            if (n <= 0) throw new NumberFormatException();
            return n;
        } catch (NumberFormatException e) {
            throw new ConfigException("serve.every: \"" + text + "\" is not a positive number");
        }
    }

    // Compares our stats with the generator's stats-cars.json (same keys, same order)
    private static void compareWithGenerator(Stats stats, String path, Logger log) {
        String json;
        try {
            json = Files.readString(Path.of(path));
        } catch (IOException e) {
            log.warn("No % to compare with, skipping the comparison", path);
            return;
        }
        // The nested blocks reuse key names, so we pick occurrences by position:
        // ELECTRIC/PEOPLE/ROBOTS appear twice - first top-level, then inside CONSUMPTION/DINING_BY
        boolean allOk = true;
        allOk &= check(json, "ELECTRIC", 0, stats.getElectric(), log);
        allOk &= check(json, "GAS", 0, stats.getGas(), log);
        allOk &= check(json, "PEOPLE", 0, stats.getPeople(), log);
        allOk &= check(json, "ROBOTS", 0, stats.getRobots(), log);
        allOk &= check(json, "DINING", 0, stats.getDining(), log);
        allOk &= check(json, "NOT_DINING", 0, stats.getNotDining(), log);
        allOk &= check(json, "PEOPLE", 1, stats.getDiningPeople(), log);
        allOk &= check(json, "ROBOTS", 1, stats.getDiningRobots(), log);
        allOk &= check(json, "ELECTRIC", 1, stats.getConsumptionElectric(), log);
        allOk &= check(json, "GAS", 1, stats.getConsumptionGas(), log);
        log.info("Comparison with %: %", path, allOk ? "ALL MATCH" : "DIFFERENCES FOUND");
    }

    // occurrence 0 = first appearance of the key, 1 = the second one (nested block)
    private static boolean check(String json, String key, int occurrence, int ours, Logger log) {
        Matcher m = Pattern.compile("\"" + key + "\":\\s*(-?\\d+)").matcher(json);
        for (int i = 0; i <= occurrence; i++)
            if (!m.find()) {
                log.warn("Key % (number %) not found in the generator stats", key, occurrence);
                return false;
            }
        int theirs = Integer.parseInt(m.group(1));
        boolean ok = ours == theirs;
        log.info("%: ours % vs generator % -> %", key, ours, theirs, ok ? "OK" : "MISMATCH");
        return ok;
    }

    // T1.4: build the stations from the config file, then use one
    private static void testStations() {
        try {
            // stations-good.conf contains both the log settings and the station lines
            Config config = Config.load("stations-good.conf");
            LoggerFactory loggers = new LoggerFactory(config);
            Stats stats = new Stats();
            List<CarStation> stations = new StationFactory(loggers, stats).fromConfig(config);

            // Two hard-coded cars: an electric dining car and a gas robot car
            Car electricCar = new Car(1, CarType.ELECTRIC, Passengers.PEOPLE, true, 24);
            Car gasCar = new Car(2, CarType.GAS, Passengers.ROBOTS, true, 39);

            // Find the first station that can serve each car (like the dispatcher later)
            for (Car car : new Car[] { electricCar, gasCar }) {
                for (CarStation station : stations)
                    if (station.canServe(car)) {
                        station.addCar(car);
                        break;
                    }
            }
            // Serve everything: dinner first, then refuel, queue empty at the end
            for (CarStation station : stations) station.serveCars();

            loggers.create("Station").info("Final stats: %", stats.toJson());
        } catch (ConfigException e) {
            System.err.println("Config error: " + e.getMessage());
            System.exit(1);
        }
    }

    // T1.3: fuel, food and the Null Object, with hard-coded cars.
    // One shared Stats object: every service counts into the same numbers.
    private static void testServices() {
        try {
            LoggerFactory factory = new LoggerFactory(Config.load("logger.conf"));
            Logger log = factory.create("Service");

            Stats stats = new Stats();
            Refuelable electric = new ElectricStation(stats, log);
            Refuelable gas = new GasStation(stats, log);
            Dineable peopleDinner = new PeopleDinner(stats, log);
            Dineable robotDinner = new RobotDinner(stats, log);
            Dineable noDining = new NoDining(); // the station with no restaurant

            // Hard-coded cars instead of a file
            Car car1 = new Car(7, CarType.ELECTRIC, Passengers.PEOPLE, true, 24);
            Car car2 = new Car(12, CarType.GAS, Passengers.ROBOTS, true, 39);
            Car car3 = new Car(13, CarType.GAS, Passengers.PEOPLE, false, 20);

            // Polymorphism: the station calls refuel/serveDinner, the object decides
            if (electric.accepts(car1.getType())) electric.refuel(car1);
            if (peopleDinner.accepts(car1.getPassengers())) peopleDinner.serveDinner(car1);
            stats.countServed(car1);

            if (gas.accepts(car2.getType())) gas.refuel(car2);
            if (robotDinner.accepts(car2.getPassengers())) robotDinner.serveDinner(car2);
            stats.countServed(car2);

            if (gas.accepts(car3.getType())) gas.refuel(car3);
            // No null check anywhere: noDining simply accepts nobody
            if (noDining.accepts(car3.getPassengers())) noDining.serveDinner(car3);
            stats.countServed(car3);

            log.info("Final stats: %", stats.toJson());
        } catch (ConfigException e) {
            System.err.println("Config error: " + e.getMessage());
            System.exit(1);
        }
    }

    // T1.2: tests the three queues with Integers and Strings.
    // If they work with numbers, they work with cars - that is the beauty of generics.
    private static void testQueues() {
        // --- CircularQueue: fixed size, wraps around, refuses when full ---
        Queue<Integer> circular = new CircularQueue<>(3);
        circular.enqueue(1);
        circular.enqueue(2);
        circular.enqueue(3);
        System.out.println("circular full after 3 enqueues? " + circular.isFull());
        try {
            circular.enqueue(4);
        } catch (QueueFullException e) { // expected: the queue is full
            System.out.println("circular refused the 4th car: " + e.getMessage());
        }
        System.out.println("circular dequeued: " + circular.dequeue()); // 1 came in first
        circular.enqueue(4); // the freed slot is index 0 again - the wrap around
        System.out.println("circular rest (FIFO): " + circular.dequeue() + " " + circular.dequeue() + " " + circular.dequeue());
        try {
            circular.dequeue();
        } catch (QueueEmptyException e) { // our choice: dequeue on empty throws
            System.out.println("circular empty dequeue threw: " + e.getMessage());
        }

        // --- LinkedQueue: no capacity, own nodes ---
        Queue<String> linked = new LinkedQueue<>();
        for (String s : new String[] { "a", "b", "c" }) linked.enqueue(s);
        System.out.println("linked (FIFO): " + linked.dequeue() + " " + linked.dequeue() + " " + linked.dequeue()
                + " (size now " + linked.size() + ")");

        // --- GrowableQueue: starts small, doubles when full, never refuses ---
        Queue<Integer> growing = new GrowableQueue<>(2); // forces several grow() steps
        for (int i = 1; i <= 5; i++) growing.enqueue(i * 10);
        System.out.println("growing (FIFO): " + growing.dequeue() + " " + growing.dequeue() + " " + growing.dequeue()
                + " " + growing.dequeue() + " " + growing.dequeue());
        System.out.println("all three queues work for Integers AND Strings");
    }

    // Reads ONE line, finds the command and runs it
    private static void parseCommand(int lineNo, String line) {
        // Ignore empty lines and comments
        if (line.isEmpty() || line.startsWith("#")) return;

        // Split the line into words: w[0] is the command, the rest are its arguments
        String[] w = line.split("\\s+");

        switch (w[0]) {
            // MANAGER <name>: create a new manager
            case "MANAGER" -> {
                expect(w, 2);
                if (findManager(w[1]) != null) parser.warn("Line %: manager % already exists", lineNo, w[1]);
                else {
                    managers.add(new DisplayManager(w[1], managerLog));
                    parser.trace("Manager % created", w[1]);
                }
            }
            // DISPLAY <model> <width> <height> <ppi>: create a new display
            case "DISPLAY" -> {
                expect(w, 5);
                if (findDisplay(w[1]) != null) {
                    parser.warn("Line %: display % already exists", lineNo, w[1]);
                    return;
                }
                // parseInt / parseFloat throw NumberFormatException if the text is not a number
                Display d = new Display(w[1], Integer.parseInt(w[2]), Integer.parseInt(w[3]), Float.parseFloat(w[4]));
                if (d.getWidth() <= 0 || d.getHeight() <= 0 || d.getPpi() <= 0)
                    throw new IllegalArgumentException("width, height and ppi must be positive");
                displays.add(d);
                parser.trace("Display % created (%\", % ppi)", d.getModel(), String.format("%.1f", d.diagonal()), d.getPpi());
            }
            // ASSIGN <model> <manager>: give an existing display to a manager
            case "ASSIGN" -> {
                expect(w, 3);
                Display d = requireDisplay(w[1]);
                DisplayManager m = requireManager(w[2]);
                if (m.getAssignedDisplays().contains(d)) parser.warn("Line %: % is already assigned to %", lineNo, w[1], w[2]);
                else m.assignDisplay(d);
            }
            // COMPARE <model1> <model2>: compare two displays
            case "COMPARE" -> {
                expect(w, 3);
                requireDisplay(w[1]).compareWithMonitor(requireDisplay(w[2]));
            }
            // ASSIST <manager>: the manager compares his displays one after another
            case "ASSIST" -> {
                expect(w, 2);
                requireManager(w[1]).assist();
            }
            // BUY <model> <manager>: remove the display from that manager's list
            case "BUY" -> {
                expect(w, 3);
                if (requireManager(w[2]).buyDisplay(requireDisplay(w[1])) == null)
                    throw new IllegalArgumentException(w[1] + " is not assigned to " + w[2]);
            }
            // Any other first word is an error (commands are case-sensitive)
            default -> throw new IllegalArgumentException("unknown command " + w[0]);
        }
    }

    // Checks that the line has the right number of words (command + arguments)
    private static void expect(String[] w, int count) {
        if (w.length != count)
            throw new IllegalArgumentException(w[0] + " expects " + (count - 1) + " argument(s) but got " + (w.length - 1));
    }

    // Find a manager by name, or throw an error if it does not exist
    private static DisplayManager requireManager(String name) {
        DisplayManager m = findManager(name);
        if (m == null) throw new IllegalArgumentException("manager " + name + " not found");
        return m;
    }

    // Find a display by model, or throw an error if it does not exist
    private static Display requireDisplay(String model) {
        Display d = findDisplay(model);
        if (d == null) throw new IllegalArgumentException("display " + model + " not found");
        return d;
    }

    // Search the managers list; returns null if not found
    private static DisplayManager findManager(String name) {
        for (DisplayManager m : managers) if (m.getName().equals(name)) return m;
        return null;
    }

    // Search the displays list; returns null if not found
    private static Display findDisplay(String model) {
        for (Display d : displays) if (d.getModel().equals(model)) return d;
        return null;
    }
}
