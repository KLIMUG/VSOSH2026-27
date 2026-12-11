void setup() {
  pinMode(15, OUTPUT);
  Serial.begin(921600);
}

void loop() {
  if (Serial.available()){
    int a = Serial.read() - '0';
    if (a == 0 || a == 1) {
      digitalWrite(15, a);
    }
  }
}

