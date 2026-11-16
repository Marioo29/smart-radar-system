import esiot.serial.SerialCommChannel;
import jssc.SerialPortList;
import java.util.Scanner;
import java.util.Locale;

public class Main {

    private static final int BAUD_RATE = 115200;

    public static void main(String[] args) {
        System.out.println("=== SMART RADAR CONSOLE ===");

        if (args.length == 0) {
            System.out.println("Available serial ports:");

            String[] ports = SerialPortList.getPortNames();

            if (ports.length == 0) {
                System.out.println("No serial ports found.");
            }

            for (String port : ports) {
                System.out.println(" - " + port);
            }

            System.out.println("\nUsage:");
            System.out.println("  java Main COM3");
            System.out.println("  java Main --manual");
            return;
        }

        if (args[0].equalsIgnoreCase("--manual")) {
            runManualMode();
        } else {
            runSerialMode(args[0]);
        }
    }

    private static void runSerialMode(String portName) {
        SerialCommChannel channel = null;
        SerialMessageParser parser = new SerialMessageParser();
        RadarConsoleModel model = new RadarConsoleModel();

        try {
            channel = new SerialCommChannel(portName, BAUD_RATE);

            final SerialCommChannel connection = channel;
            Runtime.getRuntime().addShutdownHook(
                new Thread(connection::close)
            );

            System.out.println("Connected to " + portName);
            System.out.println("Waiting for Arduino messages...");
            System.out.println("Press Ctrl+C to exit.");

            while (true) {
                String line = channel.receiveMsg();

                try {
                    RadarMessage message = parser.parse(line);

                    model.update(message);
                    displayRadar(model);

                } catch (IllegalArgumentException e) {
                    System.out.println(
                        "Invalid message: " + line
                    );
                }
            }

        } catch (InterruptedException e) {
            Thread.currentThread().interrupt();

        } catch (Exception e) {
            System.err.println(
                "Serial connection error: " + e.getMessage()
            );

        } finally {
            if (channel != null) {
                channel.close();
            }
        }
    }

    private static void runManualMode() {
        SerialMessageParser parser = new SerialMessageParser();
        RadarConsoleModel model = new RadarConsoleModel();

        Scanner scanner = new Scanner(System.in);

        System.out.println("Manual mode");
        System.out.println("Enter a message or 'exit'.");

        while (scanner.hasNextLine()) {
            String line = scanner.nextLine();

            if (line.equalsIgnoreCase("exit")) {
                break;
            }

            try {
                RadarMessage message = parser.parse(line);

                model.update(message);
                displayRadar(model);

            } catch (IllegalArgumentException e) {
                System.out.println(
                    "Invalid message: " + e.getMessage()
                );
            }
        }

        scanner.close();
    }

    private static void displayRadar(RadarConsoleModel model) {
        System.out.println();
        System.out.println("=== RADAR STATUS ===");
        System.out.println("State: " + model.getState());
        System.out.println("--------------------");

        for (int sector = 1;
             sector <= RadarConsoleModel.N_SECTORS;
             sector++) {

            System.out.print("Sector " + sector + ": ");

            if (!model.hasMeasurement(sector)) {
                System.out.println("Waiting...");
                continue;
            }

            float distance = model.getDistance(sector);

            if (distance < 0) {
                System.out.println("No object");
            } else {
                System.out.printf(
                    Locale.US,
                    "%.1f cm%n",
                    distance * 100.0f
                );
            }
        }

        System.out.println("====================");
    }
}
