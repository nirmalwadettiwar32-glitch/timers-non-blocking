const int sensorPin = A0;
const int redLED = 9;
const int greenLED = 8;

const int threshold = 500;

unsigned long previousSensorTime = 0;
unsigned long previousLEDTime = 0;

const unsigned long sensorInterval = 500;
const unsigned long ledInterval = 200;

int lightValue = 0;
bool greenState = LOW;

void setup() {
  pinMode(redLED, OUTPUT);
  pinMode(greenLED, OUTPUT);

  Serial.begin(9600);
}

void loop() {

  unsigned long currentTime = millis();

  // Task 1: Read LDR every 500 ms
  if (currentTime - previousSensorTime >= sensorInterval) {

    previousSensorTime = currentTime;

    lightValue = analogRead(sensorPin);

    Serial.print("Light Value: ");
    Serial.println(lightValue);

    // Dark = Red LED ON
    if (lightValue > threshold) {
      digitalWrite(redLED, HIGH);
      Serial.println("DARK - LAMP ON");
    }
    else {
      digitalWrite(redLED, LOW);
      Serial.println("BRIGHT - LAMP OFF");
    }
  }

  // Task 2: Blink green LED every 200 ms
  if (currentTime - previousLEDTime >= ledInterval) {

    previousLEDTime = currentTime;

    greenState = !greenState;

    digitalWrite(greenLED, greenState);
  }
}
