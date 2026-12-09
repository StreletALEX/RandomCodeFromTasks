// A generic First-In-First-Out queue. The element type T is decided when
// the queue is created (like ArrayList<String>) - a queue that works with
// Integers works with Cars too. That is the beauty of generics.
public interface Queue<T> {
    void enqueue(T item);   // add at the back
    T dequeue();            // take from the front

    int size();
    boolean isEmpty();

    // Most queues never fill up; CircularQueue overrides this
    default boolean isFull() { return false; }
}
