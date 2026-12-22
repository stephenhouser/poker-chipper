// Hardware settings for the chip dispenser. Edit these to match your wiring.
#pragma once

constexpr int MAX_COLUMNS = 8;

// Columns in use the first time the board runs. Change it later without
// reflashing by sending "n 5"; that value is kept in flash and wins over this.
constexpr int DEFAULT_COLUMNS = 3;

// Servo signal pin for columns 1..8, in order.
//   17, 23, 22, 13  free on this board
//   25              also the onboard LED, which will flicker
//   21              free on a V1; on a V2 it also switches the Vext supply
//   2, 12           boot-mode pins. If the board won't flash or start with a
//                   servo plugged in here, unplug it or use a servo driver.
// Avoid 4, 15, 16 (OLED), 5, 14, 18, 19, 26, 27 (LoRa) and 34-39 (input only).
constexpr int SERVO_PINS[MAX_COLUMNS] = {17, 23, 22, 13, 25, 21, 2, 12};

// Most columns allowed to move at once while dispensing. Raise it only if the
// servo supply can take it: allow roughly 1 A per moving servo.
constexpr int MAX_MOVING = 3;

constexpr int BUTTON_PIN = 0;  // onboard PRG button, active low

// Hard pulse limits, all servos. If one buzzes against its own end stop before
// reaching these, back off with j and don't go further that way.
constexpr int MIN_US = 500;
constexpr int MAX_US = 2500;
constexpr int CENTER_US = 1500;

constexpr int DEFAULT_SPEED = 3000;  // microseconds of pulse width per second
constexpr int MAX_SPEED = 20000;

constexpr int PUSH_DWELL_MS = 150;    // hold at full push
constexpr int HOME_DWELL_MS = 250;    // let the next chip drop
constexpr int FIRST_MOVE_MS = 800;    // settle time when a servo is first driven
constexpr int MAX_CHIPS = 100;        // most chips per column in one request
