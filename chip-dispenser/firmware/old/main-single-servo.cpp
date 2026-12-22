// Poker chip dispenser: single-column servo test, Heltec WiFi LoRa 32 (V1 or V2)
//
// MG90S turning a 26 mm crank, 50 mm link rod, 52 mm slider stroke.
//   HOME = crank pointing away from the chamber, slider fully back
//   PUSH = crank pointing at the chamber, slider fully forward
// The full stroke needs close to 180 degrees of servo travel.
//
// Serial commands (115200, press Enter):
//   j 1500   jog to a pulse width in microseconds
//   h        save current position as HOME   (kept in flash)
//   p        save current position as PUSH   (kept in flash)
//   s 3000   speed, in microseconds of pulse width per second (kept in flash)
//   d 5      dispense 5 chips
//   x        release the servo (stop sending pulses)
//   c        clear the saved HOME and PUSH
//   ?        print settings
// The PRG button dispenses one chip.
// Dispensing is refused until HOME and PUSH have both been saved.

#include <Arduino.h>
#include <ESP32Servo.h>
#include <Preferences.h>

constexpr int SERVO_PIN  = 17;  // not used by the OLED or LoRa radio
constexpr int BUTTON_PIN = 0;   // onboard PRG button, active low

// Hard limits. MG90S clones vary: if the servo buzzes against its own end
// stop before reaching these, back off with j and don't go further that way.
constexpr int MIN_US = 500;
constexpr int MAX_US = 2500;
constexpr int CENTER_US = 1500;

// Loaded from flash at boot; 0 means not calibrated yet.
int homeUs = 0;
int pushUs = 0;
int speedUsPerSec = 3000;

constexpr int PUSH_DWELL_MS = 150;  // hold at full push
constexpr int HOME_DWELL_MS = 250;  // let the next chip drop

Servo servo;
Preferences prefs;
int currentUs = CENTER_US;

void moveTo(int target) {
  target = constrain(target, MIN_US, MAX_US);
  if (!servo.attached()) {
    servo.setPeriodHertz(50);
    servo.attach(SERVO_PIN, MIN_US, MAX_US);
  }
  const int step = max(1, speedUsPerSec / 50);  // one step per 20 ms frame
  while (currentUs != target) {
    currentUs += constrain(target - currentUs, -step, step);
    servo.writeMicroseconds(currentUs);
    delay(20);
  }
  servo.writeMicroseconds(currentUs);
}

void dispense(int count) {
  if (!homeUs || !pushUs) {
    Serial.println("not calibrated: jog with j, then save with h and p");
    return;
  }
  count = constrain(count, 1, 50);
  moveTo(homeUs);
  for (int i = 1; i <= count; i++) {
    moveTo(pushUs);
    delay(PUSH_DWELL_MS);
    moveTo(homeUs);
    delay(HOME_DWELL_MS);
    Serial.printf("cycle %d/%d\n", i, count);
  }
}

void printSettings() {
  Serial.printf("now=%d  home=%d  push=%d  speed=%d us/s\n",
                currentUs, homeUs, pushUs, speedUsPerSec);
}

void handleCommand(String line) {
  line.trim();
  if (line.isEmpty()) return;
  const int value = line.substring(1).toInt();
  switch (line[0]) {
    case 'j': if (value > 0) moveTo(value); break;
    case 'h': homeUs = currentUs; prefs.putInt("home", homeUs); break;
    case 'p': pushUs = currentUs; prefs.putInt("push", pushUs); break;
    case 's':
      if (value > 0) {
        // speedUsPerSec = constrain(value, 50, 10000);
        speedUsPerSec = constrain(value, 50, 20000);
        prefs.putInt("speed", speedUsPerSec);
      }
      break;
    case 'c':
      homeUs = pushUs = 0;
      prefs.remove("home");
      prefs.remove("push");
      break;
    case 'd': dispense(value); break;
    case 'x': servo.detach(); Serial.println("released"); break;
    case '?': break;
    default:  Serial.println("commands: j <us>, h, p, s <speed>, d <n>, x, c, ?");
  }
  printSettings();
}

void setup() {
  Serial.begin(115200);
  pinMode(BUTTON_PIN, INPUT_PULLUP);
  prefs.begin("dispenser");
  homeUs = prefs.getInt("home", 0);
  pushUs = prefs.getInt("push", 0);
  speedUsPerSec = prefs.getInt("speed", speedUsPerSec);
  if (homeUs) currentUs = homeUs;

  // No pulses are sent until the first command, so nothing
  // moves at boot. The first move may be a jump: its position is unknown.
  Serial.println("\nChip dispenser servo test. Send ? for settings.");
  printSettings();
}

void loop() {
  if (Serial.available()) handleCommand(Serial.readStringUntil('\n'));

  if (digitalRead(BUTTON_PIN) == LOW) {
    delay(30);
    if (digitalRead(BUTTON_PIN) == LOW) {
      dispense(1);
      while (digitalRead(BUTTON_PIN) == LOW) delay(10);
    }
  }
}
