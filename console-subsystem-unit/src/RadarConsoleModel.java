import java.util.Arrays;

public class RadarConsoleModel {

    public static final int N_SECTORS = 9;

    private String state;
    private final float[] distances;
    private final boolean[] measured;

    public RadarConsoleModel() {
        state = "UNKNOWN";

        distances = new float[N_SECTORS];
        measured = new boolean[N_SECTORS];

        Arrays.fill(distances, -1.0f);
    }

    public void update(RadarMessage message) {
        if (message.getType() == RadarMessage.Type.STATE) {
            state = message.getState();
        } else {
            int index = message.getSector() - 1;

            if (index < 0 || index >= N_SECTORS) {
                throw new IllegalArgumentException(
                    "Invalid sector: " + message.getSector()
                );
            }

            distances[index] = message.getDistance();
            measured[index] = true;
        }
    }

    public String getState() {
        return state;
    }

    public float getDistance(int sector) {
        checkSector(sector);
        return distances[sector - 1];
    }

    public boolean hasMeasurement(int sector) {
        checkSector(sector);
        return measured[sector - 1];
    }

    private void checkSector(int sector) {
        if (sector < 1 || sector > N_SECTORS) {
            throw new IllegalArgumentException(
                "Invalid sector: " + sector
            );
        }
    }
}
