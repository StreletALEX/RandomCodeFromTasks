import java.time.LocalTime;
import java.time.format.DateTimeFormatter;

public class Logger {

    // nivelul minim de log
    private static LogLevel level = LogLevel.INFO;
    // formatul mesajelor
    private static String format = "[%t] [%l] %n: %m";

    // tipuri de msg
    private static String[] traceTexts = { "Stepping through the details", "Still following the program flow", "Checking the next step" };
    private static String[] infoTexts = { "Operation completed", "Everything looks good", "Here is your result" };
    private static String[] warnTexts = { "Something looks odd, but we can continue", "Unexpected situation detected", "Proceeding with caution" };
    private static String[] errorTexts = { "Operation failed", "Something went wrong", "Invalid input detected" };

    
    private final String name;
    // constructor
    public Logger(String name) {
        this.name = name;
    }

    // nivelul minim de log din enum
    public static void setLevel(LogLevel newLevel) {
        level = newLevel;
    }

    // schimba formatul mesajelor pentru toate loggerele
    public static void setFormat(String newFormat) {
        format = newFormat;
    }

    // metode rapide: trimit mesajul la nivelul corespunzator
    public void trace(String message) { log(LogLevel.TRACE, message); }
    public void info(String message)  { log(LogLevel.INFO, message); }
    public void warn(String message)  { log(LogLevel.WARN, message); }
    public void error(String message) { log(LogLevel.ERROR, message); }

    // afiseaza mesajul doar daca nivelul lui este cel putin nivelul configurat
    public void log(LogLevel msgLevel, String message) {
        // TRACE = 0, INFO = 1, WARN = 2, ERROR = 3:
        if (msgLevel.ordinal() < level.ordinal()) {
            return;
        }
        System.out.println(formatMessage(msgLevel, message));
    }

    //mesage random din lista
    private String randomMessage(LogLevel msgLevel) {
        String[] texts;

        if (msgLevel == LogLevel.TRACE) {
            texts = traceTexts;
        } else if (msgLevel == LogLevel.INFO) {
            texts = infoTexts;
        } else if (msgLevel == LogLevel.WARN) {
            texts = warnTexts;
        } else {
            texts = errorTexts;
        }
        int index = (int) (Math.random() * texts.length);
        return texts[index];
    }

    //inlocuiesete formatul (output)
    private String formatMessage(LogLevel msgLevel, String message) {
        String output = format;
        output = output.replace("%t", LocalTime.now().format(DateTimeFormatter.ofPattern("HH:mm:ss")));
        output = output.replace("%l", msgLevel.toString());
        output = output.replace("%n", name);
        output = output.replace("%r", randomMessage(msgLevel));
        output = output.replace("%m", message);
        return output;
    }
}
