import java.util.ArrayList;
import java.util.List;

// A shop assistant who has a list of assigned displays
public class DisplayManager {
    private final String name;
    private final List<Display> assignedDisplays = new ArrayList<>(); // references only, the displays live in Main
    private final Logger logger; // aggregation: received from outside, shared with other objects

    public DisplayManager(String name, Logger logger) {
        this.name = name;
        this.logger = logger;
    }

    public String getName() { return name; }
    public List<Display> getAssignedDisplays() { return assignedDisplays; }

    // Add a display to this manager's list
    public void assignDisplay(Display d) {
        assignedDisplays.add(d);
        logger.trace("% assigned to %", d.getModel(), name);
    }

    public List<Display> tallerThan(int h) {
        List<Display> taller = new ArrayList<>();
        for (Display display : assignedDisplays) {
        if(display.getHeight() > h)
        {
            taller.add(display);
        }
         
        }
        // create a list, that holds tallerThan
        // loop through assignedDisplay, if the current display is taller than h, then add it to the list
        // // return list
       return taller;
    }

    // Compare each display with the next one
    public void assist() {
        if (assignedDisplays.size() < 2) {
            logger.warn("% has fewer than 2 displays to compare", name); // nothing to compare, not an error
            return;
        }
        for (int i = 0; i < assignedDisplays.size() - 1; i++) {
            assignedDisplays.get(i).compareWithMonitor(assignedDisplays.get(i + 1));
        }
    }

    public Display buyDisplay(Display d) {
        if (!assignedDisplays.remove(d)) return null;
        logger.info("% sold %", name, d.getModel());
        if (assignedDisplays.isEmpty()) logger.warn("% has no displays left", name);
        return d;
    }
}
