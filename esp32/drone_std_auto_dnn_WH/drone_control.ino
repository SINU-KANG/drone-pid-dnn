#include <Wire.h>

const int MOTOR_A =23;
const int MOTOR_B =19;
const int MOTOR_C =18; 
const int MOTOR_D =26;
const int CHANNEL_A =0;
const int CHANNEL_B =1;
const int CHANNEL_C =2; 
const int CHANNEL_D =3;
const int MOTOR_FREQ =5000;
const int MOTOR_RESOLUTION =10;

void drone_setup() {

  Wire.begin();
  Wire.setClock(400000);

  Wire.beginTransmission(0x68);
  Wire.write(0x6b);
  Wire.write(0x0);
  Wire.endTransmission(true);
  
  ledcAttachPin(MOTOR_A, CHANNEL_A);
  ledcAttachPin(MOTOR_B, CHANNEL_B);
  ledcAttachPin(MOTOR_C, CHANNEL_C);
  ledcAttachPin(MOTOR_D, CHANNEL_D);

  ledcSetup(CHANNEL_A, MOTOR_FREQ, MOTOR_RESOLUTION);
  ledcSetup(CHANNEL_B, MOTOR_FREQ, MOTOR_RESOLUTION);
  ledcSetup(CHANNEL_C, MOTOR_FREQ, MOTOR_RESOLUTION);
  ledcSetup(CHANNEL_D, MOTOR_FREQ, MOTOR_RESOLUTION);

  ledcWrite(CHANNEL_A, 0);
  ledcWrite(CHANNEL_B, 0);
  ledcWrite(CHANNEL_C, 0);
  ledcWrite(CHANNEL_D, 0);
}

int throttle = 0;
double tAngleX = 0.0, tAngleY = 0.0, tAngleZ = 0.0;

void drone_loop() {
  Wire.beginTransmission(0x68);
  Wire.write(0x3B);
  Wire.endTransmission(false);
  Wire.requestFrom((uint16_t)0x68,(uint8_t)14,true);

  int16_t AcXH = Wire.read();  
  int16_t AcXL = Wire.read();
  int16_t AcYH = Wire.read();  
  int16_t AcYL = Wire.read();
  int16_t AcZH = Wire.read();  
  int16_t AcZL = Wire.read(); 
  int16_t TmpH = Wire.read();  
  int16_t TmpL = Wire.read();  
  int16_t GyXH = Wire.read();  
  int16_t GyXL = Wire.read();
  int16_t GyYH = Wire.read();  
  int16_t GyYL = Wire.read();
  int16_t GyZH = Wire.read();  
  int16_t GyZL = Wire.read();

  int16_t AcX = AcXH <<8 |AcXL;
  int16_t AcY = AcYH <<8 |AcYL;
  int16_t AcZ = AcZH <<8 |AcZL;
  int16_t GyX = GyXH <<8 |GyXL;
  int16_t GyY = GyYH <<8 |GyYL;
  int16_t GyZ = GyZH <<8 |GyZL;

  double AcXD = AcX/32768.0;
  double AcYD = AcY/32768.0;
  double AcZD = AcZ/32768.0;
  double GyXD = GyX/32768.0;
  double GyYD = GyY/32768.0;
  double GyZD = GyZ/32768.0;

   
  const int NUM_X = 6;
  const int NUM_Y = 3;
  double x[NUM_X] = {AcXD, AcYD, AcZD, GyXD, GyYD, GyZD};
  double y[NUM_Y] = {0,};
  
  dnn_predict(x, NUM_X, y, NUM_Y);

  double BalX = y[0];
  double BalY = y[1];
  double BalZ = y[2];

  if(throttle == 0) BalX = BalY = BalZ = 0.0;

  double speedA = throttle + BalX - BalY + BalZ;  
  double speedB = throttle - BalX - BalY - BalZ;  
  double speedC = throttle - BalX + BalY + BalZ;
  double speedD = throttle + BalX + BalY - BalZ;

  int iSpeedA = constrain((int)speedA, 0, 1000);
  int iSpeedB = constrain((int)speedB, 0, 1000);
  int iSpeedC = constrain((int)speedC, 0, 1000);
  int iSpeedD = constrain((int)speedD, 0, 1000);

  ledcWrite(CHANNEL_A, iSpeedA);
  ledcWrite(CHANNEL_B, iSpeedB);
  ledcWrite(CHANNEL_C, iSpeedC);
  ledcWrite(CHANNEL_D, iSpeedD);

}
