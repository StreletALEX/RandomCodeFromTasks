// The electric fuel service. Counts into the shared Stats.
public class ElectricStation implements Refuelable {
    private final Stats stats;
    private final Logger logger;

    public ElectricStation(Stats stats, Logger logger) {
        this.stats = stats;
        this.logger = logger;
    }

    @Override
    public boolean accepts(CarType type) {
        return type == CarType.ELECTRIC;
    }

    @Override
    public void refuel(Car car) {
        logger.info("Refueling electric car %", car.getId());
        stats.countRefuel(car);
    }
}
