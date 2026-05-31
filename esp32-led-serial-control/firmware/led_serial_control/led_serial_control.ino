// ESP32_Serial_Controller.ino
// Listens for commands over USB Serial
const int LED_BUILTIN = 2; 
String inputString = "";
bool stringComplete = false;

void setup() {
  Serial.begin(115200);
  pinMode(LED_BUILTIN, OUTPUT);
  digitalWrite(LED_BUILTIN, LOW);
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
  
  if (cmd == "LED_ON") {
    digitalWrite(LED_BUILTIN, HIGH);
    Serial.println("OK:LED_ON");
  }
  else if (cmd == "LED_OFF") {
    digitalWrite(LED_BUILTIN, LOW);
    Serial.println("OK:LED_OFF");
  }
  else if (cmd == "STATUS") {
    int state = digitalRead(LED_BUILTIN);
    Serial.print("STATUS:");
    Serial.println(state == HIGH ? "ON" : "OFF");
  }
  else if (cmd == "BLINK") {
    for (int i = 0; i < 3; i++) {
      digitalWrite(LED_BUILTIN, HIGH);
      delay(200);
      digitalWrite(LED_BUILTIN, LOW);
      delay(200);
    }
    Serial.println("OK:BLINK_COMPLETE");
  }
  else {
    Serial.print("ERROR:UNKNOWN_CMD:");
    Serial.println(cmd);
  }
}