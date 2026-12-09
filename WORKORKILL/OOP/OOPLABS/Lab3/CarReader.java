import java.util.List;

// Reads all the cars from a file. Which file format is used (txt or json)
// is decided by whoever creates the reader - the rest of the program
// only knows this interface.
public interface CarReader {
    // All the VALID cars. A broken car never stops the reading:
    // it is logged as ERROR, counted as rejected and skipped.
    List<Car> readCars();

    // How many cars were rejected while reading
    int getRejectedCount();
}
