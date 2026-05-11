#include "Adafruit_Keypad.h"
#include <U8glib.h>
#include "RTClib.h"  //Libraries for the keypad, oled display and rtc (real time clock) module.

U8GLIB_SSD1306_128X64 u8g(U8G_I2C_OPT_NONE);
RTC_DS3231 rtc;
//Preparing variables
unsigned long lastTick = 0;
int hour = 0;
int minute = 0;
int second = 0;
int alarmhour = 0;
int alarmminute = 0;
int alh1 = 0;
int alh2 = 0;
int alm1 = 0;
int alm2 = 0;
int alarmtime = 0;
int alarmI = 0;

char currentMode = 'A';  //Chooses page 1 automatically

int buzzerPin = 7;  //Signal to the buzzer

const byte ROWS = 4;  // rows
const byte COLS = 4;  // columns
//define the symbols on the buttons of the keypads
char keys[ROWS][COLS] = {
  { '1', '2', '3', 'A' },
  { '4', '5', '6', 'B' },
  { '7', '8', '9', 'C' },
  { '*', '0', '#', 'D' }
};
byte rowPins[ROWS] = { 5, 4, 3, 2 };    //connect to the row pinouts of the keypad
byte colPins[COLS] = { 11, 10, 9, 8 };  //connect to the column pinouts of the keypad

//initialize an instance of class NewKeypad
Adafruit_Keypad customKeypad = Adafruit_Keypad(makeKeymap(keys), rowPins, colPins, ROWS, COLS);

void setup() {
  Serial.begin(9600);
  customKeypad.begin();  //Starts the keypad
  pinMode(buzzerPin, OUTPUT);
  rtc.begin();  //Starts the rtc module
  rtc.adjust(DateTime(F(__DATE__), F(__TIME__)));
}

void loop() {
  // put your main code here, to run repeatedly:
  DateTime now = rtc.now();
  alarm();

  char key = getKey();  //Last button pressed
  if (key != '\0') {
    currentMode = key;
  }
  hour = now.hour();  //These are for the alarm
  minute = now.minute();

  switch (currentMode) {
    case 'A':  //Goes into page 1
      // code to run if variable == 'A'
      Serial.print(now.hour());
      Serial.print(":");
      Serial.print(now.minute());
      Serial.print(":");
      Serial.println(now.second());  //Prints the time in the serial monitor

      char buffer[9];
      sprintf(buffer, "%02d:%02d:%02d", now.hour(), now.minute(), now.second());  //Makes the time have zeros before the number if the time is 08 for example
      menu("TID", String(buffer), "");
      break;
    case 'B':  //Goes into page 2
      // code to run if variable == 'B'
      menu("Set alarm", String(alarmhour) + ":" + String(alarmminute), "");  //Writes alarm time on the screen
      alarmI = 0;

      while (alarmI < 4) {  //This is to exit the loop automatically when you have chosen 4 numbers/ clicked 4 times.

        char key = getKey();

        if (key != '\0') {
          if (alarmI == 0) {
            alh1 = key - '0';
          }
          if (alarmI == 1) {
            alh2 = key - '0';
            alarmhour = alh1 * 10 + alh2;
          }
          if (alarmI == 2) {
            alm1 = key - '0';
          }
          if (alarmI == 3) {
            alm2 = key - '0';
            alarmminute = alm1 * 10 + alm2;
            currentMode = 'C';
          }
          alarmI++;
        }
        char buffer[6];
        sprintf(buffer, "%02d:%02d", alarmhour, alarmminute);

        menu("Set alarm", String(buffer), "");  //Writes "Set alarm" and the time you have set on the oled
      }

      break;
    case 'C':  //Goes into page 3
      // code to run if variable == 'C'
      sprintf(buffer, "%02d:%02d", alarmhour, alarmminute);
      menu("Current alarm:", String(buffer), "");  //Writes the alarm time on the screen

      break;
    default:
      // code to run if variable doesn't match any case
      break;
  }
}

char getKey() {
  customKeypad.tick();

  while (customKeypad.available()) {  //Buzzer buzzes if the keypad is pressed
    keypadEvent e = customKeypad.read();

    if (e.bit.EVENT == KEY_JUST_PRESSED) {
      tone(buzzerPin, 3000, 100);
      return (char)e.bit.KEY;
    }
  }

  return '\0';  // or you could use NULL if you prefer
}

void menu(String k, String currenttime, String l) {  //The loop for the oled display
  u8g.setFont(u8g_font_unifont);

  u8g.firstPage();  //funktion to write the texts on the oled
  do {

    u8g.drawStr(0, 10, k.c_str());
    u8g.drawStr(0, 40, currenttime.c_str());
    u8g.drawStr(0, 60, l.c_str());

  } while (u8g.nextPage());
}


void alarm() {                                       //Loop for the alarm
  if (alarmhour == hour && alarmminute == minute) {  //if the set alarm time is the same as the actual time, the alarm starts.
    tone(buzzerPin, 3000, 100);
  }
}