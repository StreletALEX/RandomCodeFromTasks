import java.io.IOException;
import java.nio.file.Files;
import java.nio.file.Path;
import java.util.LinkedHashMap;
import java.util.Map;
import java.util.Set;

// Holds the settings read from a config file of "key = value" lines.
// Lines starting with # are comments, empty lines are ignored,
// spaces around keys and values are removed.
public class Config {
    // LinkedHashMap, not HashMap: keys() must return the keys in the order
    // they appear in the file (the dispatcher goes through the stations in
    // the order of the config file)
    private final Map<String, String> values = new LinkedHashMap<>();

    private Config() { } // created only through load(...)

    public static Config load(String path) {
        Config config = new Config();
        try {
            int lineNo = 0;
            for (String raw : Files.readAllLines(Path.of(path))) {
                lineNo++;
                String line = raw.trim();
                if (line.isEmpty() || line.startsWith("#")) continue; // comment or empty line
                int eq = line.indexOf('=');
                if (eq < 0) // a line without '=' cannot be a setting, the config is broken
                    throw new ConfigException(path + ", line " + lineNo + ": expected \"key = value\", got \"" + line + "\"");
                config.values.put(line.substring(0, eq).trim(), line.substring(eq + 1).trim());
            }
        } catch (IOException e) {
            // Missing or unreadable file: the app config is invalid, let it crash loudly
            throw new ConfigException("cannot read config file \"" + path + "\": " + e.getMessage());
        }
        return config;
    }

    // The value for a key, or null if the key is missing
    public String get(String key) {
        return values.get(key);
    }

    // The value for a key, or the given default if the key is missing
    public String getOr(String key, String defaultValue) {
        return values.getOrDefault(key, defaultValue);
    }

    // All keys (used later to find the station.* lines)
    public Set<String> keys() {
        return values.keySet();
    }
}
