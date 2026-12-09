// The NULL OBJECT: the restaurant of a station that has none.
// Without it, every station would need checks like
//     if (dining != null && dining.accepts(car.getPassengers())) ...
// With it, a station ALWAYS has a Dineable and never checks for null:
//     if (dining.accepts(...)) ...
// accepts() is always false, so serveDinner is never called -
// and if it ever were, it deliberately does nothing.
public class NoDining implements Dineable {
    @Override
    public boolean accepts(Passengers passengers) {
        return false; // no restaurant accepts nobody
    }

    @Override
    public void serveDinner(Car car) {
        // intentionally empty: there is no restaurant, nothing to serve
    }
}
