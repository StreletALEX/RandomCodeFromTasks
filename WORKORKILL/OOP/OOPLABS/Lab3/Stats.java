// All the counting of the program in ONE object (not static fields).
// It is created once in main and passed through the constructors, so every
// station and every service counts into the same numbers: two electric
// stations must never count separately, the end result is one total.
// Each actor counts exactly what IT does:
//   fuel services -> type + consumption, dinner services -> dining,
//   the station -> passengers + served, the dispatcher -> rejected/unserved.
public class Stats {
    private int total;   // every car in the input file, valid and broken
    private int electric, gas;
    private int people, robots;
    private int dining, notDining, diningPeople, diningRobots;
    private int consumptionElectric, consumptionGas;
    private int served, rejected, unserved;

    // Called by the fuel services, once per refueled car
    public void countRefuel(Car car) {
        if (car.getType() == CarType.ELECTRIC) {
            electric++;
            consumptionElectric += car.getConsumption();
        } else {
            gas++;
            consumptionGas += car.getConsumption();
        }
    }

    // Called by the dinner services, once per car that had dinner
    public void countDinner(Car car) {
        dining++;
        if (car.getPassengers() == Passengers.PEOPLE) diningPeople++;
        else diningRobots++;
    }

    // Called by the station, once per served car
    public void countServed(Car car) {
        served++;
        if (car.getPassengers() == Passengers.PEOPLE) people++;
        else robots++;
        if (!car.isDining()) notDining++; // dining was already counted by the dinner service
    }

    public void countRejected() { rejected++; }   // bad car, never entered a station
    public void countRejected(int howMany) { rejected += howMany; } // taken from a CarReader
    public void countUnserved() { unserved++; }   // no station could take the car
    public void setTotal(int total) { this.total = total; } // known after reading

    // The final statistics, in the same shape as the generator's stats.json
    public String toJson() {
        return "{\"TOTAL\": " + total + ", \"REJECTED\": " + rejected
                + ", \"ELECTRIC\": " + electric + ", \"GAS\": " + gas
                + ", \"PEOPLE\": " + people + ", \"ROBOTS\": " + robots
                + ", \"DINING\": " + dining + ", \"NOT_DINING\": " + notDining
                + ", \"DINING_BY\": {\"PEOPLE\": " + diningPeople + ", \"ROBOTS\": " + diningRobots + "}"
                + ", \"CONSUMPTION\": {\"ELECTRIC\": " + consumptionElectric + ", \"GAS\": " + consumptionGas + "}"
                + ", \"SERVED\": " + served + ", \"REJECTED\": " + rejected + ", \"UNSERVED\": " + unserved + "}";
    }

    // Getters, used to compare with the generator's stats.json
    public int getTotal() { return total; }
    public int getElectric() { return electric; }
    public int getGas() { return gas; }
    public int getPeople() { return people; }
    public int getRobots() { return robots; }
    public int getDining() { return dining; }
    public int getNotDining() { return notDining; }
    public int getDiningPeople() { return diningPeople; }
    public int getDiningRobots() { return diningRobots; }
    public int getConsumptionElectric() { return consumptionElectric; }
    public int getConsumptionGas() { return consumptionGas; }
    public int getServed() { return served; }
    public int getRejected() { return rejected; }
    public int getUnserved() { return unserved; }
}
