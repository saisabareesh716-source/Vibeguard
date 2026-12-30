#ifndef VIBEGUARD_H
#define VIBEGUARD_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <time.h>

/* Hardware Pin Mapping (Reference for ESP32 DevKit V1) */
#define PIN_RELAY_M1    26
#define PIN_RELAY_M2    27
#define PIN_BUZZER      25
#define PIN_LED_GREEN   32
#define PIN_LED_RED     33
#define PIN_SDA         21
#define PIN_SCL         22

/* MPU6050 & Filter Parameters */
#define MPU_ADDR                0x68
#define OLED_ADDR               0x3C
#define DLPF_CONFIG_REG         0x1A
#define DLPF_21HZ_VAL           0x04
#define DISTURBANCE_THRESHOLD   0.58f
#define REQUIRED_HITS           2

/* Data File Names */
#define LOG_FILE        "sensor_logs.txt"
#define EVENT_FILE      "failover_events.txt"
#define CONFIG_FILE     "config.txt"

typedef struct {
    float baseX;
    float baseY;
    float baseZ;
    float threshold;
    int requiredHits;
    int hitCount;
    int faultLatched;      /* 0 = Normal (M1 Active), 1 = Failover (M2 Active) */
    int motor1Status;      /* 1 = ON, 0 = OFF */
    int motor2Status;      /* 1 = ON, 0 = OFF */
    int buzzerActive;      /* 1 = ON, 0 = OFF */
} SystemState;

/* config.c */
void initDefaultConfig(SystemState *state);
void loadConfig(SystemState *state);
void saveConfig(const SystemState *state);

/* sensor.c */
float computeManhattanDelta(float ax, float ay, float az, const SystemState *state);
void logSensorReading(float ax, float ay, float az, float delta);
void calibrateBaseline(SystemState *state);

/* failover.c */
void triggerFailover(SystemState *state, float delta);
void evaluateVibration(SystemState *state, float ax, float ay, float az);
void resetSystem(SystemState *state);

/* relay.c */
void updateRelays(SystemState *state, int m1, int m2);
void displayRelayStatus(const SystemState *state);

/* search.c */
void searchEventsByType(const char *keyword);
void viewRecentLogs(int count);

/* utility.c */
void getTimestamp(char *buffer, size_t size);
void printHeader(const char *title);
void clearInputBuffer(void);

/* gui.c (Interactive Console / Menu Interface) */
void runDashboard(SystemState *state);

#endif /* VIBEGUARD_H */
