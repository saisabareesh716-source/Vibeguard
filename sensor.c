#include "vibeguard.h"

float computeManhattanDelta(float ax, float ay, float az, const SystemState *state) {
    return fabsf(ax - state->baseX)
         + fabsf(ay - state->baseY)
         + fabsf(az - state->baseZ);
}

void logSensorReading(float ax, float ay, float az, float delta) {
    FILE *fp = fopen(LOG_FILE, "a");
    if (!fp) return;
    char ts[32];
    getTimestamp(ts, sizeof(ts));
    fprintf(fp, "%s | Ax=%.2f Ay=%.2f Az=%.2f | Delta=%.2f g\n", ts, ax, ay, az, delta);
    fclose(fp);
}

void calibrateBaseline(SystemState *state) {
    printf("Enter stationary baseline Ax Ay Az (e.g., 0.00 0.00 1.00): ");
    if (scanf("%f %f %f", &state->baseX, &state->baseY, &state->baseZ) == 3) {
        saveConfig(state);
        printf("Baseline calibrated & saved: (%.2f, %.2f, %.2f)\n",
               state->baseX, state->baseY, state->baseZ);
    } else {
        printf("Invalid input. Baseline unchanged.\n");
        clearInputBuffer();
    }
}
