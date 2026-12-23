#include <Servo.h>

Servo esc; 
int RIGHT_ENL = 8;
int RIGHT_ENR = 12;
int RIGHT_L_PWM = 10;
int RIGHT_R_PWM = 11;
int LEFT_ENL = 3;
int LEFT_ENR = 4;
int LEFT_L_PWM = 5;
int LEFT_R_PWM = 6;
char incomingByte; // for incoming serial data

int motor_speed = 255;

void forward() {
  analogWrite(RIGHT_R_PWM, motor_speed);
  analogWrite(RIGHT_L_PWM, 0);
  analogWrite(LEFT_R_PWM, 0);
  analogWrite(LEFT_L_PWM, motor_speed);
}

void backward() {
  analogWrite(RIGHT_R_PWM, 0);
  analogWrite(RIGHT_L_PWM, motor_speed);
  analogWrite(LEFT_R_PWM, motor_speed);
  analogWrite(LEFT_L_PWM, 0);
}

void right() {
  analogWrite(RIGHT_R_PWM, 0);
  analogWrite(RIGHT_L_PWM, motor_speed);
  analogWrite(LEFT_R_PWM, 0);
  analogWrite(LEFT_L_PWM, motor_speed);
}

void left() {
  analogWrite(RIGHT_R_PWM, motor_speed);
  analogWrite(RIGHT_L_PWM, 0);
  analogWrite(LEFT_R_PWM, motor_speed);
  analogWrite(LEFT_L_PWM, 0);
}

void stopo() {
  analogWrite(RIGHT_R_PWM, 0);
  analogWrite(RIGHT_L_PWM, 0);
  analogWrite(LEFT_R_PWM, 0);
  analogWrite(LEFT_L_PWM, 0);
}

void forward_left() {
  analogWrite(RIGHT_R_PWM, motor_speed);
  analogWrite(RIGHT_L_PWM, 0);
  analogWrite(LEFT_R_PWM, 0);
  analogWrite(LEFT_L_PWM, 0);
}

void forward_right() {
  analogWrite(RIGHT_R_PWM, 0);
  analogWrite(RIGHT_L_PWM, 0);
  analogWrite(LEFT_R_PWM, 0);
  analogWrite(LEFT_L_PWM, motor_speed);
}

void back_left() {
  analogWrite(RIGHT_R_PWM, 0);
  analogWrite(RIGHT_L_PWM, motor_speed);
  analogWrite(LEFT_R_PWM, 0);
  analogWrite(LEFT_L_PWM, 0);
}

void back_right() {
  analogWrite(RIGHT_R_PWM, 0);
  analogWrite(RIGHT_L_PWM, 0);
  analogWrite(LEFT_R_PWM, motor_speed);
  analogWrite(LEFT_L_PWM, 0);
}

void setup() {
  esc.attach(9, 1000, 2000);  // Attach the ESC signal pin to digital pin 9
  Serial.begin(9600);  // Initialize the serial communication

  esc.writeMicroseconds(0);

  pinMode(RIGHT_ENL, OUTPUT);
  pinMode(RIGHT_ENR, OUTPUT);
  pinMode(RIGHT_L_PWM, OUTPUT);
  pinMode(RIGHT_R_PWM, OUTPUT);
  pinMode(LEFT_ENL, OUTPUT);
  pinMode(LEFT_ENR, OUTPUT);
  pinMode(LEFT_L_PWM, OUTPUT);
  pinMode(LEFT_R_PWM, OUTPUT);

  digitalWrite(RIGHT_ENL, HIGH);
  digitalWrite(RIGHT_ENR, HIGH);
  digitalWrite(LEFT_ENL, HIGH);
  digitalWrite(LEFT_ENR, HIGH);

  esc.writeMicroseconds(0);
}

void loop() {
  if (Serial.available() > 0) {
    incomingByte = Serial.read();
  }
  
  switch (incomingByte) {
    case 'S':
      {
        stopo();
        incomingByte = '*';
        break;
      }
      
    case 'L':
      {
        left();
      incomingByte = '*';
      break;
      }
    case 'R':
    {
      right();
      incomingByte = '*';
      break;
    }
    case 'F':{
      forward();
      incomingByte = '*';
      break;
      }
    case 'B':{
      backward();
      incomingByte = '*';
      break;
      }
    case '1':{
      motor_speed = 20;
      incomingByte = '*';
      break;
    }
    case '2':{
      motor_speed = 40;
      incomingByte = '*';
      break;
    }
    case '3':{
      motor_speed = 60;
      incomingByte = '*';
      break;
    }
    case '4':
    {
      motor_speed = 80;
      incomingByte = '*';
      break;
    }
    case '5':{
      motor_speed = 100;
      incomingByte = '*';
      break;
    }
    case '6':
    {
      motor_speed = 120;
      incomingByte = '*';
      break;
      }
    case '7':{
      motor_speed = 140;
      incomingByte = '*';
      break;
    }
    case '8':{
      motor_speed = 160;
      incomingByte = '*';
      break;
    }
    case '9':{
      motor_speed = 200;
      incomingByte = '*';
      break;
      }
    case 'q':
    {
      motor_speed = 255;
      Serial.println("Speed full \n");
      incomingByte = '*';
      break;
      }
    case 'G':{
      forward_left();
      Serial.println("Speed full \n");
      incomingByte = '*';
      break;
    }
    case 'H':
    {
      back_left();
      Serial.println("Speed full \n");
      incomingByte = '*';
      break;
      }
    case 'J':
    {
      back_right();
      Serial.println("Speed full \n");
      incomingByte = '*';
      break;
    }
    case 'I':
     {
      forward_right();
      Serial.println("Speed full \n");
      incomingByte = '*';
      break;
      }
//    case 'W':
//      // Set ESC to full speed
//      esc.writeMicroseconds(1400);
//      delay(100);
//      esc.writeMicroseconds(1500);
//      delay(100);
//      esc.writeMicroseconds(1600);
      
      break;
    case 'U':{
      
      // Set ESC to half speed
//      esc.writeMicroseconds(1300);
//      delay(100);
//      esc.writeMicroseconds(1400);
//      delay(100);
      esc.writeMicroseconds(1500);
      delay(100);
      incomingByte = '*';
      break;
    }
    case 'u':
    {
      // Stop the ESC
      esc.writeMicroseconds(0);
      incomingByte = '*';
      break;
    }
  }
}
