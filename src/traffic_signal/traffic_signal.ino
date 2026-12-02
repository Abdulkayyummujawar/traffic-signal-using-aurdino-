#include <LedControl.h>

// =================================================
// 8x8 MAX7219 MATRIX
// DIN = 12, CLK = 11, CS = 10
// =================================================
LedControl lc = LedControl(12, 11, 10, 1);

// =================================================
// PIN MAP (Road index: 0=R1, 1=R2, 2=R3, 3=R4)
// =================================================
const int RED[4]    = {2, 5, 8, A0};
const int YELLOW[4]  = {3, 6, 9, A1};
const int GREEN[4]   = {4, 7, 13, A2};

const int GREEN_TIME  = 15; // seconds
const int YELLOW_TIME = 2;  // seconds
const int NUM_ROADS    = 4;

// =================================================
// NUMBER PATTERNS (3x5 font)
// =================================================
byte numbers[10][5] = {
  {B111, B101, B101, B101, B111}, // 0
  {B010, B110, B010, B010, B111}, // 1
  {B111, B001, B111, B100, B111}, // 2
  {B111, B001, B111, B001, B111}, // 3
  {B101, B101, B111, B001, B001}, // 4
  {B111, B100, B111, B001, B111}, // 5
  {B111, B100, B111, B101, B111}, // 6
  {B111, B001, B001, B001, B001}, // 7
  {B111, B101, B111, B101, B111}, // 8
  {B111, B101, B111, B001, B111}  // 9
};

// =================================================
// SHOW NUMBER (handles 1 or 2 digits)
// =================================================
void drawDigit(int digit, int colOffset) {
  for (int row = 0; row < 5; row++) {
    byte pattern = numbers[digit][row];
    for (int col = 0; col < 3; col++) {
      bool on = pattern & (1 << (2 - col));
      lc.setLed(0, row + 1, col + colOffset, on);
    }
  }
}

void showNumber(int num) {
  lc.clearDisplay(0);

  if (num < 10) {
    drawDigit(num, 2);          // centered single digit
  } else {
    drawDigit(num / 10, 0);     // tens
    drawDigit(num % 10, 4);     // ones
  }
}

// =================================================
// FORCE EVERY LIGHT OFF, THEN SET ALL ROADS RED.
// Every GREEN and YELLOW pin is explicitly switched
// OFF first, then every RED is explicitly switched ON.
// No pin is ever left ambiguous between phases, so a
// green or yellow can't "leak" into the next road's cycle.
// =================================================
void allRed() {
  for (int r = 0; r < NUM_ROADS; r++) {
    digitalWrite(GREEN[r], LOW);
    digitalWrite(YELLOW[r], LOW);
  }
  for (int r = 0; r < NUM_ROADS; r++) {
    digitalWrite(RED[r], HIGH);
  }
}

// =================================================
// RUN ONE ROAD'S FULL CYCLE (all-red -> green -> yellow -> red)
// =================================================
void runRoad(int road) {
  // Reset every road to a known RED state first
  allRed();
  delay(500); // brief all-red clearance gap before this road goes green

  // GREEN phase
  digitalWrite(RED[road], LOW);
  digitalWrite(GREEN[road], HIGH);
  for (int i = GREEN_TIME; i >= 1; i--) {
    showNumber(i);
    delay(1000);
  }

  // YELLOW phase
  digitalWrite(GREEN[road], LOW);
  digitalWrite(YELLOW[road], HIGH);
  for (int i = YELLOW_TIME; i >= 1; i--) {
    showNumber(i);
    delay(1000);
  }

  // Back to RED
  digitalWrite(YELLOW[road], LOW);
  digitalWrite(RED[road], HIGH);
}

// =================================================
// SETUP
// =================================================
void setup() {
  for (int r = 0; r < NUM_ROADS; r++) {
    pinMode(RED[r], OUTPUT);
    pinMode(YELLOW[r], OUTPUT);
    pinMode(GREEN[r], OUTPUT);
  }

  lc.shutdown(0, false);
  lc.setIntensity(0, 8);
  lc.clearDisplay(0);

  allRed();
}

// =================================================
// LOOP: cycle roads 0,1,2,3 in sequence, forever
// =================================================
void loop() {
  for (int road = 0; road < NUM_ROADS; road++) {
    runRoad(road);
  }
}
