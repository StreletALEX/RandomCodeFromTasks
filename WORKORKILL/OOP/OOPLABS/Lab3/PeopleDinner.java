// The restaurant for PEOPLE. Counts into the shared Stats.
public class PeopleDinner implements Dineable {
    private final Stats stats;
    private final Logger logger;

    public PeopleDinner(Stats stats, Logger logger) {
        this.stats = stats;
        this.logger = logger;
    }

    @Override
    public boolean accepts(Passengers passengers) {
        return passengers == Passengers.PEOPLE;
    }

    @Override
    public void serveDinner(Car car) {
        logger.info("Serving dinner to people in car %", car.getId());
        stats.countDinner(car);
    }
}
