int buttonPins[3] = { 33, 34, 35 };

bool buttonStates[3] = { LOW, LOW, LOW };

bool lastButtonStates[3] = { LOW, LOW, LOW };

int notes[3] = { 60, 64, 67 };

int ledPins[3] = { 32, 31, 30 };

int switchPin = 38;
bool switchState = LOW;

int octaveVal = 0;

void setup() {
  for (int i = 0; i < 3; i++) {
    pinMode(buttonPins[i], INPUT);
    pinMode(ledPins[i], OUTPUT);
  }

  pinMode(switchPin, INPUT);
}

void loop() {
  for (int i = 0; i < 3; i++) {
    lastButtonStates[i] = buttonStates[i];
  }
  
  for (int i = 0; i < 3; i++) {
    buttonStates[i] = digitalRead(buttonPins[i]);
  }

  switchState = digitalRead(switchPin);

  if (switchState == HIGH) {
    octaveVal = 12;
  }

  else {
    octaveVal = 0;
  }

  for (int i = 0; i < 3; i++) {
    if (lastButtonStates[i] == LOW and buttonStates[i] == HIGH) {
      usbMIDI.sendNoteOn(notes[i] + octaveVal, 127, 1);
      digitalWrite(ledPins[i], HIGH);
      delay(5);
    }

    if (lastButtonStates[i] == HIGH and buttonStates[i] == LOW) {
      usbMIDI.sendNoteOff(notes[i] + octaveVal, 0, 1);
      digitalWrite(ledPins[i], LOW);
      delay(5);
    }
  }
}