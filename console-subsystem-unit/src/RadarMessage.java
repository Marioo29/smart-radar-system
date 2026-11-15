package src;
public class RadarMessage {

    public enum Type {
        STATE,
        SECTOR
    }

    private final Type type;
    private final String state;
    private final int sector;
    private final float distance;

    private RadarMessage(Type type, String state,
                         int sector, float distance) {
        this.type = type;
        this.state = state;
        this.sector = sector;
        this.distance = distance;
    }

    public static RadarMessage forState(String state) {
        return new RadarMessage(Type.STATE, state, -1, -1);
    }

    public static RadarMessage forSector(int sector, float distance) {
        return new RadarMessage(Type.SECTOR, null, sector, distance);
    }

    public Type getType() {
        return type;
    }

    public String getState() {
        return state;
    }

    public int getSector() {
        return sector;
    }

    public float getDistance() {
        return distance;
    }
}
