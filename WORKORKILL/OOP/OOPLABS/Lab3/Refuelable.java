// The fuel service of a station: what it accepts, and how it refuels.
// Implemented by ElectricStation and GasStation.
public interface Refuelable {
    boolean accepts(CarType type);
    void refuel(Car car);
}
