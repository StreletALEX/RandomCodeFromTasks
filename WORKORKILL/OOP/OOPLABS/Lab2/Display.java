public class Display {
    private final String model;
    private final int width;
    private final int height;
    private final float ppi;

    public Display(String model, int width, int height, float ppi) {
        //todo: add validation for positive width, height, and ppi
        this.model = model;
        this.width = width;
        this.height = height;
        this.ppi = ppi;
    }

    public String getModel() { return model; }
    public int getWidth() { return width; }
    public int getHeight() { return height; }
    public float getPpi() { return ppi; }

    public double diagonal() {
        return Math.sqrt((double) width * width + (double) height * height) / ppi;
    }

    // Compares the physical size of the two screens
    public void compareSize(Display other) {
        double a = diagonal();
        double b = other.diagonal();
        String sa = String.format("%.1f", a);
        String sb = String.format("%.1f", b);
        if (a > b) System.out.println(model + " (" + sa + "\") is bigger than " + other.model + " (" + sb + "\").");
        else if (a < b) System.out.println(model + " (" + sa + "\") is smaller than " + other.model + " (" + sb + "\").");
        else System.out.println(model + " and " + other.model + " have the same size.");
    }

    // Compares the sharpness (ppi) of the two screens
    public void compareSharpness(Display other) {
        if (ppi > other.ppi) System.out.println(model + " (" + ppi + " ppi) is sharper than " + other.model + " (" + other.ppi + " ppi).");
        else if (ppi < other.ppi) System.out.println(model + " (" + ppi + " ppi) is less sharp than " + other.model + " (" + other.ppi + " ppi).");
        else System.out.println(model + " and " + other.model + " have the same sharpness.");
    }

    // a display is "better" only if it is both bigger and sharper
    public void compareWithMonitor(Display other) {
        compareSize(other);
        compareSharpness(other);
        double a = diagonal();
        double b = other.diagonal();
        if (a > b && ppi > other.ppi) System.out.println(model + " is better than " + other.model + ".");
        else if (a < b && ppi < other.ppi) System.out.println(other.model + " is better than " + model + ".");
        else System.out.println("Neither is clearly better.");
    }
}
