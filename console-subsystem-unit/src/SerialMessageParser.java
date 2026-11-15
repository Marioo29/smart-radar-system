package src;
public class SerialMessageParser {

    public RadarMessage parse(String line) {
        String[] parts = line.trim().split(",", -1);

        if (parts.length == 2 && parts[0].equals("STATE")) {
            String state = parts[1];

            switch (state) {
                case "IDLE":
                case "WORKING":
                case "PRE_ALARM":
                case "ALARM":
                    return RadarMessage.forState(state);
                default:
                    throw new IllegalArgumentException(
                        "Unknown radar state: " + state
                    );
            }
        }

        if (parts.length == 3 && parts[0].equals("SECTOR")) {
            int sector = Integer.parseInt(parts[1]);
            float distance = Float.parseFloat(parts[2]);

            if (sector < 1 || sector > 9) {
                throw new IllegalArgumentException(
                    "Invalid sector: " + sector
                );
            }

            if (!Float.isFinite(distance) ||
                (distance < 0 && distance != -1.0f)) {
                throw new IllegalArgumentException(
                    "Invalid distance: " + distance
                );
            }

            return RadarMessage.forSector(sector, distance);
        }

        throw new IllegalArgumentException(
            "Invalid serial message: " + line
        );
    }
}
