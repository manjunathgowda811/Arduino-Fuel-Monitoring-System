#include <LiquidCrystal_I2C.h>

volatile int flow_frequency;
float vol = 0.0, l_minute;
unsigned char flowsensor = 2;
unsigned long currentTime, cloopTime;

LiquidCrystal_I2C lcd(0x27, 16, 2);

void flow() {
  flow_frequency++;
}

void setup() {
  pinMode(flowsensor, INPUT);
  digitalWrite(flowsensor, HIGH);

  Serial.begin(9600);
  
  lcd.init();
  lcd.backlight();
  lcd.begin(16, 2);

  attachInterrupt(digitalPinToInterrupt(flowsensor), flow, RISING);

  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Fuel Monitoring");
  lcd.setCursor(0, 1);
  lcd.print(" MCA NMIT ");

  delay(2000);
  lcd.clear();

  currentTime = millis();
  cloopTime = currentTime;
}

void loop() {
  currentTime = millis();

  if (currentTime >= (cloopTime + 1000)) {
    cloopTime = currentTime;

    if (flow_frequency != 0) {
      l_minute = (flow_frequency / 7.5);

      lcd.clear();
      lcd.setCursor(0, 0);
      lcd.print("Rate: ");
      lcd.print(l_minute);
      lcd.print(" L/M");

      l_minute = l_minute / 60;
      vol = vol + l_minute;

      lcd.setCursor(0, 1);
      lcd.print("Vol: ");
      lcd.print(vol);
      lcd.print(" L");

      Serial.print("Flow Rate: ");
      Serial.print(l_minute);
      Serial.println(" L/Sec");

      flow_frequency = 0;
    } else {
      Serial.println("Flow rate = 0");
      lcd.clear();
      lcd.setCursor(0, 0);
      lcd.print("Rate: 0 L/M");
      lcd.setCursor(0, 1);
      lcd.print("Vol: ");
      lcd.print(vol);
      lcd.print(" L");
    }
  }
}
