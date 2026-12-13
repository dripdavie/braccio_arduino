#include <Braccio.h>
#include <Servo.h>

// Init servos
Servo s_base;
Servo s_shoulder;
Servo s_elbow;
Servo s_wrist_rot;
Servo s_wrist_ver;
Servo s_gripper;

// Init each var holding values of degrees
int delay_b;
int base;
int shoulder;
int elbow;
int wrist_ver;
int wrist_rot;
int gripper;

// Default position which is vertical facing 90 degrees
struct default_pos {
  int delay_b = 20;
  int base = 25;
  int shoulder = 90;
  int elbow = 85;
  int wrist_ver = 90;
  int wrist_rot = 100;
  int gripper = 180;
};

default_pos def;

void Vertical() {
  base = 25;
  shoulder = 90;
  elbow = 85;
  wrist_ver = 90;
  wrist_rot = 100;
  gripper = 180;
  Braccio.ServoMovement(def.delay_b, def.base, def.shoulder, def.elbow, def.wrist_ver, def.wrist_rot, def.gripper);
}
void Execute() {
  Braccio.ServoMovement(delay_b, base, shoulder, elbow, wrist_ver, wrist_rot, gripper);
}

void PrepareForGrabFront() {
  base = 25;
  shoulder = 83;
  elbow = 0;
  wrist_ver = 0;
  wrist_rot = 100;
  gripper = 0;

  Execute();
}

void GrabFront() {
  PrepareForGrabFront();
  Grab();
  Vertical();
}

void Grab() {
  gripper = 180;
  Execute();
}

void Release() {
  gripper = 0;
  Execute();
}

void PutBack(int sponge_num) {
  base = 15;
  shoulder = 95 - 17 * sponge_num;
  elbow = 170 + sponge_num * 14;
  wrist_ver = 180;
  wrist_rot = 100;
  Execute();

  Release();
  Vertical();
}

void RotateToRight() {
  base = 120;
  Execute();
}

void PrepareForGrabRight() {
  RotateToRight();
  shoulder = 83;
  elbow = 0;
  wrist_ver = 0;
  wrist_rot = 100;
  gripper = 0;

  Execute();
}

void GrabRight() {
  PrepareForGrabRight();
  Grab();
  Vertical();
}

void RotateToLeft() {
  base = 120;
  Execute();
}

void PrepareForGrabLeft() {
  RotateToLeft();
  shoulder = 96;
  elbow = 175;
  wrist_ver = 170;
  wrist_rot = 100;
  gripper = 0;

  Execute();
}

void GrabLeft() {
  PrepareForGrabLeft();
  Grab();
  Vertical();
}

void setup() {
  Braccio.begin(-70);
  Vertical();
}

void loop() {
  GrabFront(); // Front is 90 degrees 
  PutBack(0);  // Back is 270 degrees

  GrabRight(); // Right is 0 degrees
  PutBack(1);

  GrabLeft(); // Left is 180 degrees
  PutBack(2);

  exit(0);
}
