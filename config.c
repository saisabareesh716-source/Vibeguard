#include "vibeguard.h"

void initDefaultConfig(SystemState *state) {
    state->baseX = 0.00f;
    state->baseY = 0.00f;
    state->baseZ = 1.00f;
    state->threshold = DISTURBANCE_THRESHOLD;
    state->requiredHits = REQUIRED_HITS;
    state->hitCount = 0;
    state->faultLatched = 0;
    state->motor1Status = 1;
    state->motor2Status = 0;
    state->buzzerActive = 0;
}

void loadConfig(SystemState *state) {
    FILE *fp = fopen(CONFIG_FILE, "r");
    initDefaultConfig(state);
    if (!fp) {
        saveConfig(state);
        return;
    }
    fscanf(fp, "threshold=%f\n", &state->threshold);
    fscanf(fp, "requiredHits=%d\n", &state->requiredHits);
    fscanf(fp, "baseX=%f\n", &state->baseX);
    fscanf(fp, "baseY=%f\n", &state->baseY);
    fscanf(fp, "baseZ=%f\n", &state->baseZ);
    fclose(fp);
}

void saveConfig(const SystemState *state) {
    FILE *fp = fopen(CONFIG_FILE, "w");
    if (!fp) return;
    fprintf(fp, "threshold=%.2f\n", state->threshold);
    fprintf(fp, "requiredHits=%d\n", state->requiredHits);
    fprintf(fp, "baseX=%.2f\n", state->baseX);
    fprintf(fp, "baseY=%.2f\n", state->baseY);
    fprintf(fp, "baseZ=%.2f\n", state->baseZ);
    fclose(fp);
}
