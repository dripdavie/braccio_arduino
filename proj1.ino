#include <Braccio.h>
#include <Servo.h>

// Init servos
Servo base;
Servo shoulder;
Servo elbow;
Servo wrist_rot;
Servo wrist_ver;
Servo gripper;

// Init each var holding values of degrees
int delay_b;
int Vbase;
int Vshoulder;
int Velbow;
int Vwrist_ver;
int Vwrist_rot;
int Vgripper;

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
  Vbase = 25;
  Vshoulder = 90;
  Velbow = 85;
  Vwrist_ver = 90;
  Vwrist_rot = 100;
  Vgripper = 180;
  Braccio.ServoMovement(def.delay_b, def.base, def.shoulder, def.elbow, def.wrist_ver, def.wrist_rot, def.gripper);
}
void Execute() {
  Braccio.ServoMovement(delay_b, Vbase, Vshoulder, Velbow, Vwrist_ver, Vwrist_rot, Vgripper);
}

void PrepareForGrabFront() {
  Vbase = 25;
  Vshoulder = 83;
  Velbow = 0;
  Vwrist_ver = 0;
  Vwrist_rot = 100;
  Vgripper = 0;

  Execute();
}

void GrabFront() {
  PrepareForGrabFront();
  Grab();
  Vertical();
}

void Grab() {
  Vgripper = 180;
  Execute();
}

void Release() {
  Vgripper = 0;
  Execute();
}

void PutBack(int sponge_num) {
  Vbase = 15;
  Vshoulder = 95 - 17 * sponge_num;
  Velbow = 170 + sponge_num * 14;
  Vwrist_ver = 180;
  Vwrist_rot = 100;
  Execute();

  Release();
  Vertical();
}

void RotateToRight() {
  Vbase = 120;
  Execute();
}

void PrepareForGrabRight() {
  RotateToRight();
  Vshoulder = 83;
  Velbow = 0;
  Vwrist_ver = 0;
  Vwrist_rot = 100;
  Vgripper = 0;

  Execute();
}

void GrabRight() {
  PrepareForGrabRight();
  Grab();
  Vertical();
}

void RotateToLeft() {
  Vbase = 120;
  Execute();
}

void PrepareForGrabLeft() {
  RotateToLeft();
  Vshoulder = 96;
  Velbow = 175;
  Vwrist_ver = 170;
  Vwrist_rot = 100;
  Vgripper = 0;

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
