// ARDUINO OBSTACLE AVOIDING CAR //

#include <AFMotor.h>  
#include <NewPing.h>
#include <Servo.h> 

#define TRIG_PIN A0 
#define ECHO_PIN A1 
#define MAX_DISTANCE 200 
#define MAX_SPEED 150    // Reduced max speed for forward motion
#define SLOW_SPEED 100   // Reduced speed for moving backward

#define LIMIT_SWITCH_PIN 2  // Pin for detecting touch while moving backward

NewPing sonar(TRIG_PIN, ECHO_PIN, MAX_DISTANCE); 

AF_DCMotor motor1(1, MOTOR12_1KHZ); 
AF_DCMotor motor2(2, MOTOR12_1KHZ);
AF_DCMotor motor3(3, MOTOR34_1KHZ);
AF_DCMotor motor4(4, MOTOR34_1KHZ);
Servo myservo;   

boolean goesForward = false;
int distance = 100;
int speedSet = 0;

void setup() {
    myservo.attach(10);  
    myservo.write(115); 
    pinMode(LIMIT_SWITCH_PIN, INPUT_PULLUP);  // Configure limit switch as input
    
    delay(2000);
    distance = readPing();
}

void loop() {
    int distanceR = 0;
    int distanceL = 0;
    delay(40);
    
    if (distance <= 20) {  // Increased detection distance
        moveStop();
        delay(100);
        
        if (isMovingObject()) {
            // If it's a moving object, wait until it moves
            while (isMovingObject()) {
                delay(500);  // Keep checking until the object moves away
            }
        } else {
            // If it's a fixed object, move backward and find a new path
            moveBackwardSlow(distance);
            moveStop();
            delay(200);
            distanceR = lookRight();
            delay(200);
            distanceL = lookLeft();
            delay(200);

            if (distanceR >= distanceL) {
                turnRight();
            } else {
                turnLeft();
            }
        }
    } else {
        moveForward();
    }
    
    distance = readPing();
}

// Function to check if an object is moving
bool isMovingObject() {
    int firstReading = readPing();
    delay(300);  // Small delay before taking the second reading
    int secondReading = readPing();
    
    if (abs(secondReading - firstReading) > 5) {  // Threshold for movement detection
        return true;  // Object is moving
    }
    return false;  // Object is fixed
}

// Function to check distance on the right side
int lookRight() {
    myservo.write(50); 
    delay(500);
    int distance = readPing();
    delay(100);
    myservo.write(115); 
    return distance;
}

// Function to check distance on the left side
int lookLeft() {
    myservo.write(170); 
    delay(500);
    int distance = readPing();
    delay(100);
    myservo.write(115); 
    return distance;
}

// Function to read distance using the ultrasonic sensor
int readPing() { 
    delay(70);
    int cm = sonar.ping_cm();
    if (cm == 0) {
        cm = 250;
    }
    return cm;
}

// Function to stop all motors
void moveStop() {
    motor1.run(RELEASE); 
    motor2.run(RELEASE);
    motor3.run(RELEASE);
    motor4.run(RELEASE);
}

// Function to move forward
void moveForward() {
    if (!goesForward) {
        goesForward = true;
        motor1.run(BACKWARD);      
        motor2.run(BACKWARD);
        motor3.run(BACKWARD); 
        motor4.run(BACKWARD);     
        setMotorSpeeds(MAX_SPEED);
    }
}

// Move backward slowly based on distance to obstacle
void moveBackwardSlow(int distanceToObstacle) {
    goesForward = false;
    motor1.run(FORWARD);      
    motor2.run(FORWARD);
    motor3.run(FORWARD);
    motor4.run(FORWARD);  

    setMotorSpeeds(SLOW_SPEED);  // Use reduced speed for more control

    // Calculate backward movement time based on distance to obstacle
    unsigned long moveTime = map(distanceToObstacle, 0, 20, 500, 1000); // Adjust these values as needed
    unsigned long startTime = millis();
    while (millis() - startTime < moveTime) {  // Move backward for calculated time
        if (digitalRead(LIMIT_SWITCH_PIN) == LOW) {  // If touch detected, stop
            moveStop();
            return;
        }
        delay(10);
    }
    moveStop();  
}  

// Function to turn right
void turnRight() {
    motor1.run(FORWARD);  // Right-side motors move forward
    motor2.run(FORWARD);
    motor3.run(BACKWARD); // Left-side motors move backward
    motor4.run(BACKWARD);     
    setMotorSpeeds(MAX_SPEED);  // Set speed for turning
    delay(500);  // Adjust delay for sharper or wider turns
    moveStop();
} 

// Function to turn left
void turnLeft() {
    motor1.run(BACKWARD);  // Right-side motors move backward
    motor2.run(BACKWARD);
    motor3.run(FORWARD);   // Left-side motors move forward
    motor4.run(FORWARD);     
    setMotorSpeeds(MAX_SPEED);  // Set speed for turning
    delay(500);  // Adjust delay for sharper or wider turns
    moveStop();
}  

// Function to accelerate motors smoothly
void accelerateMotors(int speed) {
    for (speedSet = 0; speedSet < speed; speedSet += 2) {
        motor1.setSpeed(speedSet);
        motor2.setSpeed(speedSet);
        motor3.setSpeed(speedSet);
        motor4.setSpeed(speedSet);
        delay(5);
    }
}

// Function to set motor speeds instantly
void setMotorSpeeds(int speed) {
    motor1.setSpeed(speed);
    motor2.setSpeed(speed);
    motor3.setSpeed(speed);
    motor4.setSpeed(speed);
}
