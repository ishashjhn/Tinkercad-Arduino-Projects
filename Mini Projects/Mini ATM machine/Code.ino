#include <LiquidCrystal.h>
#include <Keypad.h>

LiquidCrystal lcd(7, 6, 5, 4, 3, 2);

// ---------------- KEYPAD ----------------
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

// ---------------- VARIABLES ----------------
String correctPIN = "1234";
String enteredPIN = "";

bool loggedIn = false;
bool secondPage = false;

int balance = 5000;
const int greenLED = 13;
const int redLED = 12;
const int buzzer = 11;
bool withdrawMode = false;
String withdrawAmount = "";
bool depositMode = false;
String depositAmount = "";
bool changePINMode = false;
String newPIN = "";
// ---------------- FUNCTIONS ----------------

void showMenu1()
{
  lcd.clear();
  lcd.print("1.Balance");
  lcd.setCursor(0,1);
  lcd.print("2.Withdraw");
}

void showMenu2()
{
  lcd.clear();
  lcd.print("3.Deposit");
  lcd.setCursor(0,1);
  lcd.print("4.Change PIN");
}

void showBalance()
{
  lcd.clear();
  lcd.print("Balance");
  lcd.setCursor(0,1);
  lcd.print("Rs.");
  lcd.print(balance);

  delay(3000);

  if(secondPage)
    showMenu2();
  else
    showMenu1();
}
void showWithdraw()
{
  withdrawMode = true;
  withdrawAmount = "";

  lcd.clear();
  lcd.print("Withdraw");
  lcd.setCursor(0,1);
  lcd.print("Amt:");
}
void showDeposit()
{
  depositMode = true;
  depositAmount = "";

  lcd.clear();
  lcd.print("Deposit");
  lcd.setCursor(0,1);
  lcd.print("Amt:");
}
void logout()
{
  loggedIn = false;
  secondPage = false;

  enteredPIN = "";
  
  successLED();      
  
  lcd.clear();
  lcd.print("Thank You");

  delay(2000);

  lcd.clear();
  lcd.print("Enter PIN");
  lcd.setCursor(0,1);
}
void showChangePIN()
{
  changePINMode = true;
  newPIN = "";

  lcd.clear();
  lcd.print("New PIN:");
  lcd.setCursor(0,1);
}
void successLED()
{
    digitalWrite(greenLED, HIGH);
    tone(buzzer, 1000);  
    delay(300);
     noTone(buzzer);
    digitalWrite(greenLED, LOW);
}
void errorLED()
{
    digitalWrite(redLED, HIGH);

    tone(buzzer, 400);
    delay(200);
    noTone(buzzer);

    delay(100);

    tone(buzzer, 400);
    delay(200);
    noTone(buzzer);

    digitalWrite(redLED, LOW);
}
// ---------------- SETUP ----------------

void setup()
{
  lcd.begin(16,2);
  pinMode(greenLED, OUTPUT);
  digitalWrite(greenLED, LOW);
  pinMode(redLED, OUTPUT);
  digitalWrite(redLED, LOW);
  pinMode(buzzer, OUTPUT);
  digitalWrite(buzzer, LOW);
  
  lcd.print("SMART ATM");
  lcd.setCursor(0,1);
  lcd.print("Welcome");

  delay(2000);

  lcd.clear();
  lcd.print("Enter PIN");
  lcd.setCursor(0,1);
}

// ---------------- LOOP ----------------

void loop()
{
  char key = keypad.getKey();
  if(withdrawMode)
{
  if(key)
  {
    if(key >= '0' && key <= '9')
    {
      withdrawAmount += key;
      lcd.print(key);
    }

    if(key == '#')
    {
      int amount = withdrawAmount.toInt();

      lcd.clear();

      if(amount > 0 && amount <= balance)
      {
        balance -= amount;
        successLED();      

        lcd.print("Success");
        lcd.setCursor(0,1);
        lcd.print("Bal Rs.");
        lcd.print(balance);
      }
      else
      {
        errorLED();
        lcd.print("Insufficient");
        lcd.setCursor(0,1);
        lcd.print("Balance");
      }

      delay(3000);

      withdrawMode = false;
      showMenu1();
    }

    if(key == '*')
    {
      withdrawMode = false;
      showMenu1();
    }
  }

  return;
}
  if(depositMode)
  {
      if(key)
      {
          if(key >= '0' && key <= '9')
          {
              depositAmount += key;
              lcd.print(key);
          }

          if(key == '#')
          {
              int amount = depositAmount.toInt();

              lcd.clear();

              if(amount > 0)
              {
                  balance += amount;
                  successLED();      

                  lcd.print("Deposited");
                  lcd.setCursor(0,1);
                  lcd.print("Bal Rs.");
                  lcd.print(balance);
              }
              else
              {
                errorLED();
                  lcd.print("Invalid");
                  lcd.setCursor(0,1);
                  lcd.print("Amount");
              }

              delay(3000);

              depositMode = false;
              showMenu2();
          }

          if(key == '*')
          {
              depositMode = false;
              showMenu2();
          }
      }

      return;
  }
if(changePINMode)
{
    if(key)
    {
        if(key >= '0' && key <= '9')
        {
            newPIN += key;
            lcd.print("*");
        }

        if(key == '#')
        {
            if(newPIN.length() == 4)
            {
                correctPIN = newPIN;
                successLED();      

                lcd.clear();
                lcd.print("PIN Updated");

                delay(2000);
            }
            else
            {
              errorLED();
                lcd.clear();
                lcd.print("PIN Must Be");
                lcd.setCursor(0,1);
                lcd.print("4 Digits");

                delay(2000);
            }

            changePINMode = false;
            showMenu2();
        }

        if(key == '*')
        {
            changePINMode = false;
            showMenu2();
        }
    }

    return;
}
  if(!loggedIn)
  {
    if(key)
    {
      if(key>='0' && key<='9')
      {
        lcd.print("*");
        enteredPIN += key;
      }

      if(enteredPIN.length()==4)
      {
        lcd.clear();

        if(enteredPIN==correctPIN)
        {
          lcd.print("LOGIN");
          lcd.setCursor(0,1);
          lcd.print("SUCCESS");

          delay(2000);

          loggedIn=true;
          successLED();     
          showMenu1();
        }
        else
        {
          lcd.print("WRONG PIN");
          errorLED();
          delay(2000);

          lcd.clear();
          lcd.print("Enter PIN");
          lcd.setCursor(0,1);
        }

        enteredPIN="";
      }
    }
  }
 else
{
    if(key=='1' && !secondPage)
    {
        showBalance();
    }

    else if(key=='2' && !secondPage)
    {
        showWithdraw();
    }
   else if(key=='3' && secondPage)
{
    showDeposit();
}
else if(key=='4' && secondPage)
{
    showChangePIN();
}
    else if(key=='A')
    {
        secondPage=true;
        showMenu2();
    }

    else if(key=='B')
    {
        secondPage=false;
        showMenu1();
    }
   else if(key=='D')
{
    logout();
}
}
}