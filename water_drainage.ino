/*
  Smart Water Drainage System
  نظام تصريف المياه الذكي

  Arduino Nano + water level sensor + relay + pump

  يقرأ الحساس منسوب المياه في الحوض.
  لو المنسوب على فوق الحد، يشغّل المضخة لتصريف المياه إلى حوض التجميع.
  لو المنسوب نزل تحت الحد الأدنى، يوقف المضخة.

  Connections:
    Water level sensor  VCC -> 5V   GND -> GND   AO -> A0
    Relay module        VCC -> 5V   GND -> GND   IN -> D7
    Pump                battery + -> COM,  NO -> pump +,  pump - -> battery -
*/

const int levelPin = A0;
const int relayPin = 7;

// عدّل الرقمين دول بعد المعايرة
int startLevel = 700;   // المنسوب اللي يبدأ عنده التصريف
int stopLevel  = 400;   // المنسوب اللي يقف عنده

bool draining = false;

void setup() {
  pinMode(relayPin, OUTPUT);
  digitalWrite(relayPin, HIGH);   // الريلاي مقفول في البداية
  Serial.begin(9600);
}

void loop() {
  int level = analogRead(levelPin);

  Serial.print("level: ");
  Serial.println(level);

  if (!draining && level > startLevel) {
    digitalWrite(relayPin, LOW);    // شغّل المضخة
    draining = true;
    Serial.println("PUMP ON");
    delay(300);
  }
  else if (draining && level < stopLevel) {
    digitalWrite(relayPin, HIGH);   // أوقف المضخة
    draining = false;
    Serial.println("PUMP OFF");
    delay(300);
  }

  delay(500);
}
