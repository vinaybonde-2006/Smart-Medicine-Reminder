#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <RTClib.h>

// ======================
// LCD & RTC Objects
// ======================

LiquidCrystal_I2C lcd(0x27, 16, 2);
RTC_DS1307 rtc;

// ======================
// Pin Definitions
// ======================

const int RED_LED = 8;
const int GREEN_LED = 9;
const int BUZZER = 10;
const int BUTTON = 2;

// ======================
// Medicine Schedule
// ======================

struct Medicine {
  byte hour;
  byte minute;
  bool taken;
  const char* name;
};

Medicine medicines[3] = {
  {8, 0, false, "Morning"},
  {4, 0, false, "Afternoon"},
  {20, 30, false, "Night"}
};

// ======================
// Function Prototypes
// ======================

void showWelcomeScreen();

void setup() {

  pinMode(RED_LED, OUTPUT);
  pinMode(GREEN_LED, OUTPUT);
  pinMode(BUZZER, OUTPUT);
  pinMode(BUTTON, INPUT_PULLUP);

  digitalWrite(RED_LED, LOW);
  digitalWrite(GREEN_LED, LOW);

  lcd.init();
  lcd.backlight();

  if (!rtc.begin()) {
    lcd.clear();
    lcd.print("RTC ERROR");
    while (1);
  }

  showWelcomeScreen();

}

void loop() {

  DateTime now = rtc.now();

  // Reset everyday at midnight
  if(now.hour()==0 && now.minute()==0){

    for(int i=0;i<3;i++){

      medicines[i].taken=false;

    }

  }

  displayTime(now);

  checkMedicineAlarm(now);

  delay(1000);

}
void showWelcomeScreen() {

  lcd.clear();

  lcd.setCursor(0,0);
  lcd.print("SMART MEDICINE");

  lcd.setCursor(2,1);
  lcd.print("REMINDER");

  delay(2000);

  lcd.clear();

}
void displayTime(DateTime now) {

  int next = getNextMedicine(now);

  lcd.clear();

  lcd.setCursor(0,0);
  lcd.print("Time ");

  if(now.hour()<10) lcd.print("0");
  lcd.print(now.hour());

  lcd.print(":");

  if(now.minute()<10) lcd.print("0");
  lcd.print(now.minute());

  lcd.print(":");

  if(now.second()<10) lcd.print("0");
  lcd.print(now.second());

  lcd.setCursor(0,1);

  lcd.print("Next ");

  if(medicines[next].hour<10) lcd.print("0");
  lcd.print(medicines[next].hour);

  lcd.print(":");

  if(medicines[next].minute<10) lcd.print("0");
  lcd.print(medicines[next].minute);

}
int getNextMedicine(DateTime now) {

  int currentMinutes = now.hour() * 60 + now.minute();

  for (int i = 0; i < 3; i++) {

    int medMinutes = medicines[i].hour * 60 + medicines[i].minute;

    if (currentMinutes < medMinutes && !medicines[i].taken) {
      return i;
    }

  }

  // If today's medicines are finished,
  // show tomorrow's morning medicine
  return 0;

}
void medicineTakenScreen(int index) {

  lcd.clear();

  lcd.setCursor(0,0);
  lcd.print(medicines[index].name);

  lcd.setCursor(0,1);
  lcd.print("Medicine Taken");

  delay(2000);

  digitalWrite(GREEN_LED,LOW);

}
void triggerAlarm(int index){

  lcd.clear();

  lcd.setCursor(0,0);
  lcd.print("TAKE MEDICINE");

  lcd.setCursor(0,1);
  lcd.print(medicines[index].name);

  digitalWrite(RED_LED,HIGH);
  digitalWrite(GREEN_LED,LOW);

  tone(BUZZER,1000);

  while(true){

    if(digitalRead(BUTTON)==LOW){

      medicines[index].taken=true;

      noTone(BUZZER);

      digitalWrite(RED_LED,LOW);
      digitalWrite(GREEN_LED,HIGH);

      medicineTakenScreen(index);

      lcd.clear();

      break;

    }

    delay(50);

  }

}
void checkMedicineAlarm(DateTime now){

  for(int i=0;i<3;i++){

    if(now.hour()==medicines[i].hour &&
       now.minute()==medicines[i].minute &&
       !medicines[i].taken){

      triggerAlarm(i);

    }

  }

}
