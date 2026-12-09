// One car read from the input file: its id, fuel type, passengers,
// whether the passengers want dinner, and how much it consumes.
public class Car {
    private final int id;
    private final CarType type;
    private final Passengers passengers;
    private final boolean isDining;
    private final int consumption;

    public Car(int id, CarType type, Passengers passengers, boolean isDining, int consumption) {
        this.id = id;
        this.type = type;
        this.passengers = passengers;
        this.isDining = isDining;
        this.consumption = consumption;
    }

    public int getId() { return id; }
    public CarType getType() { return type; }
    public Passengers getPassengers() { return passengers; }
    public boolean isDining() { return isDining; }
    public int getConsumption() { return consumption; }

    @Override
    public String toString() {
        return "car " + id + " " + type + " " + passengers + " dining=" + isDining + " consumption=" + consumption;
    }

    // Builds a car from raw text values (one reader works with words, the other
    // with JSON fields, but the validation must be the same for both).
    // Throws InvalidCarException with a clear reason for every kind of bad value.
    public static Car of(int id, String type, String passengers, String isDining, String consumption)
            throws InvalidCarException {
        CarType carType;
        try {
            carType = CarType.valueOf(type);
        } catch (IllegalArgumentException e) {
            throw new InvalidCarException("car " + id + ": unknown type " + type);
        }

        Passengers carPassengers;
        if (passengers == null)
            throw new InvalidCarException("car " + id + ": no passengers (null)");
        try {
            carPassengers = Passengers.valueOf(passengers);
        } catch (IllegalArgumentException e) {
            throw new InvalidCarException("car " + id + ": unknown passengers " + passengers);
        }

        boolean carIsDining;
        if (isDining == null)
            throw new InvalidCarException("car " + id + ": missing isDining");
        if (!isDining.equals("true") && !isDining.equals("false"))
            throw new InvalidCarException("car " + id + ": isDining \"" + isDining + "\" is not true/false");
        carIsDining = isDining.equals("true");

        int carConsumption;
        if (consumption == null)
            throw new InvalidCarException("car " + id + ": missing consumption");
        try {
            carConsumption = Integer.parseInt(consumption);
        } catch (NumberFormatException e) {
            throw new InvalidCarException("car " + id + ": consumption \"" + consumption + "\" is not a number");
        }
        if (carConsumption < 0)
            throw new InvalidCarException("car " + id + ": negative consumption " + carConsumption);

        return new Car(id, carType, carPassengers, carIsDining, carConsumption);
    }
}
