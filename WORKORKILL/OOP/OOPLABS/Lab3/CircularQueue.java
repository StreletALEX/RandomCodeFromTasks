// A fixed-size queue backed by one array used IN A CIRCLE:
// when the end of the array is reached, enqueue continues from index 0,
// so no element is ever moved and no space is wasted.
// enqueue throws QueueFullException when the capacity is reached.
public class CircularQueue<T> implements Queue<T> {
    private final Object[] items;
    private int head = 0;   // index of the front element
    private int size = 0;

    public CircularQueue(int capacity) {
        if (capacity <= 0) throw new IllegalArgumentException("capacity must be positive, got " + capacity);
        items = new Object[capacity];
    }

    @Override
    public void enqueue(T item) {
        if (isFull()) throw new QueueFullException("queue is full (" + size + " of " + items.length + ")");
        items[(head + size) % items.length] = item; // the free spot after the last element
        size++;
    }

    @Override
    @SuppressWarnings("unchecked")
    public T dequeue() {
        if (isEmpty()) throw new QueueEmptyException("cannot dequeue from an empty queue");
        T item = (T) items[head];
        items[head] = null; // let the garbage collector free the old element
        head = (head + 1) % items.length; // the circle: after the last index comes 0 again
        size--;
        return item;
    }

    @Override
    public int size() { return size; }

    @Override
    public boolean isEmpty() { return size == 0; }

    @Override
    public boolean isFull() { return size == items.length; } // the only queue that can be full
}
