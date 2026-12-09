// One station of the service area: a queue of waiting cars, exactly one
// fueling service (electric or gas, never both) and at most one restaurant
// (or NoDining - the Null Object - when it has none).
// It knows ONLY the interfaces: Queue, Refuelable, Dineable.
// Which concrete queue, fuel and restaurant it got is decided by the
// StationFactory and the config file, not here.
public class CarStation {
    private final String name;
    private final Queue<Car> queue;
    private final Refuelable fuel;
    private final Dineable dining;
    private final Stats stats;
    private final Logger logger;

    // Dependency injection: everything comes through the constructor
    public CarStation(String name, Queue<Car> queue, Refuelable fuel, Dineable dining, Stats stats, Logger logger) {
        this.name = name;
        this.queue = queue;
        this.fuel = fuel;
        this.dining = dining;
        this.stats = stats;
        this.logger = logger;
    }

    public String getName() { return name; }

    // The fuel service must accept the car's type and, if the car dines,
    // the restaurant must accept its passengers. A car that does not dine
    // can go to any station with the right fuel.
    public boolean canServe(Car car) {
        return fuel.accepts(car.getType())
                && (!car.isDining() || dining.accepts(car.getPassengers()));
    }

    // The dispatcher checks this before adding a car
    public boolean isQueueFull() { return queue.isFull(); }

    // Puts the car in the queue. QueueFullException is NOT caught here:
    // it travels to the dispatcher, which logs a WARN and tries the next station.
    public void addCar(Car car) {
        queue.enqueue(car);
        logger.trace("Car % waits at station %", car.getId(), name);
    }

    // Takes the cars out one by one: dinner first (if the car wants it and
    // the restaurant accepts it), then refuel. At the end the queue is empty.
    public void serveCars() {
        int served = 0;
        while (!queue.isEmpty()) {
            Car car = queue.dequeue();
            if (car.isDining() && dining.accepts(car.getPassengers())) dining.serveDinner(car);
            fuel.refuel(car);
            stats.countServed(car);
            served++;
        }
        logger.info("Station % served % cars", name, served);
    }
}
