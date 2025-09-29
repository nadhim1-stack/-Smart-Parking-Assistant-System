#include <LiquidCrystal_I2C.h>
#include <Servo.h>


#define LCD_ADDR 0x20   // Or 0x3F depending on your I2C module
LiquidCrystal_I2C lcd(LCD_ADDR, 16, 2);

Servo gateServo;


const int trigPin  = 6;   // Ultrasonic Trigger
const int echoPin  = 7;   // Ultrasonic Echo
const int redLED   = 8;   // Slot Occupied
const int greenLED = 9;   // Slot Free
const int servoPin = 10;  // Servo signal pin


int distanceCm = 0;
int threshold = 20;   // Distance in cm to detect car


int readDistanceCm() {
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);

  long duration = pulseIn(echoPin, HIGH, 30000UL);
  if (duration == 0) return 999; // out of range
  return (int)(duration * 0.034 / 2.0); // convert to cm
}

void setup() {
  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);
  pinMode(redLED, OUTPUT);
  pinMode(greenLED, OUTPUT);

  gateServo.attach(servoPin);
  gateServo.write(0);   // Start with gate closed

  lcd.init();
  lcd.backlight();
  lcd.setCursor(0,0);
  lcd.print("Parking System");
  delay(2000);
  lcd.clear();
}

void loop() {
  distanceCm = readDistanceCm();

  if (distanceCm < threshold) {
    // Car detected → Occupied
    digitalWrite(redLED, HIGH);
    digitalWrite(greenLED, LOW);
    gateServo.write(90);   // Open gate

    lcd.setCursor(0,0);
    lcd.print("Parking FULL   ");
    lcd.setCursor(0,1);
    lcd.print("Car Det: ");
    lcd.print(distanceCm);
    lcd.print("cm ");
  }
  else {
    // No car → Free
    digitalWrite(redLED, LOW);
    digitalWrite(greenLED, HIGH);
    gateServo.write(0);    // Close gate

    lcd.setCursor(0,0);
    lcd.print("Slot Available ");
    lcd.setCursor(0,1);
    lcd.print("Dist: ");
    lcd.print(distanceCm);
    lcd.print("cm ");
  }

  delay(300);
}
