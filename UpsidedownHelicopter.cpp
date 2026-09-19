//this is right
//use servo 3.0.6 for xiaos

#include <ESP32Servo.h>
#include <Bluepad32.h>

// Motor pins

// ///xiao
// const int LEFT_MOTOR_PIN = 8; //8
// const int RIGHT_MOTOR_PIN = 9; //9
// const int WEAPON_MOTOR_PIN = 44;

//nodeMCU
const int LEFT_MOTOR_PIN = 8; //8
const int RIGHT_MOTOR_PIN = 9; //9
const int WEAPON_MOTOR_PIN = 44;

// Speed settings
const int pwmMin = 1000;
const int pwmMax = 2000;
const int driveScaleMin = -100;
const int scaleMax = 100;
const int weaponScaleMin = 0;

Servo leftMotor;
Servo rightMotor;
Servo weaponMotor;

int weaponMotorSpeed = 0;

ControllerPtr myControllers[BP32_MAX_GAMEPADS];

// Controller input helpers
int getDriveForward(ControllerPtr ctl) {
  return map(-ctl->axisY(), -512, 512, driveScaleMin, scaleMax);  // Left stick Y
}

int getTurnAmount(ControllerPtr ctl) {
  return map(ctl->axisRX(), -512, 512, driveScaleMin, scaleMax);  // Right stick X
}

// int getWeaponPower(ControllerPtr ctl) {
//   return (map(-ctl->axisRY(), -512, 512, driveScaleMin, scaleMax) + 100) / 2;  // Right stick Y
// }

int getWeaponPower(ControllerPtr ctl) {
  if(ctl->a()) {
    weaponMotorSpeed = 0;
  }

  else if(ctl->b()) {
    weaponMotorSpeed = 80;
  }

  else if(ctl->y()) {
    weaponMotorSpeed = 90;
  }

  else if(ctl->x()) {
    weaponMotorSpeed = 100;
  }

  return weaponMotorSpeed;
}

void setMotorSpeeds(int forward, int turn, int weapon) {
  int leftSpeed = constrain(forward + turn, driveScaleMin, scaleMax);
  int rightSpeed = constrain(forward - turn, driveScaleMin, scaleMax);

  leftMotor.writeMicroseconds(map(leftSpeed, driveScaleMin, scaleMax, pwmMin, pwmMax));
  rightMotor.writeMicroseconds(map(rightSpeed, driveScaleMin, scaleMax, pwmMin, pwmMax));
  weaponMotor.writeMicroseconds(map(weapon, weaponScaleMin, scaleMax, pwmMin, pwmMax));
}

void onConnectedController(ControllerPtr ctl) {
  for (int i = 0; i < BP32_MAX_GAMEPADS; i++) {
    if (myControllers[i] == nullptr) {
      myControllers[i] = ctl;
      break;
    }
  }
  Serial.println("Controller connected");
}

void onDisconnectedController(ControllerPtr ctl) {
  for (int i = 0; i < BP32_MAX_GAMEPADS; i++) {
    if (myControllers[i] == ctl) {
      myControllers[i] = nullptr;
      break;
    }
  }
  
  leftMotor.writeMicroseconds(1500);
  rightMotor.writeMicroseconds(1500);
  weaponMotor.writeMicroseconds(1000);
  Serial.println("Controller disconnected");
}

void startMotors() {
  Serial.println("Starting motors...");
  leftMotor.writeMicroseconds(1500);
  rightMotor.writeMicroseconds(1500);
  weaponMotor.writeMicroseconds(1000);
  delay(2000); // Wait for ESCs to initialize
  Serial.println("Motors ready");
}

void setup() {
  Serial.begin(115200);

  leftMotor.attach(LEFT_MOTOR_PIN, 1000, 2000);
  rightMotor.attach(RIGHT_MOTOR_PIN, 1000, 2000);
   weaponMotor.attach(WEAPON_MOTOR_PIN, 1000, 2000);

  BP32.setup(&onConnectedController, &onDisconnectedController);
  BP32.forgetBluetoothKeys();

  startMotors();
}

void loop() {
  bool updated = BP32.update();

  if (updated) {
    for (auto ctl : myControllers) {
      if (ctl && ctl->isConnected()) {
        int forward = getDriveForward(ctl);
        int turn = getTurnAmount(ctl);
        int weapon = getWeaponPower(ctl);

        setMotorSpeeds(forward, turn, weapon);
      }
    }
  }

  // leftMotor.writeMicroseconds(1750);
  // rightMotor.writeMicroseconds(1750);
  // weaponMotor.writeMicroseconds(1250);
  delay(10);  // Give CPU a breather
}
