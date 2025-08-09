#include <Adafruit_NeoPixel.h>
#include <math.h>

#define HALL_PIN     2              // Hall sensor digital pin
#define NEOPIXEL_PIN 4              // NeoPixel DIN pin
#define NUM_LEDS     18             // Number of LEDs vertically
#define BRIGHTNESS   50

Adafruit_NeoPixel strip(NUM_LEDS, NEOPIXEL_PIN, NEO_GRB + NEO_KHZ800);

// Word to display (uppercase only)
const char* wordToDisplay = "J U   MAKERSPACE 1";

const int charWidth = 10; // Number of columns per character
const int spacing = 2;    // Columns of spacing between characters

// Define bitmaps for each letter (10 columns)
const uint16_t font[][10] = {
// A
{ 0b1000000000,
  0b0110000000,
  0b0001100000,
  0b0000111000,
  0b0000100100,
  0b0000100010,
  0b0000100100,
  0b0000111000,
  0b0001000000,
  0b1110000000},

// B
{ 0b1111111110,
  0b1000010010,
  0b1000010010,
  0b1000010010,
  0b1000010010,
  0b1000010010,
  0b1000010010,
  0b0100101100,
  0b0011000000,
  0b0000000000},

// C
{ 0b0011110000,
  0b0100001000,
  0b1000000100,
  0b1000000010,
  0b1000000010,
  0b1000000010,
  0b1000000010,
  0b1000000010,
  0b1000000100,
  0b0100001000},

// D
{ 0b1111111110,
  0b1000000010,
  0b1000000010,
  0b1000000010,
  0b1000000010,
  0b1000000010,
  0b1000000010,
  0b0100000100,
  0b0011111000,
  0b0000000000},

// E
{ 0b1111111110,
  0b1000010010,
  0b1000010010,
  0b1000010010,
  0b1000010010,
  0b1000010010,
  0b1000000010,
  0b1000000010,
  0b1000000010,
  0b1000000010},

// F
{ 0b1111111110,
  0b0000010010,
  0b0000010010,
  0b0000010010,
  0b0000010010,
  0b0000010010,
  0b0000000010,
  0b0000000010,
  0b00000000100,
  0b0000000010},

// G
{ 0b0011111000,
  0b0100000100,
  0b1000000010,
  0b1000000010,
  0b1000000010,
  0b1000100010,
  0b1000100010,
  0b1000100010,
  0b0111100000,
  0b0000100000},

// H
{ 0b1111111110,
  0b0000010000,
  0b0000010000,
  0b0000010000,
  0b0000010000,
  0b0000010000,
  0b0000010000,
  0b0000010000,
  0b0000010000,
  0b1111111110},

// I
{ 0b0000000000,
  0b0000000000,
  0b0000000000,
  0b1000000010,
  0b1000000010,
  0b1111111110,
  0b1000000010,
  0b0000000000,
  0b0000000000,
  0b0000000000},

// J
{ 0b0110000000,
  0b1000000000,
  0b1000000000,
  0b1000000000,
  0b1000000000,
  0b1000000010,
  0b1000000010,
  0b0100000010,
  0b0011111110,
  0b0000000000},

// K
{ 0b1111111110,
  0b0000100000,
  0b0000100000,
  0b0000100000,
  0b0001100000,
  0b0010010000,
  0b0100001000,
  0b1000000100,
  0b0000000010,
  0b0000000000},

// L
{ 0b1111111110,
  0b1000000000,
  0b1000000000,
  0b1000000000,
  0b1000000000,
  0b1000000000,
  0b1000000000,
  0b1000000000,
  0b1000000000,
  0b1000000000},

// M
{ 0b1111111110,
  0b0000000100,
  0b0000001000,
  0b0000010000,
  0b0000100000,
  0b0000100000,
  0b0000010000,
  0b0000001000,
  0b0000000100,
  0b1111111110},

// N
{ 0b1111111110,
  0b0000000100,
  0b0000001000,
  0b0000010000,
  0b0000100000,
  0b0001000000,
  0b0010000000,
  0b0100000000,
  0b1000000000,
  0b1111111110},

// O
{ 0b0011111000,
  0b0100000100,
  0b1000000010,
  0b1000000010,
  0b1000000010,
  0b1000000010,
  0b1000000010,
  0b0100000100,
  0b0011111000,
  0b0000000000},

// P
{ 0b1111111110,
  0b0001000010,
  0b0001000010,
  0b0001000010,
  0b0001000010,
  0b0001000010,
  0b0001000010,
  0b0000100100,
  0b0000011000,
  0b0000000000},

// Q
{ 0b0011111000,
  0b0100000100,
  0b1000000010,
  0b1000000010,
  0b1001000010,
  0b1010000010,
  0b0100000010,
  0b1100000100,
  0b1011111000,
  0b0000000000},

// R
{ 0b1111111110,
  0b0001000010,
  0b0001000010,
  0b0001000010,
  0b0001000010,
  0b0011000010,
  0b0101000010,
  0b1000100100,
  0b0000011000,
  0b0000000000},

// S
{ 0b0100011100,
  0b1000100010,
  0b1000100010,
  0b1000100010,
  0b1000100010,
  0b1000100010,
  0b1000100010,
  0b1001000100,
  0b0110000000,
  0b0000000000},

// T
{ 0b0000000010,
  0b0000000010,
  0b0000000010,
  0b0000000010,
  0b0000000010,
  0b1111111110,
  0b0000000010,
  0b0000000010,
  0b0000000010,
  0b0000000010},

// U
{ 0b0011111110,
  0b0100000000,
  0b1000000000,
  0b1000000000,
  0b1000000000,
  0b1000000000,
  0b1000000000,
  0b1000000000,
  0b0100000000,
  0b0011111110},

// V
{ 0b0000011110,
  0b0001100000,
  0b0110000000,
  0b1000000000,
  0b1000000000,
  0b1000000000,
  0b1000000000,
  0b0110000000,
  0b0001100000,
  0b0000011110},

// W
{ 0b0111111110,
  0b1000000000,
  0b0100000000,
  0b0010000000,
  0b0001000000,
  0b0001000000,
  0b0011000000,
  0b0100000000,
  0b1000000000,
  0b0111111110},

// X
{ 0b1000000010,
  0b0100000100,
  0b0010001000,
  0b0001010000,
  0b0000100000,
  0b0000100000,
  0b0001010000,
  0b0010001000,
  0b0100000100,
  0b1000000010},

// Y
{ 0b0000000010,
  0b0000000100,
  0b0000001000,
  0b0000010000,
  0b0000100000,
  0b1111100000,
  0b0000010000,
  0b0000001000,
  0b0000000100,
  0b0000000010},

// Z
{ 0b1000000010,
  0b1000000010,
  0b1100000010,
  0b1010000010,
  0b1001000010,
  0b1000100010,
  0b1000010010,
  0b1000001010,
  0b1000000110,
  0b1000000010},

//SPACE
{ 0b0000000000,
  0b0000000000,
  0b0000000000,
  0b0000000000,
  0b0000000000,
  0b0000000000,
  0b0000000000,
  0b0000000000,
  0b0000000000,
  0b0000000000},

//Heart
{ 0b0000111000,
  0b0001111100,
  0b0011111110,
  0b0111111110,
  0b1111111100,
  0b1111111100,
  0b0111111110,
  0b0011111110,
  0b0001111100,
  0b0000111000}
};



int getFontIndex(char c) {
  switch (c) {
    case 'A': return 0;  case 'B': return 1;  case 'C': return 2;
    case 'D': return 3;  case 'E': return 4;  case 'F': return 5;
    case 'G': return 6;  case 'H': return 7;  case 'I': return 8;
    case 'J': return 9;  case 'K': return 10; case 'L': return 11;
    case 'M': return 12; case 'N': return 13; case 'O': return 14;
    case 'P': return 15; case 'Q': return 16; case 'R': return 17;
    case 'S': return 18; case 'T': return 19; case 'U': return 20;
    case 'V': return 21; case 'W': return 22; case 'X': return 23;
    case 'Y': return 24; case 'Z': return 25; case ' ': return 26;
    case '1': return 27;
    default: return -1;
  }
}

unsigned long lastRotationTime = 0;
float timePerDegree = 0;
bool gotFirstRotation = false;
int lastHallState = HIGH;

void setup() {
  Serial.begin(115200);
  pinMode(HALL_PIN, INPUT);
  strip.begin();
  strip.setBrightness(BRIGHTNESS);
  strip.clear();
  strip.show();
}

void loop() {
  int hallState = digitalRead(HALL_PIN);
  unsigned long now = millis();

  if (lastHallState == HIGH && hallState == LOW) {
    if (gotFirstRotation) {
      unsigned long rotationDuration = now - lastRotationTime;
      timePerDegree = rotationDuration / 360.0;
    }
    lastRotationTime = now;
    gotFirstRotation = true;
  }
  lastHallState = hallState;

  if (!gotFirstRotation || timePerDegree <= 0) return;

  float elapsed = now - lastRotationTime;
  float angle = elapsed / timePerDegree;
  if (angle > 360) angle = fmod(angle, 360);

  displayWord(wordToDisplay, angle);
}

void displayWord(const char* word, float angle) {
  int totalCols = strlen(word) * (charWidth + spacing);
  int colIndex = -1;

  if (angle >= 0 && angle < totalCols * 1.5) {  // Each column gets 1.5°
    colIndex = angle / 1.5;
  }

  if (colIndex < 0 || colIndex >= totalCols) {
    strip.clear();
    strip.show();
    return;
  }

  int charIndex = colIndex / (charWidth + spacing);
  int colInChar = colIndex % (charWidth + spacing);

  strip.clear();

  if (colInChar < charWidth) {
    int fontIdx = getFontIndex(word[charIndex]);
    if (fontIdx < 0) return;

    uint16_t colBits = font[fontIdx][colInChar];

    for (int i = 0; i < 10; i++) {
      if (colBits & (1 << (9 - i))) {
        strip.setPixelColor(8 + i, strip.Color(255, 0, 0)); // Red
      } else {
        strip.setPixelColor(8 + i, 0);
      }
    }
  } else {
    // Spacing column: leave it blank
    strip.clear();
  }

  strip.show();
}