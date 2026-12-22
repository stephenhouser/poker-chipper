// Poker chip dispenser: up to 8 columns, Heltec WiFi LoRa 32 (V1 or V2)
// Pins, limits and timing are in config.h.
//
// Each column: servo, 26 mm crank, 50 mm link rod, 52 mm slider stroke.
//   HOME = crank pointing away from the chamber, slider fully back
//   PUSH = crank pointing at the chamber, slider fully forward
//
// Serial commands (115200, press Enter). <c> is the column, 1 to 8.
//   n 3          number of columns in use
//   j <c> 1500   jog to a pulse width in microseconds
//   h <c>        save current position as HOME
//   p <c>        save current position as PUSH
//   s <c> 3000   speed, in microseconds of pulse width per second
//   c <c>        clear the saved HOME and PUSH
//   d <c> 5      dispense 5 chips from one column
//   d 1:5 2:3    dispense from several columns at the same time
//   q            stop dispensing; sliders return home
//   x [c]        release one servo, or all (stops pulses immediately)
//   ?            print settings
// n, h, p, s and c are kept in flash.
// The PRG button dispenses one chip from every calibrated column.
//
// "Dispensed" counts servo cycles. There is no chip sensor yet, so a jam or an
// empty tube is not detected.

#include <Arduino.h>
#include <ESP32Servo.h>
#include <Preferences.h>

#include "config.h"

constexpr int FRAME_MS = 20;  // one servo pulse period

enum class Phase { Idle, Waiting, Homing, Pushing, PushDwell, Returning, HomeDwell };

struct Column {
  Servo servo;
  int homeUs = 0;  // 0 = not calibrated
  int pushUs = 0;
  int speed = DEFAULT_SPEED;

  int currentUs = CENTER_US;
  int targetUs = CENTER_US;
  bool settling = false;  // first move after attaching: position unknown
  uint32_t settleUntil = 0;

  Phase phase = Phase::Idle;
  uint32_t phaseUntil = 0;
  int requested = 0;
  int done = 0;

  bool calibrated() const { return homeUs && pushUs; }
  bool busy() const { return phase != Phase::Idle; }
  bool moving() const {
    return phase == Phase::Homing || phase == Phase::Pushing ||
           phase == Phase::PushDwell || phase == Phase::Returning;
  }
};

Column columns[MAX_COLUMNS];
int columnCount = DEFAULT_COLUMNS;
int nextToStart = 0;  // round robin, so every column gets a turn
Preferences prefs;

bool reached(uint32_t when) { return (int32_t)(millis() - when) >= 0; }

// ---------- settings ----------

String key(const char *name, int i) { return String(name) + String(i + 1); }

void loadSettings() {
  prefs.begin("dispenser");

  // Carry over the calibration saved by the single-servo version to column 1.
  for (const char *name : {"home", "push", "speed"}) {
    if (!prefs.isKey(name)) continue;
    if (!prefs.isKey(key(name, 0).c_str()))
      prefs.putInt(key(name, 0).c_str(), prefs.getInt(name, 0));
    prefs.remove(name);
  }

  if (prefs.isKey("count"))
    columnCount = constrain(prefs.getInt("count", DEFAULT_COLUMNS), 1, MAX_COLUMNS);

  for (int i = 0; i < MAX_COLUMNS; i++) {
    Column &c = columns[i];
    if (prefs.isKey(key("home", i).c_str())) c.homeUs = prefs.getInt(key("home", i).c_str(), 0);
    if (prefs.isKey(key("push", i).c_str())) c.pushUs = prefs.getInt(key("push", i).c_str(), 0);
    if (prefs.isKey(key("speed", i).c_str())) c.speed = prefs.getInt(key("speed", i).c_str(), DEFAULT_SPEED);
    if (c.homeUs) c.currentUs = c.targetUs = c.homeUs;
  }
}

void printColumn(int i) {
  const Column &c = columns[i];
  Serial.printf("  %d: pin=%d now=%d home=%d push=%d speed=%d%s%s\n", i + 1,
                SERVO_PINS[i], c.currentUs, c.homeUs, c.pushUs, c.speed,
                c.calibrated() ? "" : "  NOT CALIBRATED",
                c.busy() ? "  dispensing" : "");
}

void printSettings() {
  Serial.printf("%d of %d columns in use, up to %d moving at once\n",
                columnCount, MAX_COLUMNS, MAX_MOVING);
  for (int i = 0; i < columnCount; i++) printColumn(i);
}

// ---------- motion ----------

void setTarget(int i, int us) {
  Column &c = columns[i];
  c.targetUs = constrain(us, MIN_US, MAX_US);
  if (!c.servo.attached()) {
    c.servo.setPeriodHertz(50);
    c.servo.attach(SERVO_PINS[i], MIN_US, MAX_US);
    c.servo.writeMicroseconds(c.currentUs);
    c.settling = true;
    c.settleUntil = millis() + FIRST_MOVE_MS;
  }
}

void release(int i) {
  Column &c = columns[i];
  if (c.busy()) Serial.printf("column %d stopped at %d/%d\n", i + 1, c.done, c.requested);
  c.phase = Phase::Idle;
  c.servo.detach();
  c.targetUs = c.currentUs;
}

void enter(Column &c, Phase phase, int dwellMs = 0) {
  c.phase = phase;
  c.phaseUntil = millis() + dwellMs;
}

void updateColumn(int i) {
  Column &c = columns[i];
  if (c.settling && reached(c.settleUntil)) c.settling = false;

  // One step toward the target per frame.
  if (c.servo.attached() && c.currentUs != c.targetUs && !c.settling) {
    const int step = max(1, c.speed * FRAME_MS / 1000);
    c.currentUs += constrain(c.targetUs - c.currentUs, -step, step);
    c.servo.writeMicroseconds(c.currentUs);
  }
  const bool arrived = c.currentUs == c.targetUs && !c.settling;

  switch (c.phase) {
    case Phase::Idle:
    case Phase::Waiting:
      break;  // startColumns() moves it on
    case Phase::Homing:
      if (arrived) enter(c, Phase::HomeDwell, HOME_DWELL_MS);
      break;
    case Phase::Pushing:
      if (arrived) enter(c, Phase::PushDwell, PUSH_DWELL_MS);
      break;
    case Phase::PushDwell:
      if (reached(c.phaseUntil)) {
        setTarget(i, c.homeUs);
        enter(c, Phase::Returning);
      }
      break;
    case Phase::Returning:
      if (arrived) {
        c.done++;
        enter(c, Phase::HomeDwell, HOME_DWELL_MS);
      }
      break;
    case Phase::HomeDwell:
      if (!reached(c.phaseUntil)) break;
      if (c.done < c.requested) {
        enter(c, Phase::Waiting);
      } else {
        enter(c, Phase::Idle);
        Serial.printf("column %d done: %d cycles\n", i + 1, c.done);
      }
      break;
  }
}

// Let waiting columns move, without exceeding MAX_MOVING.
void startColumns() {
  int moving = 0;
  for (int i = 0; i < columnCount; i++) moving += columns[i].moving();

  for (int n = 0; n < columnCount && moving < MAX_MOVING; n++) {
    const int i = (nextToStart + n) % columnCount;
    Column &c = columns[i];
    if (c.phase != Phase::Waiting) continue;

    const bool atHome = c.servo.attached() && c.currentUs == c.homeUs;
    setTarget(i, atHome ? c.pushUs : c.homeUs);
    enter(c, atHome ? Phase::Pushing : Phase::Homing);
    moving++;
    nextToStart = (i + 1) % columnCount;
    n = -1;  // rescan from the new starting point
  }
}

void queueChips(int i, int count) {
  Column &c = columns[i];
  c.requested = count;
  c.done = 0;
  enter(c, Phase::Waiting);
}

void stopDispensing() {
  for (int i = 0; i < columnCount; i++) {
    Column &c = columns[i];
    if (!c.busy()) continue;
    c.requested = c.done;
    if (c.phase == Phase::Pushing || c.phase == Phase::PushDwell) {
      c.requested++;  // this stroke may already have pushed a chip out
      setTarget(i, c.homeUs);
      enter(c, Phase::Returning);
    } else if (c.phase == Phase::Returning) {
      c.requested++;
    } else if (c.phase == Phase::Waiting) {
      enter(c, Phase::HomeDwell);
    }
  }
}

// ---------- commands ----------

// Reads a whole number and moves past it. Rejects anything else.
bool readInt(const char *&s, int &value) {
  while (*s == ' ') s++;
  char *end;
  const long v = strtol(s, &end, 10);
  if (end == s || (*end && *end != ' ' && *end != ':')) return false;
  value = constrain(v, -100000L, 100000L);
  s = end;
  return true;
}

bool atEnd(const char *s) {
  while (*s == ' ') s++;
  return !*s;
}

// Reads a column number and turns it into an index.
bool readColumn(const char *&s, int &i) {
  if (!readInt(s, i) || i < 1 || i > columnCount) {
    Serial.printf("give a column from 1 to %d\n", columnCount);
    return false;
  }
  i--;
  return true;
}

void dispenseCommand(const char *s) {
  int counts[MAX_COLUMNS] = {};
  const bool pairs = strchr(s, ':') != nullptr;

  // Check the whole request before moving anything.
  do {
    int i, count;
    if (!readColumn(s, i)) return;
    if (pairs && *s++ != ':') {
      Serial.println("use d 1:5 2:3");
      return;
    }
    if (!readInt(s, count) || count < 1 || count > MAX_CHIPS || *s == ':') {
      Serial.printf("give a chip count from 1 to %d\n", MAX_CHIPS);
      return;
    }
    if (counts[i]) {
      Serial.printf("column %d is listed twice\n", i + 1);
      return;
    }
    if (!columns[i].calibrated()) {
      Serial.printf("column %d is not calibrated: jog with j, then save with h and p\n", i + 1);
      return;
    }
    if (columns[i].busy()) {
      Serial.printf("column %d is still dispensing\n", i + 1);
      return;
    }
    counts[i] = count;
  } while (pairs && !atEnd(s));

  if (!atEnd(s)) {
    Serial.println("use d <column> <chips>, or d 1:5 2:3");
    return;
  }
  for (int i = 0; i < columnCount; i++)
    if (counts[i]) queueChips(i, counts[i]);
}

void setCount(int n) {
  for (int i = n; i < columnCount; i++) release(i);
  columnCount = n;
  nextToStart = 0;
  prefs.putInt("count", n);
}

void handleCommand(const char *line) {
  while (*line == ' ') line++;
  if (!*line) return;
  const char cmd = *line;
  const char *s = line + 1;
  int i, value;

  switch (cmd) {
    case '?':
      printSettings();
      return;
    case 'd':
      dispenseCommand(s);
      return;
    case 'q':
      stopDispensing();
      return;
    case 'n':
      if (!readInt(s, value) || !atEnd(s) || value < 1 || value > MAX_COLUMNS) {
        Serial.printf("give a number of columns from 1 to %d\n", MAX_COLUMNS);
        return;
      }
      setCount(value);
      printSettings();
      return;
    case 'x':
      if (atEnd(s)) {
        for (i = 0; i < columnCount; i++) release(i);
        Serial.println("all servos released");
      } else if (readColumn(s, i)) {
        release(i);
        Serial.printf("column %d released\n", i + 1);
      }
      return;
    case 'j': case 'h': case 'p': case 's': case 'c':
      break;
    default:
      Serial.println("commands: n <columns> | j <c> <us> | h <c> | p <c> | s <c> <speed> | "
                     "c <c> | d <c> <chips> | d 1:5 2:3 | q | x [c] | ?");
      return;
  }

  // The rest act on one idle column.
  if (!readColumn(s, i)) return;
  Column &c = columns[i];
  if (c.busy()) {
    Serial.printf("column %d is dispensing; send q first\n", i + 1);
    return;
  }
  const bool needsValue = cmd == 'j' || cmd == 's';
  if ((needsValue && (!readInt(s, value) || value < 1)) || !atEnd(s)) {
    Serial.printf("use %c <column>%s\n", cmd, needsValue ? " <value>" : "");
    return;
  }
  if ((cmd == 'h' || cmd == 'p') &&
      (!c.servo.attached() || c.currentUs != c.targetUs || c.settling)) {
    Serial.println("jog there with j first, and wait for it to stop");
    return;
  }

  switch (cmd) {
    case 'j':
      setTarget(i, value);
      Serial.printf("column %d moving to %d\n", i + 1, c.targetUs);
      return;
    case 'h':
      c.homeUs = c.currentUs;
      prefs.putInt(key("home", i).c_str(), c.homeUs);
      break;
    case 'p':
      c.pushUs = c.currentUs;
      prefs.putInt(key("push", i).c_str(), c.pushUs);
      break;
    case 's':
      c.speed = constrain(value, 50, MAX_SPEED);
      prefs.putInt(key("speed", i).c_str(), c.speed);
      break;
    case 'c':
      c.homeUs = c.pushUs = 0;
      prefs.remove(key("home", i).c_str());
      prefs.remove(key("push", i).c_str());
      break;
  }
  printColumn(i);
}

// Collects a line without blocking, so servos keep moving while you type.
void readSerial() {
  static char line[96];
  static size_t length = 0;
  static bool tooLong = false;
  while (Serial.available()) {
    const char ch = Serial.read();
    if (ch == '\n' || ch == '\r') {
      line[length] = 0;
      if (tooLong) Serial.println("line too long, ignored");
      else handleCommand(line);
      length = 0;
      tooLong = false;
    } else if (ch == '\b' || ch == 127) {
      if (length) length--;
    } else if (length < sizeof(line) - 1) {
      line[length++] = ch;
    } else {
      tooLong = true;
    }
  }
}

void readButton() {
  static bool stable = false, last = false;
  static uint32_t changed = 0;
  const bool down = digitalRead(BUTTON_PIN) == LOW;
  if (down != last) {
    last = down;
    changed = millis();
  }
  if (down == stable || !reached(changed + 30)) return;
  stable = down;
  if (!down) return;

  bool any = false;
  for (int i = 0; i < columnCount; i++) {
    any |= columns[i].calibrated();
    if (columns[i].calibrated() && !columns[i].busy()) queueChips(i, 1);
  }
  if (!any) Serial.println("no calibrated columns yet");
}

void setup() {
  Serial.begin(115200);
  pinMode(BUTTON_PIN, INPUT_PULLUP);
  loadSettings();
  // No pulses are sent until a column is first used, so nothing moves at boot.
  // That first move can be a jump, because the servo's position is unknown.
  Serial.println("\nChip dispenser. Send ? for settings.");
  printSettings();
}

void loop() {
  static uint32_t nextFrame = 0;
  readSerial();
  readButton();
  if (reached(nextFrame)) {
    nextFrame = millis() + FRAME_MS;
    for (int i = 0; i < columnCount; i++) updateColumn(i);
    startColumns();
  }
  delay(1);
}
