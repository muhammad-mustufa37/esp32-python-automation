// ESP32_Serial_Controller.ino
// Listens for commands over USB Serial
#define TRIG_PIN 12
#define ECHO_PIN 14
String inputString = "";
bool stringComplete = false;

void setup() {
  Serial.begin(115200);
  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);
  Serial.println("READY");
}

void loop() {
  while (Serial.available()) {
    char inChar = (char)Serial.read();
    if (inChar == '\n') {
      stringComplete = true;
    } else {
      inputString += inChar;
    }
  }

  if (stringComplete) {
    processCommand(inputString);
    inputString = "";
    stringComplete = false;
  }
}

void processCommand(String cmd) {
  cmd.trim();

  if (cmd == "GET_DISTANCE") {
    // 1. Clear the trigger pin
    digitalWrite(TRIG_PIN, LOW);
    delayMicroseconds(2);

    // 2. Set the trigger pin HIGH for 10 microseconds
    digitalWrite(TRIG_PIN, HIGH);
    delayMicroseconds(10);
    digitalWrite(TRIG_PIN, LOW);

    // 3. Read the echo pin travel time in microseconds
    // Change to this (caps the wait time to 20ms):
    long duration = pulseIn(ECHO_PIN, HIGH, 20000);

    // 4. Calculate distance in centimeters
    float distance = duration * 0.0343 / 2;

    // 5. Package the data and transmit
    Serial.print("VALUE:DISTANCE:");
    Serial.println(distance);
  } else {
    Serial.print("ERROR:UNKNOWN_CMD:");
    Serial.println(cmd);
  }
}