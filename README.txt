====================================================
VIBEGUARD: AUTOMATED MOTOR FAILOVER SYSTEM
Team Jarvis - KPR Institute of Engineering & Technology
====================================================

This repository follows a modular C project structure
modeling the VibeGuard embedded failover pipeline:
- 21 Hz DLPF (MPU6050 Register 0x1A -> 0x04)
- Manhattan Deviation Delta >= 0.58 g
- 2-Hit Consecutive Confirmation
- Latched Failover (Motor 1 OFF, Backup Motor 2 ON)
- Manual Reset (EN Button)

Files:
- main.c, config.c, sensor.c, failover.c, relay.c,
  search.c, utility.c, gui.c, vibeguard.h
- VibeGuard.dev, VibeGuard.layout, Makefile.win
- config.txt, sensor_logs.txt, failover_events.txt
- FLOWCHART_STEPS.txt, GUI_SETUP_README.txt,
  TESTING_GUIDE.txt, TEAM_MODULE_GUIDE.txt

How to Compile:
  gcc main.c config.c sensor.c failover.c relay.c search.c utility.c gui.c -lm -o VibeGuard.exe
  (or open VibeGuard.dev in Dev-C++ and press F11)
