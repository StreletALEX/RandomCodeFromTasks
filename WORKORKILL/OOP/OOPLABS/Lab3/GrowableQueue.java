// Our third queue (our choice): like CircularQueue it is backed by one array,
// but when the array is full it is replaced by a TWICE as big one and the
// elements are copied over in order. So it never refuses a car, and it never
// moves elements one by one - each element is copied at most O(log n) times.
// It is not a wrapper around a standard library queue: the array and the
// copying are ours.
public class GrowableQueue<T> implements Queue<T> {
    private Object[] items;
    private int head = 0;   // index of the front element
    private int size = 0;

    public GrowableQueue(int initialCapacity) {
        if (initialCapacity <= 0) throw new IllegalArgumentException("capacity must be positive, got " + initialCapacity);
        items = new Object[initialCapacity];
    }

    public GrowableQueue() {
        this(8);
    }

    @Override
    public void enqueue(T item) {
        if (size == items.length) grow(); // full: make room first
        items[(head + size) % items.length] = item;
        size++;
    }

    // Double the capacity and copy the elements in queue order (front first).
    // The head index resets to 0, which also untwists the circle.
    private void grow() {
        Object[] bigger = new Object[items.length * 2];
        for (int i = 0; i < size; i++)
            bigger[i] = items[(head + i) % items.length];
        items = bigger;
        head = 0;
    }

    @Override
    @SuppressWarnings("unchecked")
    public T dequeue() {
        if (isEmpty()) throw new QueueEmptyException("cannot dequeue from an empty queue");
        T item = (T) items[head];
        items[head] = null;
        head = (head + 1) % items.length;
        size--;
        return item;
    }

    @Override
    public int size() { return size; }

    @Override
    public boolean isEmpty() { return size == 0; }

    // isFull() stays the default: a growing queue never fills up
}
