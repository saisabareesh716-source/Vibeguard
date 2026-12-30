# Vibeguard
VibeGuard is an ESP32 and MPU6050 automated motor failover system. Using a 21 Hz DLPF (0x1A->0x04), 0.58g threshold, and 2-hit confirmation, it detects abnormal vibrations on Motor 1 and switches via relay to standby Motor 2 while triggering an OLED alert, red LED, and buzzer. Includes modular C architecture, logging, and manual EN reset.
