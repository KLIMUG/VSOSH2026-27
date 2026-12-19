#include <Servo>

#define a_step 12
#define a_dir 13
#define a_ms1 14
#define a_ms2 15
#define a_diag 27

#define b_step 16
#define b_dir 17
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

void setup(){
  Serial.begin(921600);
  uint8_t output_pins[9] = {a_step, a_dir, a_ms1, a_ms2, b_step, b_dir, b_ms1, b_ms2, led_red, elmt};
  uint8_t input_pins[8] = {a_diag, b_diag, limit_x1, limit_x2, limit_y1, limit_y2, port_a, sw_start};
  for (int i: output_pins) pinMode(i, OUTPUT);
  for (int i: input_pins) pinMode(i, INPUT);
  Servo srv_z;
  srv_z.attach(Z_srv_Z);
}

void loop(){

}