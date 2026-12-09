import java.util.ArrayList;
import java.util.List;

public class Main {
    // All managers and displays created from the file are stored in these two lists
    private static final List<DisplayManager> managers = new ArrayList<>();
    private static final List<Display> displays = new ArrayList<>();

    // Two loggers, created in main() and used in the rest of the class
    private static Logger parser;      // logs what the parser does (create, warnings, errors)
    private static Logger managerLog;  // given to every DisplayManager

    public static void main(String[] args) {
       
        // TRACE = show everything, INFO = hide TRACE, WARN = only WARN + ERROR, ERROR = only ERROR
        Logger.setLevel(LogLevel.TRACE);

        //java Main --validate                                   test parentheses validator
        if (args.length > 0 && args[0].equals("--validate")) {
            for (String s : new String[] { "()", ")((()))", "(", "(())((()())())" })
                ParenthesesValidator.isValid(s);
            return; // stop here, do not run the shop
        }

        // %t = time, %l = level, %n = logger name, %m = message, %r = random text for the level
        Formatter formatter = new Formatter("[%l] %n: %m");
        ConsoleSink sink = new ConsoleSink();

        // One formatter and one sink shared by both loggers (aggregation)
        parser = new Logger("Parser", formatter, sink);
        managerLog = new Logger("Manager", formatter, sink);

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
