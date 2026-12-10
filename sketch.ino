
#include <LiquidCrystal.h>

// LCD
LiquidCrystal lcd(12, 11, 5, 4, 3, 2);

// JOYSTICK
#define JOY_X A0
#define JOY_Y A1
#define JOY_BTN A2

// SENSOR ULTRASSONICO
#define TRIG 8
#define ECHO 9

// PERSONAGENS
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

int playerX = 8;
int playerY = 1;

int starX;
int starY;

int score = 0;

bool radarMode = false;
bool lastButton = HIGH;

unsigned long lastMove = 0;
unsigned long lastRadar = 0;
unsigned long lastButtonTime = 0;

void setup() {
  Serial.begin(9600);

  lcd.begin(16, 2);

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

  if (radarMode) {
    radar();
  } else {
    game();
  }
}

// TROCAR DE MODO
void checkButton() {
  bool button = digitalRead(JOY_BTN);

  if (button == LOW && lastButton == HIGH &&
      millis() - lastButtonTime > 250) {

    radarMode = !radarMode;
    lastButtonTime = millis();

    lcd.clear();

    if (radarMode) {
      lcd.print("MODO RADAR");
      Serial.println("Modo RADAR");
    } else {
      lcd.print("MODO GAME");
      Serial.println("Modo GAME");
    }

    delay(700);
    lcd.clear();
  }

  lastButton = button;
}

// CRIAR NOVA ESTRELA
void newStar() {
  starX = random(0, 16);
  starY = random(0, 2);
}

// JOGO
void game() {
  if (millis() - lastMove >= 180) {
    int x = analogRead(JOY_X);
    int y = analogRead(JOY_Y);

    if (x < 350 && playerX > 0) {
      playerX--;
    }

    if (x > 650 && playerX < 15) {
      playerX++;
    }

    if (y < 350) {
      playerY = 0;
    }

    if (y > 650) {
      playerY = 1;
    }

    lastMove = millis();
  }

  // PEGOU A ESTRELA
  if (playerX == starX && playerY == starY) {
    score++;

    Serial.print("PONTOS: ");
    Serial.println(score);

    newStar();
  }

  // DESENHAR TELA
  for (int row = 0; row < 2; row++) {
    lcd.setCursor(0, row);

    for (int col = 0; col < 16; col++) {
      if (col == playerX && row == playerY) {
        lcd.write(byte(0));
      }
      else if (col == starX && row == starY) {
        lcd.write(byte(1));
      }
      else {
        lcd.print(" ");
      }
    }
  }
}

// MODO RADAR
void radar() {
  if (millis() - lastRadar >= 200) {
    lastRadar = millis();

    digitalWrite(TRIG, LOW);
    delayMicroseconds(2);

    digitalWrite(TRIG, HIGH);
    delayMicroseconds(10);
    digitalWrite(TRIG, LOW);

    long duracao = pulseIn(ECHO, HIGH, 25000);

    int distancia = duracao * 0.0343 / 2;

    lcd.setCursor(0, 0);
    lcd.print("RADAR           ");

    lcd.setCursor(0, 1);

    if (duracao == 0) {
      lcd.print("Sem leitura     ");
    } else {
      lcd.print("Dist: ");
      lcd.print(distancia);
      lcd.print(" cm       ");
    }

    Serial.print("Distancia: ");
    Serial.print(distancia);
    Serial.println(" cm");
  }
}
