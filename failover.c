#include "vibeguard.h"

void triggerFailover(SystemState *state, float delta) {
    state->faultLatched = 1;
    updateRelays(state, 0, 1); /* Motor 1 OFF, Backup Motor 2 ON */
    state->buzzerActive = 1;

    FILE *fp = fopen(EVENT_FILE, "a");
    if (fp) {
        char ts[32];
        getTimestamp(ts, sizeof(ts));
        fprintf(fp, "%s | FAILOVER | Delta=%.2f g | M1=OFF M2=ON\n", ts, delta);
        fclose(fp);
    }
    printf("\n>>> FAILOVER TRIGGERED! Delta=%.2f g >= %.2f g <<<\n", delta, state->threshold);
    displayRelayStatus(state);
}

void evaluateVibration(SystemState *state, float ax, float ay, float az) {
    float delta = computeManhattanDelta(ax, ay, az, state);
    logSensorReading(ax, ay, az, delta);

    printf("Reading: (%.2f, %.2f, %.2f) -> Delta = %.2f g\n", ax, ay, az, delta);

    if (state->faultLatched) {
        printf("System is already in FAILOVER (latched). Reset to restore Motor 1.\n");
        return;
    }

    if (delta >= state->threshold) {
        state->hitCount++;
        printf("High vibration hit %d / %d\n", state->hitCount, state->requiredHits);
        if (state->hitCount >= state->requiredHits) {
            triggerFailover(state, delta);
        }
    } else {
        if (state->hitCount > 0) {
            printf("Calm reading detected. Hit counter reset to 0.\n");
        }
        state->hitCount = 0;
    }
}

void resetSystem(SystemState *state) {
    state->hitCount = 0;
    state->faultLatched = 0;
    state->buzzerActive = 0;
    updateRelays(state, 1, 0);

    FILE *fp = fopen(EVENT_FILE, "a");
    if (fp) {
        char ts[32];
        getTimestamp(ts, sizeof(ts));
        fprintf(fp, "%s | RESET | Manual EN reset restored Motor 1\n", ts);
        fclose(fp);
    }
    printf("System reset complete. Motor 1 restored, buzzer muted.\n");
    displayRelayStatus(state);
}
