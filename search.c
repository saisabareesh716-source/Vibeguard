#include "vibeguard.h"

void searchEventsByType(const char *keyword) {
    FILE *fp = fopen(EVENT_FILE, "r");
    if (!fp) {
        printf("No failover events recorded yet.\n");
        return;
    }
    char line[256];
    int found = 0;
    while (fgets(line, sizeof(line), fp)) {
        if (strstr(line, keyword)) {
            printf("%s", line);
            found++;
        }
    }
    fclose(fp);
    if (!found) {
        printf("No matching events found for '%s'.\n", keyword);
    }
}

void viewRecentLogs(int count) {
    FILE *fp = fopen(LOG_FILE, "r");
    if (!fp) {
        printf("No sensor logs found yet.\n");
        return;
    }
    char line[256];
    int total = 0;
    while (fgets(line, sizeof(line), fp)) {
        total++;
    }
    rewind(fp);
    int skip = (total > count) ? (total - count) : 0;
    int idx = 0;
    while (fgets(line, sizeof(line), fp)) {
        if (idx >= skip) {
            printf("%s", line);
        }
        idx++;
    }
    fclose(fp);
}
