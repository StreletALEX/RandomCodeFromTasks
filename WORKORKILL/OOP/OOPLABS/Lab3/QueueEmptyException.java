// Thrown by dequeue() on an empty queue.
// UNCHECKED on purpose (like Java's own NoSuchElementException): an empty
// dequeue is always a programming mistake, not something the caller should
// be forced to try/catch after every call. Throwing (not returning null)
// because a silent null would travel through the program and crash much
// later, far from the real cause.
public class QueueEmptyException extends RuntimeException {
    public QueueEmptyException(String message) {
        super(message);
    }
}
