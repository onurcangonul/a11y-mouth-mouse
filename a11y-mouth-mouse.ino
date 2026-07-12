#include "USB.h"
#include "USBHIDMouse.h"

USBHIDMouse Mouse;

// ---- Pin definitions ----
const int PIN_VRX = 1;
const int PIN_VRY = 2;
const int PIN_SW  = 4;

// ---- Joystick calibration ----
const int ADC_CENTER   = 2048;
const int DEAD_ZONE    = 250;   // Dead zone for normal cursor movement
const int SCROLL_ZONE  = 350;   // Slightly larger threshold to enter scroll mode (avoids accidental triggering)
const float MAX_SPEED  = 8.0;
const float SCROLL_SPEED = 1.0;

// ---- Button timing ----
const unsigned long DEBOUNCE_MS     = 30;
const unsigned long DOUBLE_CLICK_MS = 350;
const unsigned long HOLD_MS         = 500;

// ---- State variables ----
bool lastRawState = HIGH;
bool stableState  = HIGH;
unsigned long lastDebounceTime = 0;

unsigned long pressStartTime = 0;
unsigned long lastReleaseTime = 0;
bool waitingForSecondClick = false;
bool rightClickFired = false;
bool scrolling = false;

void setup() {
  Serial.begin(115200);
  pinMode(PIN_SW, INPUT_PULLUP);
  analogReadResolution(12);
  Mouse.begin();
  USB.begin();
  Serial.println("Mouth Mouse started.");
}

void loop() {
  handleButtonAndMovement();
  delay(10);
}

// ------------------------------------------------------------
void handleButtonAndMovement() {
  bool rawState = digitalRead(PIN_SW);

  if (rawState != lastRawState) lastDebounceTime = millis();
  lastRawState = rawState;

  bool stateChanged = false;
  if ((millis() - lastDebounceTime) > DEBOUNCE_MS) {
    if (rawState != stableState) {
      stableState = rawState;
      stateChanged = true;
    }
  }

  // ---- Button just pressed ----
  if (stateChanged && stableState == LOW) {
    pressStartTime = millis();
    rightClickFired = false;
    scrolling = false;
  }

  // ---- Button held down ----
  if (stableState == LOW) {
    int rawX = analogRead(PIN_VRX);
    int rawY = analogRead(PIN_VRY);
    int dx = rawX - ADC_CENTER;
    int dy = rawY - ADC_CENTER;

    bool movedEnough = (abs(dx) > SCROLL_ZONE || abs(dy) > SCROLL_ZONE);

    if (scrolling) {
      // ---- SCROLL MODE: convert movement into scroll wheel ----
      if (abs(dy) > DEAD_ZONE) {
        float normY = constrain((float)dy / (2048.0 - DEAD_ZONE), -1.0, 1.0);
        int wheelAmount = (int)(-normY * abs(normY) * SCROLL_SPEED); // push up = scroll up
        if (wheelAmount != 0) {
          Mouse.move(0, 0, wheelAmount);
        }
      }
    }
    else if (!rightClickFired) {
      if (movedEnough) {
        // ---- Movement detected -> ENTER SCROLL MODE ----
        scrolling = true;
        Serial.println("Scroll mode started");
      }
      else if ((millis() - pressStartTime) >= HOLD_MS) {
        // ---- No movement, hold time elapsed -> RIGHT CLICK ----
        Mouse.click(MOUSE_RIGHT);
        Serial.println("Right click");
        rightClickFired = true;
      }
    }
  }

  // ---- Button released ----
  if (stateChanged && stableState == HIGH) {
    if (scrolling) {
      Serial.println("Scroll mode ended");
      scrolling = false;
    }
    else if (!rightClickFired) {
      unsigned long pressDuration = millis() - pressStartTime;
      if (pressDuration < HOLD_MS) {
        if (waitingForSecondClick &&
            (millis() - lastReleaseTime) <= DOUBLE_CLICK_MS) {
          Mouse.click(MOUSE_LEFT);
          Mouse.click(MOUSE_LEFT);
          Serial.println("Double click");
          waitingForSecondClick = false;
        } else {
          waitingForSecondClick = true;
          lastReleaseTime = millis();
        }
      }
    }
  }

  // ---- Pending single click gets sent once the wait time is over ----
  if (waitingForSecondClick &&
      (millis() - lastReleaseTime) > DOUBLE_CLICK_MS) {
    Mouse.click(MOUSE_LEFT);
    Serial.println("Single click");
    waitingForSecondClick = false;
  }

  // ---- Normal cursor movement (only when button is NOT pressed and not scrolling) ----
  if (stableState == HIGH && !scrolling) {
    handleMovement();
  }
}

// ------------------------------------------------------------
void handleMovement() {
  int rawX = analogRead(PIN_VRX);
  int rawY = analogRead(PIN_VRY);
  int dx = rawX - ADC_CENTER;
  int dy = rawY - ADC_CENTER;

  if (abs(dx) < DEAD_ZONE) dx = 0;
  if (abs(dy) < DEAD_ZONE) dy = 0;
  if (dx == 0 && dy == 0) return;

  float normX = constrain((float)dx / (2048.0 - DEAD_ZONE), -1.0, 1.0);
  float normY = constrain((float)dy / (2048.0 - DEAD_ZONE), -1.0, 1.0);

  int moveX = (int)(normX * abs(normX) * MAX_SPEED);
  int moveY = (int)(normY * abs(normY) * MAX_SPEED);

  if (moveX != 0 || moveY != 0) {
    Mouse.move(moveX, moveY);
  }
}