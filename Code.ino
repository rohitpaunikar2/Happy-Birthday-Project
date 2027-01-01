#include <LiquidCrystal.h>

LiquidCrystal lcd(2, 3, 4, 5, 6, 7);

const int buzzer = 8;
const int ledPins[3] = {10, 11, 12};

byte cake[8] = {
  0b00100,
  0b00100,
  0b01110,
  0b01010,
  0b11111,
  0b10001,
  0b11111,
  0b00000
};

byte sparkle[8] = {
  0b00100,
  0b01110,
  0b11111,
  0b01110,
  0b00100,
  0b00000,
  0b00100,
  0b00000
};

#define NOTE_C4 262
#define NOTE_D4 294
#define NOTE_E4 330
#define NOTE_F4 349
#define NOTE_G4 392
#define NOTE_A4 440
#define NOTE_AS4 466
#define NOTE_C5 523

int melody[] = {
  NOTE_C4, NOTE_C4, NOTE_D4, NOTE_C4, NOTE_F4, NOTE_E4,
  NOTE_C4, NOTE_C4, NOTE_D4, NOTE_C4, NOTE_G4, NOTE_F4,
  NOTE_C4, NOTE_C4, NOTE_C5, NOTE_A4, NOTE_F4, NOTE_E4, NOTE_D4,
  NOTE_AS4, NOTE_AS4, NOTE_A4, NOTE_F4, NOTE_G4, NOTE_F4
};

int noteDurations[] = {
  8, 8, 4, 4, 4, 2,
  8, 8, 4, 4, 4, 2,
  8, 8, 4, 4, 4, 4, 2,
  8, 8, 4, 4, 4, 2
};

int hours = 23;
int minutes = 59;
int seconds = 50;

bool partyStarted = false;

void setup() {
  lcd.begin(16, 2);

  lcd.createChar(0, cake);
  lcd.createChar(1, sparkle);

  pinMode(buzzer, OUTPUT);

  for (int i = 0; i < 3; i++) {
    pinMode(ledPins[i], OUTPUT);
    digitalWrite(ledPins[i], LOW);
  }
  lcd.clear();
}

void loop() {

  if (!partyStarted) {

    lcd.setCursor(0, 0);
    lcd.print("COUNTDOWN:      ");

    lcd.setCursor(4, 1);

    if (hours < 10) 
    {lcd.print("0");
    lcd.print(hours);
    lcd.print(":");
}
    if (minutes < 10)
    { lcd.print("0");
    lcd.print(minutes);
    lcd.print(":");
}
    if (seconds < 10) {
    lcd.print("0");
    lcd.print(seconds);
}
    delay(1000);

    seconds++;

    if (seconds >= 60) {
      seconds = 0;
      minutes++;
    }

    if (minutes >= 60) {
      minutes = 0;
      hours++;
    }

    if (hours >= 24) {
      hours = 0;
    }

    if (hours == 0 && minutes == 0 && seconds == 0) {
      partyStarted = true;
      showBirthdayMessage();
    }
  }

  else {
    playBirthdayMelody();
    delay(1500);
  }
}

void showBirthdayMessage() {

  lcd.clear();

  lcd.setCursor(0, 0);
  lcd.write(byte(0));
  lcd.print("Happy Birthday");
  lcd.write(byte(0));

  lcd.setCursor(0, 1);
  lcd.write(byte(1));
  lcd.print("Embedded_ForLife");
  lcd.write(byte(1));
}

void playBirthdayMelody() {

  int totalNotes = sizeof(melody) / sizeof(melody[0]);

  for (int i = 0; i < totalNotes; i++) {

    int noteDuration = 1000 / noteDurations[i];
    int activeLed = ledPins[i % 3];

    digitalWrite(activeLed, HIGH);

    tone(buzzer, melody[i], noteDuration);
    int pauseBetweenNotes = noteDuration * 1.30;

    delay(pauseBetweenNotes);

    noTone(buzzer);
    digitalWrite(activeLed, LOW);
  }
}
