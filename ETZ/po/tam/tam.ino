#include <Servo.h>

#define step_a 12
#define dir_a_pin 13
#define a_ms1 14
#define a_ms2 15
#define a_diag 27

#define step_b 16
#define dir_b_pin 17
#define b_ms1 18
#define b_ms2 19
#define b_diag 26

#define Z_srv_Z 11
#define elmt 4

#define limit_x1 8
#define limit_x2 7
#define limit_y1 6
#define limit_y2 5

#define port_a 28
#define port_b 20

#define led_red 9
#define sw_start 10

Servo srv_z;
bool have_checker = 0;

void take(){
  srv_z.write(5);
  delay(100);
  digitalWrite(elmt, 1);
  delay(500);
  srv_z.write(90);
  delay(50);
  have_checker = 1;
}

void put(uint lvl){
  uint8_t angle;
  switch (lvl) {
    case 0: angle = 5; break;
    case 1: angle = 10; break;
    case 2: angle = 15; break;
    case 3: angle = 20; break;
    case 4: angle = 25; break;
    default: angle = 30; break;
  }
  srv_z.write(angle);
  delay(300);
  digitalWrite(elmt, 0);
  srv_z.write(90);
  have_checker = 0;
}

void move(int x, int y){
  uint move_a = abs(x + y);
  uint move_b = abs(x - y);
  bool dir_a = (x + y) / move_a;
  bool dir_b = (x - y) / move_b;
  digitalWrite(dir_a_pin, dir_a);
  digitalWrite(dir_b_pin, dir_b);
  int err = move_a - move_b;
  for(int s = 0; s < move_a + move_b; s++){
    int er2 = 2 * err;
    if (er2 > -move_b and (er2 < move_a or move_a >= move_b)){
      err = err - move_b;
      digitalWrite(step_a, 1);
      delayMicroseconds(100);
      digitalWrite(step_a, 0);
    }
    else{
      err = err + move_a;
      digitalWrite(step_b, 1);
      delayMicroseconds(100);
      digitalWrite(step_b, 0);
    }
    delayMicroseconds(100);

    bool lx1 = !digitalRead(limit_x1);
    bool lx2 = !digitalRead(limit_x2);
    bool ly1 = !digitalRead(limit_y1);
    bool ly2 = !digitalRead(limit_y2);
    if (lx1 or lx2 or ly1 or ly2){
      break;
    }
  }
}

void setup(){
  Serial.begin(921600);
  uint8_t output_pins[10] = {step_a, dir_a_pin, a_ms1, a_ms2, step_b, dir_b_pin, b_ms1, b_ms2, led_red, elmt};
  uint8_t input_pins[3] = {a_diag, b_diag, port_a};
  uint8_t input_pullup_pins[5] = {limit_x1, limit_x2, limit_y1, limit_y2, sw_start};
  for (int i: output_pins) pinMode(i, OUTPUT);
  for (int i: input_pins) pinMode(i, INPUT);
  for (int i: input_pullup_pins) pinMode(i, INPUT_PULLUP);
  srv_z.attach(Z_srv_Z);
  srv_z.write(90);
}

void loop(){
}