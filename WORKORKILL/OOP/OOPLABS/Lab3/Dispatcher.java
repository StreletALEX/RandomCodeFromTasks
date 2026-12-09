import java.util.List;

// Holds the stations and sends every car to the first one that can serve it:
// 1. go through the stations in the order of the config file;
// 2. a station that can serve the car but is FULL gets a WARN and is skipped;
// 3. if no station can take the car, throw NoStationException - the caller
//    logs an ERROR and counts the car as unserved.
// After every "serve.every" dispatched cars it calls serveCars() on every
// station, so the cars do not wait forever.
public class Dispatcher {
    private final List<CarStation> stations;
    private final Logger logger;
    private final int serveEvery;     // serve after every N dispatched cars
    private int sinceLastServe = 0;   // cars dispatched since the last serving round

    public Dispatcher(List<CarStation> stations, Logger logger, int serveEvery) {
        this.stations = stations;
        this.logger = logger;
        this.serveEvery = serveEvery;
    }

    // Sends ONE car to a station, or throws NoStationException
    public void dispatch(Car car) {
        for (CarStation station : stations) {
            if (!station.canServe(car)) continue;         // wrong fuel or restaurant
            if (station.isQueueFull()) {                  // fits, but the queue is full
                logger.warn("Station % is full, trying the next one for car %",
                        station.getName(), car.getId());
                continue;
            }
            station.addCar(car);                          // logs the TRACE line itself
            if (++sinceLastServe >= serveEvery) {         // the cars do not wait forever
                sinceLastServe = 0;
                for (CarStation s : stations) s.serveCars();
            }
            return; // the car found its station
        }
        throw new NoStationException("No station for " + car);
    }

    // No more cars: serve the ones still waiting in the queues
    public void finish() {
        for (CarStation station : stations) station.serveCars();
    }
}
