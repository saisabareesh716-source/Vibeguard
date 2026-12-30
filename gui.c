#include "vibeguard.h"

void runDashboard(SystemState *state) {
    int choice;
    float ax, ay, az;
    char keyword[64];

    while (1) {
        printHeader("VIBEGUARD CONTROL DASHBOARD");
        printf("Active Motor : %s | Hits: %d/%d | Threshold: %.2f g\n",
               state->faultLatched ? "M2 (BACKUP)" : "M1 (PRIMARY)",
               state->hitCount, state->requiredHits, state->threshold);
        printf("----------------------------------------\n");
        printf("1. Simulate / Enter MPU6050 Vibration Reading\n");
        printf("2. View Relay, LED & Buzzer Status\n");
        printf("3. Calibrate Baseline (Ax0, Ay0, Az0)\n");
        printf("4. View Recent Sensor Logs\n");
        printf("5. Search Failover Events\n");
        printf("6. Manual Reset (EN Button)\n");
        printf("7. Exit\n");
        printf("Enter choice: ");

        if (scanf("%d", &choice) != 1) {
            clearInputBuffer();
            printf("Invalid choice. Try again.\n");
            continue;
        }

        switch (choice) {
            case 1:
                printf("Enter Ax Ay Az (in g, e.g., 0.45 0.20 1.00): ");
                if (scanf("%f %f %f", &ax, &ay, &az) == 3) {
                    evaluateVibration(state, ax, ay, az);
                } else {
                    clearInputBuffer();
                    printf("Invalid reading format.\n");
                }
                break;
            case 2:
                printHeader("HARDWARE OUTPUT STATUS");
                displayRelayStatus(state);
                break;
            case 3:
                calibrateBaseline(state);
                break;
            case 4:
                printHeader("RECENT SENSOR LOGS");
                viewRecentLogs(10);
                break;
            case 5:
                printf("Enter keyword (e.g., FAILOVER or RESET): ");
                scanf("%63s", keyword);
                printHeader("EVENT SEARCH RESULTS");
                searchEventsByType(keyword);
                break;
            case 6:
                resetSystem(state);
                break;
            case 7:
                saveConfig(state);
                printf("Exiting VibeGuard Control Dashboard.\n");
                return;
            default:
                printf("Invalid option. Select 1-7.\n");
        }
    }
}
