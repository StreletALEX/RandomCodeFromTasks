// The restaurant of a station: whom it serves, and how dinner is served.
// Implemented by PeopleDinner, RobotDinner - and by NoDining,
// the station with NO restaurant (the Null Object).
public interface Dineable {
    boolean accepts(Passengers passengers);
    void serveDinner(Car car);
}
