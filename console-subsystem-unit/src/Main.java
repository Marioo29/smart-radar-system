import esiot.serial.SerialCommChannel;
import jssc.SerialPortList;
import java.util.Scanner;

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

            System.out.println();
            System.out.println("Usage:");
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

        try {
            channel = new SerialCommChannel(portName, BAUD_RATE);

            // Close the serial port when the application exits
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
                    displayMessage(message);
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
                displayMessage(message);
            } catch (IllegalArgumentException e) {
                System.out.println(
                    "Invalid message: " + e.getMessage()
                );
            }
        }

        scanner.close();
    }

    private static void displayMessage(RadarMessage message) {
        if (message.getType() == RadarMessage.Type.STATE) {
            System.out.println(
                "[STATE] " + message.getState()
            );
        } else {
            System.out.println(
                "[SECTOR " + message.getSector() + "] "
                + (message.getDistance() < 0
                    ? "No object"
                    : message.getDistance() + " m")
            );
        }
    }
}
