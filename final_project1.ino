#include <Servo.h>
#include <LiquidCrystal.h>

// --- LCD ---
LiquidCrystal lcd(9, 8, 5, 4, 3, 2);

// --- פינים ---
#define TEMP_PIN A0
#define NOISE_PIN A1
#define POT_PIN A2
#define BUTTON_PIN 13  // כפתור RGB
#define SERVO_PIN 6
#define LED_PIN 7
#define RED_PIN 10    // אדום RGB
#define GREEN_PIN 12  // ירוק RGB
#define BLUE_PIN 11   // כחול RGB
#define NOISE_THRESHOLD 800

Servo fanServo;
bool toggle = false;

int counter = 0;
unsigned long pressStart = 0;
bool buttonLastState = HIGH;
bool buttonHeld = false;

// משתנים עבור ה-RGB
int mode = 0;
unsigned long buttonPressTimeRGB = 0;
bool buttonStateRGB = true;
bool lastButtonStateRGB = true;

void setup() {
  Serial.begin(9600);

  // סרבו ונורת חום
  DDRD |= (1 << PD6) | (1 << PD7);
  fanServo.attach(SERVO_PIN);
  fanServo.write(0);

  // RGB
  pinMode(RED_PIN, OUTPUT);
  pinMode(GREEN_PIN, OUTPUT);
  pinMode(BLUE_PIN, OUTPUT);

  // כפתור RGB
  pinMode(BUTTON_PIN, INPUT_PULLUP);

  // LCD
  lcd.begin(16, 2);
  lcd.clear();
}

void loop() {
  // --- טמפרטורה ---
  int analogValue = analogRead(TEMP_PIN);
  float voltage = analogValue * (5.0 / 1023.0);
  float temperatureC = (voltage - 0.5) * 100.0;

  Serial.print("Temp: "); Serial.println(temperatureC);

  if (temperatureC > 28.0) {
    PORTD |= (1 << PD7);
    fanServo.write(toggle ? 180 : 0);
    toggle = !toggle;
    delay(100);
  } else {
    PORTD &= ~(1 << PD7);
    fanServo.write(0);
    toggle = false;
    delay(50);
  }

  // --- רעש ---
  int noiseValue = analogRead(NOISE_PIN);
  if (noiseValue > NOISE_THRESHOLD) {
    lcd.clear();
    lcd.setCursor(0, 0); lcd.print("LOUD NOISE");
    delay(1000);
    lcd.clear();
    lcd.setCursor(0, 0); lcd.print("CHECK THE ROOM!");
    delay(1000);
  } else {
    lcd.setCursor(0, 0); lcd.print("Room is quiet ");
    lcd.setCursor(0, 1); lcd.print("                ");
    delay(500);
  }

  // --- RGB עם דיבאונס יציב ---
  int reading = digitalRead(BUTTON_PIN);

  if (reading != lastButtonStateRGB) {
    delay(10);  // דיבאונס קצר
    if (reading != buttonStateRGB) {
      buttonStateRGB = reading;

      if (buttonStateRGB == LOW) {
        buttonPressTimeRGB = millis();
      } else if (buttonStateRGB == HIGH) {
        unsigned long pressDuration = millis() - buttonPressTimeRGB;
        if (pressDuration >= 3000) {
          mode = 0;
        } else {
          mode++;
          if (mode > 3) mode = 0;
        }
      }
    }
  }
  lastButtonStateRGB = reading;

  int potValue = analogRead(POT_PIN);
  int redVal = 0;
  int greenVal = 0;
  int blueVal = 0;

  if (mode == 1) { // לבן
    if (potValue <= 250) {
      redVal =255;
      greenVal =255;
      blueVal = 253;
    } else if (potValue <= 500) {
      redVal =255;
      greenVal =255;
      blueVal = 253;
    } else if (potValue <= 750) {
      redVal = 255;
      greenVal =255;
      blueVal = 254;
    } else {
      redVal = greenVal = blueVal = 255;
    }
  } 
  else if (mode == 2) { // צהוב
    if (potValue <= 250) {
      redVal = 255;
      greenVal = 255;
      blueVal = 252;
    } else if (potValue <= 500) {
      redVal = 255;
      greenVal = 255;
      blueVal = 180;
    } else if (potValue <= 750) {
      redVal = 255;
      greenVal = 255;
      blueVal = 100;
    } else {
      redVal = 255;
      greenVal = 255;
      blueVal = 20;
    }
  }
  else if (mode == 3) { // כחול
    if (potValue <= 250) {
      blueVal = 60;
    } else if (potValue <= 500) {
      blueVal = 120;
    } else if (potValue <= 750) {
      blueVal = 190;
    } else {
      blueVal = 255;
    }
  }

  analogWrite(RED_PIN, redVal);
  analogWrite(GREEN_PIN, greenVal);
  analogWrite(BLUE_PIN, blueVal);
}
