#include <Arduino.h>
#include <LedControl.h>

#define VR_X A1
#define VR_Y A0
#define SW 7

#define DATA 2
#define LOAD 3
#define CLK 4

#define BTN1 8
#define BTN2 9
#define BTN3 10

#define rPin 12
#define gPin 13

const unsigned long debounceTime = 30;

struct Button
{
  int pin;
  int lastReading;
  int stableState;
  unsigned long lastChange;
  bool flag;
};

enum Mode
{
  MODE_DRAW,
  MODE_ERASE
};

Mode currentMode = MODE_DRAW;

Button drawModeBtn = {BTN1, HIGH, HIGH, 0, false};
Button eraseModeBtn = {BTN2, HIGH, HIGH, 0, false};
Button fullEraseBtn = {BTN3, HIGH, HIGH, 0, false};
Button actionBtn = {SW, HIGH, HIGH, 0, false};

const int fieldDimension = 8;
byte canvas[fieldDimension] = {0};
int cursorX = 0;
int cursorY = 0;

unsigned long lastMoveTime = 0;
const unsigned long moveInterval = 500;

unsigned long lastBlinkTime = 0;
const unsigned long blinkInterval = 250;
bool cursorBlinkState = false;

LedControl lc = LedControl(DATA, CLK, LOAD, 1);

void debounceFunc(Button &btn);
void handleJoystick();
void renderDisplay();

void setup()
{
  pinMode(VR_X, INPUT);
  pinMode(VR_Y, INPUT);
  pinMode(SW, INPUT_PULLUP);

  pinMode(BTN1, INPUT_PULLUP);
  pinMode(BTN2, INPUT_PULLUP);
  pinMode(BTN3, INPUT_PULLUP);

  pinMode(gPin, OUTPUT);
  pinMode(rPin, OUTPUT);

  lc.shutdown(0, false);
  lc.setIntensity(0, 8);
  lc.clearDisplay(0);
  digitalWrite(gPin, HIGH);
}

void loop()
{
  handleJoystick();
  renderDisplay();
  debounceFunc(drawModeBtn);
  debounceFunc(eraseModeBtn);
  debounceFunc(fullEraseBtn);
  debounceFunc(actionBtn);

  if (drawModeBtn.flag)
  {
    drawModeBtn.flag = false;
    currentMode = MODE_DRAW;
    digitalWrite(rPin, LOW);
    digitalWrite(gPin, HIGH);
  }

  if (eraseModeBtn.flag)
  {
    eraseModeBtn.flag = false;
    currentMode = MODE_ERASE;
    digitalWrite(gPin, LOW);
    digitalWrite(rPin, HIGH);
  }

  if (fullEraseBtn.flag)
  {
    fullEraseBtn.flag = false;
    memset(canvas, 0, sizeof(canvas));
  }

  if (actionBtn.flag)
  {
    actionBtn.flag = false;
    if (currentMode == MODE_DRAW)
    {
      bitSet(canvas[cursorY], cursorX);
    }
    else if (currentMode == MODE_ERASE)
    {
      bitClear(canvas[cursorY], cursorX);
    }
  }
}

void debounceFunc(Button &btn)
{
  int reading = digitalRead(btn.pin);
  if (reading != btn.lastReading)
  {
    btn.lastChange = millis();
  }
  if (millis() - btn.lastChange >= debounceTime)
  {
    if (reading != btn.stableState)
    {
      btn.stableState = reading;
      if (btn.stableState == LOW)
      {
        btn.flag = true;
      }
    }
  }
  btn.lastReading = reading;
}

void handleJoystick()
{
  if (millis() - lastMoveTime < moveInterval)
    return;

  int valX = analogRead(VR_X);
  int valY = analogRead(VR_Y);
  bool moved = false;

  // East
  if (valX >= 712)
  {
    cursorY = (cursorY - 1 + fieldDimension) % fieldDimension;
    moved = true;
  }
  // West
  else if (valX <= 312)
  {
    cursorY = (cursorY + 1) % fieldDimension;
    moved = true;
  }

  // South
  if (valY >= 712)
  {
    cursorX = (cursorX + 1) % fieldDimension;
    moved = true;
  }
  // North
  else if (valY <= 312)
  {
    cursorX = (cursorX - 1 + fieldDimension) % fieldDimension;

    moved = true;
  }

  if (moved)
  {
    lastMoveTime = millis();
  }
}

void renderDisplay()
{
  if (millis() - lastBlinkTime >= blinkInterval)
  {
    lastBlinkTime = millis();
    cursorBlinkState = !cursorBlinkState;
  }

  for (int row = 0; row < fieldDimension; row++)
  {
    byte rowData = canvas[row];

    if (row == cursorY && cursorBlinkState)
    {
      rowData ^= (1 << cursorX);
    }

    lc.setRow(0, row, rowData);
  }
}