#include <LiquidCrystal.h>
#include <Keypad.h>
#include <Servo.h>

// LCD
LiquidCrystal lcd(7, 6, 5, 4, 3, 2);

// Servo
Servo lockServo;
const int servoPin = A5;

// LEDs & Buzzer
const int greenLED = 13;
const int redLED = 12;
const int buzzer = 11;

// Keypad
const byte ROWS = 4;
const byte COLS = 4;

char keys[ROWS][COLS] = {
  {'1','2','3','A'},
  {'4','5','6','B'},
  {'7','8','9','C'},
  {'*','0','#','D'}
};

byte rowPins[ROWS] = {8,9,10,A0};
byte colPins[COLS] = {A1,A2,A3,A4};

Keypad keypad = Keypad(makeKeymap(keys), rowPins, colPins, ROWS, COLS);

String correctPassword = "2580";
String enteredPassword = "";

int wrongAttempts = 0;
bool locked = false;

void setup() {

  lcd.begin(16,2);

  pinMode(greenLED, OUTPUT);
  pinMode(redLED, OUTPUT);
  pinMode(buzzer, OUTPUT);

  lockServo.attach(servoPin);
  lockServo.write(0);

  lcd.print("Enter Password");
  lcd.setCursor(0,1);
}

void loop() {

  if(locked){
    return;
  }

  char key = keypad.getKey();

  if(key){

    lcd.print("*");
    enteredPassword += key;

    if(enteredPassword.length()==4){

      lcd.clear();

      if(enteredPassword == correctPassword){

        wrongAttempts = 0;

        lcd.print("ACCESS");
        lcd.setCursor(0,1);
        lcd.print("GRANTED");

        digitalWrite(greenLED,HIGH);

        tone(buzzer,1000,300);

        lockServo.write(90);

        delay(5000);

        lockServo.write(0);

        digitalWrite(greenLED,LOW);

      }

      else{

        wrongAttempts++;

        lcd.print("WRONG");
        lcd.setCursor(0,1);
        lcd.print("PASSWORD");

        digitalWrite(redLED,HIGH);

        for(int i=0;i<3;i++){
          tone(buzzer,600);
          delay(200);
          noTone(buzzer);
          delay(200);
        }

        digitalWrite(redLED,LOW);

        if(wrongAttempts>=3){

          locked=true;

          for(int t=30;t>0;t--){

            lcd.clear();
            lcd.print("LOCKED");
            lcd.setCursor(0,1);
            lcd.print("Wait ");
            lcd.print(t);
            lcd.print(" sec");

            delay(1000);

          }

          wrongAttempts=0;
          locked=false;

        }

      }

      enteredPassword="";

      lcd.clear();
      lcd.print("Enter Password");
      lcd.setCursor(0,1);

    }

  }

}