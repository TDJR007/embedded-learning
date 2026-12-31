Day 1 — raw GPIO registers instead of digitalWrite. 1<<pin makes a bitmask; W1TS/W1TC registers are atomic set/clear, no race condition.

Project link: https://wokwi.com/projects/484495153156989953