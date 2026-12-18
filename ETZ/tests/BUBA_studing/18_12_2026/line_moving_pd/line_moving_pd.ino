int pr_err = 0;

void motors(int left, int right){
  left = constrain(left, -255, 255);
  right = constrain(right, -255, 255);
  
  if (left > 0) {
    analogWrite(15, 255 - left);
    analogWrite(14, 255);
  }
  else {
    analogWrite(14, 255 - abs(left));
    analogWrite(15, 255);
  }

  if (right > 0) {
    analogWrite(11, 255 - right);
    analogWrite(10, 255);
  }
  else {
    analogWrite(10, 255 - abs(right));
    analogWrite(11, 255);
  }
}

void stop(uint8_t a){
  analogWrite(15, a);
  analogWrite(14, a);
  analogWrite(11, a);
  analogWrite(10, a);
}

void setup() {
  Serial.begin(921600);
  delay(500);
}

void loop() {
  int speed = 250;
  float k = 0.8;
  float d = 0.6;
  int err = (analogRead(A1) - analogRead(A2)) * k;
  err = err - pr_err * d;
  pr_err = err;
  motors(speed + err, speed - err);

}
