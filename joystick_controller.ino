const int PIN_X     = A0;
const int PIN_Y     = A1;
const int PIN_BTN   = 2;
const int PIN_BUZZ  = 8;
const int PIN_RED   = 9;
const int PIN_GREEN = 10;
const int PIN_BLUE  = 11;

const int DEAD = 200;
int centerX = 512;
int centerY = 512;
int btnIdle = HIGH;

char lastDir = 0;
bool lastBtn = HIGH;

int melody[8];
int melodyLen = 0;
int melodyPos = 0;
unsigned long noteEnd = 0;
const int NOTE_MS = 90;

unsigned long greenOff = 0;
bool gameOverBlink = false;
unsigned long blinkNext = 0;
bool blinkState = false;

void play(const int *notes, int n) {
  for (int i = 0; i < n; i++) melody[i] = notes[i];
  melodyLen = n;
  melodyPos = 0;
  noteEnd = 0;
}

void setLeds(bool r, bool g, bool b) {
  digitalWrite(PIN_RED, r);
  digitalWrite(PIN_GREEN, g);
  digitalWrite(PIN_BLUE, b);
}

void handleEvent(char c) {
  if (c == 'f') {
    const int n[] = {1047};
    play(n, 1);
    setLeds(LOW, HIGH, LOW);
    greenOff = millis() + 150;
  } else if (c == 'r') {
    const int n[] = {880, 1175, 1568};
    play(n, 3);
    setLeds(HIGH, LOW, LOW);
  } else if (c == 'b') {
    const int n[] = {1568, 1175, 880};
    play(n, 3);
    setLeds(LOW, LOW, HIGH);
  } else if (c == 'g') {
    const int n[] = {1047, 1319, 1568};
    play(n, 3);
    setLeds(LOW, HIGH, LOW);
    greenOff = millis() + 400;
  } else if (c == 'o') {
    const int n[] = {523, 440, 349, 262};
    play(n, 4);
    gameOverBlink = true;
  } else if (c == 's') {
    const int n[] = {523, 659, 784};
    play(n, 3);
    gameOverBlink = false;
    setLeds(LOW, LOW, LOW);
  }
}

void setup() {
  pinMode(PIN_BTN, INPUT_PULLUP);
  pinMode(PIN_BUZZ, OUTPUT);
  digitalWrite(PIN_BUZZ, HIGH);
  pinMode(PIN_RED, OUTPUT);
  pinMode(PIN_GREEN, OUTPUT);
  pinMode(PIN_BLUE, OUTPUT);
  Serial.begin(9600);

  long sx = 0, sy = 0;
  for (int i = 0; i < 20; i++) {
    sx += analogRead(PIN_X);
    sy += analogRead(PIN_Y);
    delay(5);
  }
  centerX = sx / 20;
  centerY = sy / 20;
  btnIdle = digitalRead(PIN_BTN);
  lastBtn = btnIdle;

  setLeds(HIGH, HIGH, HIGH);
  delay(300);
  setLeds(LOW, LOW, LOW);
}

void loop() {
  unsigned long now = millis();

  int x = analogRead(PIN_X);
  int y = analogRead(PIN_Y);
  char dir = 0;
  if (y < centerY - DEAD)      dir = 'U';
  else if (y > centerY + DEAD) dir = 'D';
  else if (x < centerX - DEAD) dir = 'L';
  else if (x > centerX + DEAD) dir = 'R';
  if (dir != 0 && dir != lastDir) Serial.write(dir);
  lastDir = dir;

  bool btn = digitalRead(PIN_BTN);
  if (lastBtn == btnIdle && btn != btnIdle) Serial.write('E');
  lastBtn = btn;

  while (Serial.available() > 0) handleEvent(Serial.read());

  if (now >= noteEnd) {
    if (melodyPos < melodyLen) {
      tone(PIN_BUZZ, melody[melodyPos], NOTE_MS);
      noteEnd = now + NOTE_MS + 20;
      melodyPos++;
    } else if (melodyLen > 0) {
      noTone(PIN_BUZZ);
      digitalWrite(PIN_BUZZ, HIGH);
      melodyLen = 0;
    }
  }

  if (greenOff != 0 && now >= greenOff) {
    digitalWrite(PIN_GREEN, LOW);
    greenOff = 0;
  }

  if (gameOverBlink && now >= blinkNext) {
    blinkState = !blinkState;
    setLeds(blinkState, blinkState, blinkState);
    blinkNext = now + 250;
  }

  delay(10);
}
