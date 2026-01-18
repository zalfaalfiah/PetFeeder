#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <Servo.h>
#include <SoftwareSerial.h>

const int ledMerah = 7;
const int ledHijau = 2;
const int servoPin = 3;
const int buttonPin = 4;

Servo myServo;
LiquidCrystal_I2C lcd(0x27, 16, 2);
SoftwareSerial bt(10, 11); 

bool servoStatus = false;
bool buttonLast = HIGH;

void setup() {
  pinMode(ledMerah, OUTPUT);
  pinMode(ledHijau, OUTPUT);
  pinMode(buttonPin, INPUT_PULLUP);

  lcd.init();
  lcd.backlight();
  
  Serial.begin(9600); 
  bt.begin(9600);

  lcd.setCursor(0,0);
  lcd.print("Cek Servo...");
  
  myServo.attach(servoPin); 
  myServo.write(90);
  delay(1000);
  myServo.write(0);
  delay(1000);
  myServo.detach(); 

  standby();
  Serial.println("Sistem Siap.");
}

void loop() {
  bool tombol = digitalRead(buttonPin);
  if (tombol == LOW && buttonLast == HIGH) {
    servoStatus = !servoStatus;
    gerakkanServo(servoStatus); 
    Serial.println("Tombol Manual");
    delay(300);
  }
  buttonLast = tombol;

  if (bt.available() > 0) {
    char data = bt.read();
    Serial.print("Data: "); Serial.println(data); 

    if (data == '1') {
      servoStatus = true;
      gerakkanServo(true);
      bt.println("OK: Buka"); 
    }
    else if (data == '0') {
      servoStatus = false;
      gerakkanServo(false);
      bt.println("OK: Tutup");
    }
  }
}

void gerakkanServo(bool buka) {
  myServo.attach(servoPin); 
  
  if (buka) {
    myServo.write(90);
    digitalWrite(ledMerah, LOW);
    digitalWrite(ledHijau, HIGH);
    
    lcd.clear();
    lcd.setCursor(0, 0); lcd.print("Beri Makan");
    lcd.setCursor(0, 1); lcd.print("Servo Buka");
  } else {
    myServo.write(0);
    digitalWrite(ledMerah, HIGH);
    digitalWrite(ledHijau, LOW);
    
    lcd.clear();
    lcd.setCursor(0, 0); lcd.print("Standby");
    lcd.setCursor(0, 1); lcd.print("Servo Tutup");
  }

  delay(600); 
  myServo.detach(); 
}

void standby() {
  servoStatus = false;
  gerakkanServo(false);
}