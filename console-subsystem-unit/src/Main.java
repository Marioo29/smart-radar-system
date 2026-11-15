package src;
import java.util.Scanner;

public class Main {

    public static void main(String[] args) {
        SerialMessageParser parser = new SerialMessageParser();
        Scanner scanner = new Scanner(System.in);

        System.out.println("Smart Radar Console");
        System.out.println("Enter a serial message or 'exit'.");

        while (scanner.hasNextLine()) {
            String line = scanner.nextLine();

            if (line.equalsIgnoreCase("exit")) {
                break;
            }

            try {
                RadarMessage message = parser.parse(line);

                if (message.getType() == RadarMessage.Type.STATE) {
                    System.out.println(
                        "Radar state: " + message.getState()
                    );
                } else {
                    System.out.println(
                        "Sector " + message.getSector()
                        + " - Distance: "
                        + message.getDistance() + " m"
                    );
                }

            } catch (IllegalArgumentException e) {
                System.out.println("Error: " + e.getMessage());
            }
        }

        scanner.close();
    }
}
