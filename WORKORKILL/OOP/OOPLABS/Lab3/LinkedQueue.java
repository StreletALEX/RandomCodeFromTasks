// A queue built from our own linked nodes, with no capacity limit.
// enqueue attaches a node at the tail, dequeue removes the node at the head,
// so both operations are O(1).
public class LinkedQueue<T> implements Queue<T> {
    // One link of the chain. Static: a node does not need to know its queue.
    private static class Node<T> {
        final T value;
        Node<T> next; // the node behind this one, null at the tail

        Node(T value) { this.value = value; }
    }

    private Node<T> head; // the front, null when empty
    private Node<T> tail; // the back, null when empty
    private int size;

    @Override
    public void enqueue(T item) {
        Node<T> node = new Node<>(item);
        if (isEmpty()) head = node;     // first element is both head and tail
        else tail.next = node;          // hang it behind the current tail
        tail = node;
        size++;
    }

    @Override
    public T dequeue() {
        if (isEmpty()) throw new QueueEmptyException("cannot dequeue from an empty queue");
        T item = head.value;
        head = head.next;               // the next node becomes the front
        if (head == null) tail = null;  // the queue became empty, forget the tail
        size--;
        return item;
    }

    @Override
    public int size() { return size; }

    @Override
    public boolean isEmpty() { return size == 0; }

    // isFull() stays the default: a linked queue never fills up
}
