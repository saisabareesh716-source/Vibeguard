#include "vibeguard.h"

int main(void) {
    SystemState state;
    loadConfig(&state);
    printHeader("VIBEGUARD v1.0 - TEAM JARVIS (KPRIET)");
    printf("MPU6050 21 Hz DLPF (Reg 0x1A -> 0x04) | Threshold: %.2f g\n", state.threshold);
    runDashboard(&state);
    return 0;
}
