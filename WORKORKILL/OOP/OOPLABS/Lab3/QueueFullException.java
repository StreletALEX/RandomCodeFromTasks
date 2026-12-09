// Thrown by enqueue() when a fixed-size queue (CircularQueue) is full.
// UNCHECKED on purpose: the dispatcher catches it and simply tries the
// next station - being full is an expected situation, not an error,
// so forcing "throws" on every enqueue would only add noise.
public class QueueFullException extends RuntimeException {
    public QueueFullException(String message) {
        super(message);
    }
}
