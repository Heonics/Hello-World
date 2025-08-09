#include <NewPing.h>
#include <QMC5883LCompass.h>

QMC5883LCompass compass;

int back_targetDistance = 10;//in cm from the back wall
int right_targetDistance = 10;//in cm from the back wall
float Kp = 2.0;
int last_speed = 0;
int dustbin_type = 0;//stores which dustbin to go, 1 = green, 2 = blue, 3 = red, 4 = grey

//Ultrasonic Sensors initialisation
#define MAX_DISTANCE 200
NewPing sonar_front(8, 8, MAX_DISTANCE);
NewPing sonar_back(9, 9, MAX_DISTANCE);
NewPing sonar_right(10, 10, MAX_DISTANCE);
NewPing sonar_left(11, 11, MAX_DISTANCE);

void setup() {
 Serial.begin(115200);

 //Motor Driver initialisation
 pinMode(IN1, OUTPUT);
 pinMode(IN2, OUTPUT);
 pinMode(IN3, OUTPUT);
 pinMode(IN4, OUTPUT);
 pinMode(ENA, OUTPUT);
 pinMode(ENB, OUTPUT);
 analogWrite(ENA, Motor_speedMax);
 analogWrite(ENB, Motor_speedMax);

//Magnetometer initialisation
compass.init();

//TOF Sensor initialisation

//ESP Communication initialisation

//2nd Arduino Communication Initialisation

}

void loop() {
	back_toOrigin();
	putThe_gripperHigh();
	alignTo_theTargetObject();
	wiggle_theGripper();
	putThe_gripperDown();
	marchTo_theTargetObject();
	grip_theTargetObject();
	march_back();
	orient_self();
	putThe_gripperHighUp();
	moveTo_targetDustbin();
	release_theGripper();
}

//Arm specific functions
void wiggle_theGripper(){}
void putThe_gripperDown(){}
void grip_theTargetObject(){}
void putThe_gripperHigh(){}
void release_theGripper();
void putThe_gripperHighUp(){}

//Positioning functions
void alignTo_theTargetObject(){}
void orient_self(){
	while(abs(targetReading - get_reading_compass()) > 0){
    int error = normalizeAngle(targetReading - get_reading_compass());

    if(error > 0){
			right_onSpot();
		} 
		else{
			left_onSpot();
		}
    int speed = abs(error) * Kp;
		speed(speed);
	}
	return;
}

//Calculation dunctions
float normalizeAngle(float angle) {
    return fmod((angle + 540), 360) - 180;  // -180° to +180°
}
int get_reading_compass(){
  compass.read();
  int a = compass.getAzimuth();
  return a+180;
}

//Mobility Functions
void marchTo_theTargetObject(){
	aligned_forward();//till the target object, very slow movement(the closer the slower),store the movement record and play back some reaonable distance march_back
}
void march_back(){
	//backing some reasonable distance and self orienting then back to origin
	aligned_backward();//for some reasonable distance
	orient_self();
	back_toOrigin();
}
void speed(int speedM){
  //constrain speed
  speedM = constrain(speedM, Motor_speedMin, Motor_speedMax);
  analogWrite(ENA, speedM);
  analogWrite(ENB, speedM);
	last_speed = speedM;
}
void right(int deviation){
  digitalWrite(IN1, HIGH);
	digitalWrite(IN2, LOW);
	digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);
  analogWrite(ENA, last_speed);
	int last_speedM = map(last_speed, 1, 100, last_speed, Motor_speedMin);
  analogWrite(ENB, last_speedM);
}
void left(int deviation){
  digitalWrite(IN1, HIGH);
	digitalWrite(IN2, LOW);
	digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);
	int last_speedM = map(last_speed, 1, 100, last_speed, Motor_speedMin);
  analogWrite(ENA, last_speedM);
  analogWrite(ENB, last_speed);
}
void forward(){
  digitalWrite(IN1, HIGH);
	digitalWrite(IN2, LOW);
	digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);
	speed(last_speed);
}
void backward(){
  digitalWrite(IN1, LOW);
	digitalWrite(IN2, HIGH);
	digitalWrite(IN3, LOW);
  digitalWrite(IN4, HIGH);
	speed(last_speed);
}
void right_onSpot(){
  digitalWrite(IN1, HIGH);
	digitalWrite(IN2, LOW);
	digitalWrite(IN3, LOW);
  digitalWrite(IN4, HIGH);
	speed(last_speed);
}
void left_onSpot(){
  digitalWrite(IN1, LOW);
	digitalWrite(IN2, HIGH);
	digitalWrite(IN3, HIGH);
	digitalWrite(IN4, LOW);
	speed(last_speed);
}
void stop(){
  digitalWrite(IN1, LOW);
	digitalWrite(IN2, LOW);
	digitalWrite(IN3, LOW);
	digitalWrite(IN4, LOW);
}

void moveTo_targetDustbin(){}
void back_toOrigin(){}
void aligned_forward(){}