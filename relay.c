#include "vibeguard.h"

void updateRelays(SystemState *state, int m1, int m2) {
    state->motor1Status = m1;
    state->motor2Status = m2;
}

void displayRelayStatus(const SystemState *state) {
    printf("Primary Motor 1 (D26 / IN1): %s\n", state->motor1Status ? "ON" : "OFF");
    printf("Backup  Motor 2 (D27 / IN2): %s\n", state->motor2Status ? "ON" : "OFF");
    printf("Green LED       (D32)      : %s\n", state->faultLatched ? "OFF" : "ON");
    printf("Red LED         (D33)      : %s\n", state->faultLatched ? "ON" : "OFF");
    printf("Active Buzzer   (D25)      : %s\n", state->buzzerActive ? "ON" : "OFF");
}
