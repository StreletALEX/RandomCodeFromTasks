// Thrown when a line or object in the input file is not a valid car.
// It is CHECKED (extends Exception): the reader cannot ignore it silently,
// it must catch it, log the reason and skip that car.
// The message always carries the reason (and the car id when we know it),
// so the bad car can be found in the text file.
public class InvalidCarException extends Exception {
    public InvalidCarException(String message) {
        super(message);
    }
}
