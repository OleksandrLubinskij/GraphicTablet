#include <Arduino.h>
#include <LedControl.h>

#define VR_X A0
#define VR_Y A1
#define SW 7

#define DATA 2 
#define LOAD 3
#define CLK 4

#define BTN1 8
#define BTN2 9
#define BTN3 10

const unsigned long debounceTime = 30;

struct Button {
  int pin;
  int lastReading;
  int stableState;
  unsigned long lastChange;
  bool flag;
};

enum Mode {
    MODE_DRAW,
    MODE_ERASE
};

Mode currentMode = MODE_DRAW;

Button drawModeBtn = {BTN1, HIGH, HIGH, 0, false};
Button eraseModeBtn   = {BTN2, HIGH, HIGH, 0, false};
Button fullEraseBtn   = {BTN3, HIGH, HIGH, 0, false};
Button actionBtn    = {SW,   HIGH, HIGH, 0, false};

const int fieldDimension = 8;
bool canvas[fieldDimension][fieldDimension] = {false};
int cursorX = 0;
int cursorY = 0;

LedControl lc = LedControl(DATA, CLK, LOAD, 1);
void debounceFunc(Button &btn);

void setup() {
    pinMode(VR_X, INPUT);
    pinMode(VR_Y, INPUT);
    pinMode(SW, INPUT_PULLUP);

    pinMode(BTN1, INPUT_PULLUP);
    pinMode(BTN2, INPUT_PULLUP);
    pinMode(BTN3, INPUT_PULLUP);

    lc.shutdown(0, false);
    lc.setIntensity(0, 8);
    lc.clearDisplay(0);
}

void loop() {
    debounceFunc(drawModeBtn);
    debounceFunc(eraseModeBtn);
    debounceFunc(fullEraseBtn);
    debounceFunc(actionBtn);

    if (drawModeBtn.flag) {
        drawModeBtn.flag = false;
        currentMode = MODE_DRAW;
    }

    if (eraseModeBtn.flag) {
        eraseModeBtn.flag = false;
        currentMode = MODE_ERASE;
    }

    if (fullEraseBtn.flag) {
        fullEraseBtn.flag = false;
    }

    if (actionBtn.flag) {
        actionBtn.flag = false;
        if (currentMode == MODE_DRAW) {

        } else if (currentMode == MODE_ERASE) {

        }
    }
}

void debounceFunc(Button &btn) {
  int reading = digitalRead(btn.pin);
  if (reading != btn.lastReading) {
    btn.lastChange = millis();
  }
  if (millis() - btn.lastChange >= debounceTime) {
    if (reading != btn.stableState) {
      btn.stableState = reading;
      if (btn.stableState == LOW) {
        btn.flag = true;
      }
    }
  }
  btn.lastReading = reading;
}