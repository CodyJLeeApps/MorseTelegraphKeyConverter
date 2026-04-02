#include <Keyboard.h>
#include <Mouse.h>

// Board Setup / Settings
// LEDs
const int morseLedPin = LED_BUILTIN;
const int enterFireLedPin = 3;

// Pins
const int enterFireButtonPin = 2;
const int telegraphKeyPin = 5;

// Morse code user speed and debounce settings
const int dotLen = 200; // speed of the dot in milliseconds, this is dependent on the user
const int telegraphKeyDebounceDelay = 10;
const int enterFireButtonDebounceDelay = 20;

// state variables
int enterFireButtonState = LOW; // the default state of the enterFire button should be low, pulled high when the button is pressed
int lastEnterFireButtonState = LOW;

int telegraphKeyState = LOW; // the default state of the telegraph key output should be low, pulled high when the key is pressed
int lastTelegraphKeyState = LOW;

void setup() {
  // Set up the hardware (Pins, LEDs, etc)
  // LED setup
  pinMode(morseLedPin, OUTPUT);
  pinMode(enterFireLedPin, OUTPUT);

  // Pin setup
  pinMode(telegraphKeyPin, INPUT_PULLDOWN);
  pinMode(enterFireButtonPin, INPUT_PULLDOWN);
  
  // Start the processes
  Keyboard.begin();
  Mouse.begin();
}

void loop() {
  // Click the Enter Key on the keyboard when the external Enter / Fire button is clicked
  enterFireButtonState = digitalRead(enterFireButtonPin);
  if (enterFireButtonState == HIGH && lastEnterFireButtonState == LOW) { // enterFireButton pressed and / or held from the default state
    delay(enterFireButtonDebounceDelay); // simple debounce that might need to be updated later
    Serial.print("\nReturn key pressed\n");
    Keyboard.press(KEY_RETURN);
    lastEnterFireButtonState = HIGH;
  } else if(enterFireButtonState == LOW && lastEnterFireButtonState == HIGH) { // enterFireButton released from a pressed state
    delay(enterFireButtonDebounceDelay); // simple debounce that might need to be updated later
    Serial.print("\nReturn key released\n");
    Keyboard.releaseAll();
    lastEnterFireButtonState = LOW;
  }

  telegraphKeyState = digitalRead(telegraphKeyPin);
  // Starting / Idle State:
  // telegraphKeyState:     LOW, the key is not pressed
  // lastTelegraphKeyState: LOW, the key has not been pressed yet
  if(telegraphKeyState == LOW && lastTelegraphKeyState == LOW) {
    //Serial.print("Default key state\n");
  }
  // Pressing the key
  // telegraphKeyState:     HIGH, the key is now pressed when it was not previously
  // lastTelegraphKeyState: LOW, the key was previously not pressed
  else if(telegraphKeyState == HIGH && lastTelegraphKeyState == LOW) {
    delay(telegraphKeyDebounceDelay);
    Serial.print("Pressed when not previously pressed\n");
    Mouse.press(MOUSE_LEFT);
    lastTelegraphKeyState = HIGH;
  }
  // holding the key
  // telegraphKeyState:     HIGH, the key is pressed
  // lastTelegraphKeyState: HIGH, the key was previously already pressed
  else if(telegraphKeyState == HIGH && lastTelegraphKeyState == HIGH) {
    delay(telegraphKeyDebounceDelay);
    Serial.print("Pressed and held\n");
    // do nothing if the key is already pressed
    lastTelegraphKeyState = HIGH;
  }
  // releasing the key
  // telegraphKeyState:     LOW, the key is now NOT pressed when it was pressed previously
  // lastTelegraphKeyState: HIGH, the key was previously pressed
  else if(telegraphKeyState == LOW && lastTelegraphKeyState == HIGH) {
    delay(telegraphKeyDebounceDelay);
    Serial.print("Released\n");
    Mouse.release();
    lastTelegraphKeyState = LOW;
  }
  else { // ideally if the above states are set up properly we should never get to this state
    Serial.print("ERROR in the telegraphKey ans lastTelegraphKey state combination\n");
    Serial.print("telegraphKeyState: ");
    Serial.print(telegraphKeyState);
    Serial.print("\nlastTelegraphKeyState: ");
    Serial.print(lastTelegraphKeyState);
    Serial.print("\n");
  }

}
