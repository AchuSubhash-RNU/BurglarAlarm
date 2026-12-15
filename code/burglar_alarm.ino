const int PIR = 2, LED = 7, BUZZER = 8;

enum State { DISARMED, ARMED, ALARM };
State state = DISARMED;
char buffer[16];
byte length = 0;
unsigned long lastReport = 0, lastSiren = 0;
bool high = false;

void setup() {
  pinMode(PIR, INPUT);
  pinMode(LED, OUTPUT);
  pinMode(BUZZER, OUTPUT);
  Serial.begin(9600);
  Serial.println("READY");
}

void loop() {
  readCommands();
  if (state == ARMED && digitalRead(PIR) == HIGH) {
    state = ALARM;
    report();
  }
  if (state == ALARM) siren();
  if (millis() - lastReport >= 1000) report();
}

void report() {
  lastReport = millis();
  Serial.print("STATE:");
  Serial.println(state == ALARM ? "ALARM" : state == ARMED ? "ARMED" : "DISARMED");
  Serial.print("MOTION:");
  Serial.println(digitalRead(PIR));
}

// Two-tone siren and blinking LED, without delay()
void siren() {
  if (millis() - lastSiren >= 300) {
    lastSiren = millis();
    high = !high;
    digitalWrite(LED, high);
    tone(BUZZER, high ? 1200 : 700);
  }
}

void stopSiren() {
  noTone(BUZZER);
  digitalWrite(LED, LOW);
}

void readCommands() {
  while (Serial.available() > 0) {
    char c = Serial.read();
    if (c == '\n') {
      buffer[length] = '\0';
      handle(buffer);
      length = 0;
    } else if (c != '\r' && length < sizeof(buffer) - 1) {
      buffer[length++] = c;
    }
  }
}

void handle(const char *command) {
  if (strcmp(command, "ARM") == 0) {
    if (state == DISARMED) state = ARMED;
  } else if (strcmp(command, "DISARM") == 0) {
    state = DISARMED;
    stopSiren();
  } else if (strcmp(command, "TEST") == 0) {
    tone(BUZZER, 1000, 300);
  } else {
    Serial.println("ERR UNKNOWN_COMMAND");
    return;
  }
  Serial.print("OK ");
  Serial.println(command);
  report();
}
