#include <LiquidCrystal.h>

// LCD
const byte LCD_RS = 12;
const byte LCD_ENABLE = 11;
LiquidCrystal lcd(LCD_RS, LCD_ENABLE, 5, 4, 3, 2);

// Joystick
const byte JOY_X = A0;
const byte JOY_Y = A1;
const byte JOY_BTN = A2;
const int JOYSTICK_LOW = 350;
const int JOYSTICK_HIGH = 650;

// Sensor ultrassonico
const byte TRIG = 8;
const byte ECHO = 9;
const int MIN_DISTANCE_CM = 2;
const int MAX_DISTANCE_CM = 400;

const unsigned long MOVE_INTERVAL = 180;
const unsigned long RADAR_INTERVAL = 200;
const unsigned long BUTTON_DEBOUNCE = 250;
const unsigned long SCORE_MESSAGE_DURATION = 900;
const byte LCD_COLUMNS = 16;

// Personagens
byte playerChar[8] = {
  B00100,
  B01110,
  B10101,
  B00100,
  B01110,
  B01010,
  B01010,
  B00000
};

byte starChar[8] = {
  B00100,
  B10101,
  B01110,
  B11111,
  B01110,
  B10101,
  B00100,
  B00000
};

enum Mode {
  GAME_MODE,
  RADAR_MODE
};

Mode mode = GAME_MODE;

int playerX = 8;
int playerY = 1;
int starX;
int starY;
unsigned int score = 0;

bool lastButton = HIGH;
bool gameNeedsRedraw = true;
bool showingScore = false;

unsigned long lastMove = 0;
unsigned long lastRadar = 0;
unsigned long lastButtonTime = 0;
unsigned long scoreMessageStarted = 0;

void setup() {
  Serial.begin(9600);

  lcd.begin(LCD_COLUMNS, 2);
  lcd.createChar(0, playerChar);
  lcd.createChar(1, starChar);

  pinMode(JOY_BTN, INPUT_PULLUP);
  pinMode(TRIG, OUTPUT);
  pinMode(ECHO, INPUT);

  randomSeed(analogRead(A3));
  newStar();

  lcd.print("ULTIMATE CONSOLE");
  lcd.setCursor(0, 1);
  lcd.print("Iniciando...");
  delay(1500);

  lcd.clear();
  Serial.println("ULTIMATE CONSOLE");
  Serial.println("Joystick para jogar!");
}

void loop() {
  checkButton();

  if (mode == RADAR_MODE) {
    radar();
  } else {
    game();
  }
}

void checkButton() {
  bool button = digitalRead(JOY_BTN);
  unsigned long now = millis();

  if (button == LOW && lastButton == HIGH &&
      now - lastButtonTime >= BUTTON_DEBOUNCE) {
    if (mode == GAME_MODE) {
      mode = RADAR_MODE;
      Serial.println("Modo RADAR");
    } else {
      mode = GAME_MODE;
      gameNeedsRedraw = true;
      showingScore = false;
      Serial.println("Modo GAME");
    }

    lcd.clear();
    lastRadar = 0;
    lastButtonTime = now;
  }

  lastButton = button;
}

void newStar() {
  do {
    starX = random(0, LCD_COLUMNS);
    starY = random(0, 2);
  } while (starX == playerX && starY == playerY);
}

void game() {
  unsigned long now = millis();

  if (showingScore) {
    if (now - scoreMessageStarted < SCORE_MESSAGE_DURATION) {
      return;
    }
    showingScore = false;
    gameNeedsRedraw = true;
  }

  if (now - lastMove >= MOVE_INTERVAL) {
    int x = analogRead(JOY_X);
    int y = analogRead(JOY_Y);
    int nextX = playerX;
    int nextY = playerY;

    if (x < JOYSTICK_LOW && nextX > 0) {
      nextX--;
    } else if (x > JOYSTICK_HIGH && nextX < LCD_COLUMNS - 1) {
      nextX++;
    }

    if (y < JOYSTICK_LOW) {
      nextY = 0;
    } else if (y > JOYSTICK_HIGH) {
      nextY = 1;
    }

    if (nextX != playerX || nextY != playerY) {
      playerX = nextX;
      playerY = nextY;
      gameNeedsRedraw = true;
    }

    lastMove = now;
  }

  if (playerX == starX && playerY == starY) {
    score++;
    Serial.print("PONTOS: ");
    Serial.println(score);

    newStar();
    showScore();
    return;
  }

  if (gameNeedsRedraw) {
    drawGame();
    gameNeedsRedraw = false;
  }
}

void showScore() {
  lcd.setCursor(0, 0);
  lcd.print("Pontos: ");
  lcd.print(score);
  clearLine(1);
  lcd.setCursor(0, 1);
  lcd.print("Continue o jogo");

  showingScore = true;
  scoreMessageStarted = millis();
}

void drawGame() {
  for (int row = 0; row < 2; row++) {
    lcd.setCursor(0, row);

    for (int col = 0; col < LCD_COLUMNS; col++) {
      if (col == playerX && row == playerY) {
        lcd.write(byte(0));
      } else if (col == starX && row == starY) {
        lcd.write(byte(1));
      } else {
        lcd.print(" ");
      }
    }
  }
}

void radar() {
  unsigned long now = millis();
  if (now - lastRadar < RADAR_INTERVAL) {
    return;
  }
  lastRadar = now;

  digitalWrite(TRIG, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG, LOW);

  unsigned long duration = pulseIn(ECHO, HIGH, 25000UL);

  lcd.setCursor(0, 0);
  lcd.print("RADAR           ");
  lcd.setCursor(0, 1);

  if (duration == 0) {
    lcd.print("Sem leitura     ");
    Serial.println("Sem leitura do sensor");
    return;
  }

  int distance = (int)(duration * 343UL / 20000UL);
  if (distance < MIN_DISTANCE_CM || distance > MAX_DISTANCE_CM) {
    lcd.print("Fora de alcance ");
    Serial.print("Fora de alcance: ");
    Serial.print(distance);
    Serial.println(" cm");
    return;
  }

  lcd.print("Dist: ");
  lcd.print(distance);
  lcd.print(" cm    ");

  Serial.print("Distancia: ");
  Serial.print(distance);
  Serial.println(" cm");
}

void clearLine(byte row) {
  lcd.setCursor(0, row);
  for (byte column = 0; column < LCD_COLUMNS; column++) {
    lcd.print(' ');
  }
}
