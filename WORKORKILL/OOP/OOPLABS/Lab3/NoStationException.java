// Thrown by the Dispatcher when no station can take a car (wrong fuel,
// restaurant does not accept the passengers - or every fitting queue was full).
// UNCHECKED: the caller (the main loop) catches it, logs an ERROR and counts
// the car as unserved. One car without a station must never stop the program.
public class NoStationException extends RuntimeException {
    public NoStationException(String message) {
        super(message);
    }
}
