
#include <Arduino.h>
#include <TFT_eSPI.h>

TFT_eSPI    tft    = TFT_eSPI();
TFT_eSprite canvas = TFT_eSprite(&tft);

#define SCREEN_W 135
#define SCREEN_H 240

// ── Words ────────────────────────────────────────
const char WORD_A[] = "REALITY";   // 7 letters
const char WORD_B[] = "FANTASY";
#define WORD_LEN 7

// ── Letter state ─────────────────────────────────
char cur[WORD_LEN];
char tgt[WORD_LEN];
bool locked[WORD_LEN];
int  stepTimer[WORD_LEN];
int  stepDelay[WORD_LEN];

// ── Phase ────────────────────────────────────────
enum Phase { SHOW_A, EVOLVING_TO_B, SHOW_B, EVOLVING_TO_A };
Phase phase     = SHOW_A;
int   holdTimer = 0;
int   generation = 0;

// ── Safe A-Z walk ────────────────────────────────
// Returns the char one step from 'from' toward 'to',
// wrapping correctly within A(65)–Z(90).
char walkStep(char from, char to) {
  if (from == to) return from;
  // Work in 0-25 space
  int f = from - 'A';
  int t = to   - 'A';
  int fwd = (t - f + 26) % 26;   // steps going +
  int bwd = (f - t + 26) % 26;   // steps going -
  int dir = (fwd <= bwd) ? 1 : -1;
  int next = (f + dir + 26) % 26; // always stays 0-25
  return (char)('A' + next);
}

// ── Init letters ─────────────────────────────────
void initLetters(const char* from, const char* to) {
  for (int i = 0; i < WORD_LEN; i++) {
    cur[i]       = from[i];
    tgt[i]       = to[i];
    locked[i]    = (from[i] == to[i]);
    stepDelay[i] = 6 + i * 3;   // stagger: each letter a bit slower
    stepTimer[i] = i * 10;      // stagger: each letter starts later
  }
  generation = 0;
}

// ── Evolve one frame ──────────────────────────────
void stepEvolution() {
  bool anyActive = false;

  for (int i = 0; i < WORD_LEN; i++) {
    if (locked[i]) continue;
    anyActive = true;

    if (stepTimer[i] > 0) { stepTimer[i]--; continue; }
    stepTimer[i] = stepDelay[i];

    char next = walkStep(cur[i], tgt[i]);
    cur[i] = next;
    if (cur[i] == tgt[i]) locked[i] = true;
  }

  generation++;

  if (!anyActive) {
    // All done — hold then reverse
    holdTimer = 120;
    phase = (phase == EVOLVING_TO_B) ? SHOW_B : SHOW_A;
  }
}

// ── Draw ─────────────────────────────────────────
void drawFrame() {
  canvas.fillSprite(TFT_WHITE);

  // Generation number — top center
  canvas.setTextFont(2);
  canvas.setTextColor(TFT_BLACK, TFT_WHITE);
  char buf[10];
  sprintf(buf, "%d", generation);
  int tw = canvas.textWidth(buf);
  canvas.setCursor((SCREEN_W - tw) / 2, 16);
  canvas.print(buf);

  // Word — centered
  const int STEP   = 17;
  const int STARTX = (SCREEN_W - WORD_LEN * STEP) / 2;
  const int Y      = (SCREEN_H / 2) - 13;

  canvas.setTextFont(4);
  for (int i = 0; i < WORD_LEN; i++) {
    canvas.setTextColor(!locked[i] ? TFT_RED : TFT_BLACK, TFT_WHITE);
    char c[2] = { cur[i], '\0' };
    canvas.setCursor(STARTX + i * STEP, Y);
    canvas.print(c);
  }
}

// ── Setup ────────────────────────────────────────
void setup() {
  tft.init();
  tft.setRotation(2);
  tft.fillScreen(TFT_WHITE);

  canvas.createSprite(SCREEN_W, SCREEN_H);
  canvas.setSwapBytes(true);

  initLetters(WORD_A, WORD_B);
  phase     = SHOW_A;
  holdTimer = 120;
}

// ── Loop ─────────────────────────────────────────
void loop() {
  switch (phase) {

    case SHOW_A:
      if (--holdTimer <= 0) {
        initLetters(WORD_A, WORD_B);
        phase = EVOLVING_TO_B;
      }
      break;

    case EVOLVING_TO_B:
      stepEvolution();
      break;

    case SHOW_B:
      if (--holdTimer <= 0) {
        initLetters(WORD_B, WORD_A);
        phase = EVOLVING_TO_A;
      }
      break;

    case EVOLVING_TO_A:
      stepEvolution();
      break;
  }

  drawFrame();
  canvas.pushSprite(0, 0);
  delay(16);
}