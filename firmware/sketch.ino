/*
 * RoboGuard - sketch.ino (simulation version with wheels and scanning servo)
 * EET 3350 Embedded Systems Testing Assignment
 * Team: Aryan Rajguru, Anjaelo Johnson, Sujal Aher
 *
 * Behavior:
 *   Path clear (12 cm or more): green LED on, both wheels drive forward.
 *   Obstacle (below 12 cm):     wheels stop, red LED and buzzer on, the servo
 *                               scans left and right, then the car turns
 *                               toward the side with more room.
 * The decision is made by obstacle_detected(), the same function that is
 * unit tested in obstacle_avoidance.c and test_obstacle.c.
 */

#include <Servo.h>

// ---- Pins (match diagram.json) ----
const int TRIG_PIN      = 7;    // HC-SR04 TRIG
const int ECHO_PIN      = 8;    // HC-SR04 ECHO
const int SERVO_PIN     = 9;    // scanning servo
const int BUZZER_PIN    = 11;   // buzzer
const int RED_LED_PIN   = 12;   // obstacle LED
const int GREEN_LED_PIN = 13;   // clear LED
const int L_STEP_PIN    = 2;    // left wheel driver STEP
const int L_DIR_PIN     = 3;    // left wheel driver DIR
const int R_STEP_PIN    = 4;    // right wheel driver STEP
const int R_DIR_PIN     = 5;    // right wheel driver DIR

// ---- Settings ----
const int  SCAN_LEFT_DEG  = 150;
const int  SCAN_RIGHT_DEG = 30;
const int  SCAN_CENTER_DEG = 90;
const unsigned int FORWARD_STEPS = 10;    // wheel steps per loop while driving
const unsigned int TURN_STEPS    = 100;   // wheel steps for one turn
const unsigned int STEP_US       = 1000;  // half of one step period

// Left and right wheels are mirrored, so "forward" uses opposite DIR levels.
const int LEFT_FWD  = HIGH;
const int RIGHT_FWD = LOW;

Servo scanServo;

// Same rule as obstacle_avoidance.c (strict less-than, so exactly 12 cm is
// not an obstacle). A reading of 0 cm or less also counts as an obstacle.
bool obstacle_detected(float distance_cm)
{
    if (distance_cm < 12.0f)
    {
        return true;
    }
    return false;
}

// Returns the distance in centimeters. If no echo comes back, the path is
// treated as clear (400 cm is the sensor's maximum range).
float readDistanceCm(void)
{
    digitalWrite(TRIG_PIN, LOW);
    delayMicroseconds(2);
    digitalWrite(TRIG_PIN, HIGH);          // 10 microsecond trigger pulse
    delayMicroseconds(10);
    digitalWrite(TRIG_PIN, LOW);

    unsigned long echoUs = pulseIn(ECHO_PIN, HIGH, 30000UL);
    if (echoUs == 0UL)
    {
        return 400.0f;
    }
    return (float)echoUs / 58.0f;          // microseconds to centimeters
}

// Pulses both wheel drivers together. The DIR levels set each wheel's direction.
void stepWheels(unsigned int steps, int leftDir, int rightDir)
{
    digitalWrite(L_DIR_PIN, leftDir);
    digitalWrite(R_DIR_PIN, rightDir);
    for (unsigned int i = 0; i < steps; i++)
    {
        digitalWrite(L_STEP_PIN, HIGH);
        digitalWrite(R_STEP_PIN, HIGH);
        delayMicroseconds(STEP_US);
        digitalWrite(L_STEP_PIN, LOW);
        digitalWrite(R_STEP_PIN, LOW);
        delayMicroseconds(STEP_US);
    }
}

void setIndicators(bool obstacle)
{
    digitalWrite(RED_LED_PIN, obstacle ? HIGH : LOW);
    digitalWrite(GREEN_LED_PIN, obstacle ? LOW : HIGH);
    if (obstacle)
    {
        tone(BUZZER_PIN, 1000);
    }
    else
    {
        noTone(BUZZER_PIN);
    }
}

// Obstacle routine: wheels are already stopped. Scan both sides, then turn.
void avoidObstacle(void)
{
    Serial.println("MOTORS: STOP  (obstacle) - scanning");

    scanServo.write(SCAN_LEFT_DEG);
    delay(600);
    float leftCm = readDistanceCm();

    scanServo.write(SCAN_RIGHT_DEG);
    delay(600);
    float rightCm = readDistanceCm();

    scanServo.write(SCAN_CENTER_DEG);
    delay(400);

    Serial.print("Left: ");
    Serial.print(leftCm);
    Serial.print(" cm   Right: ");
    Serial.print(rightCm);
    Serial.println(" cm");

    if (leftCm > rightCm)
    {
        Serial.println("MOTORS: TURN LEFT");
        stepWheels(TURN_STEPS, !LEFT_FWD, RIGHT_FWD);   // left wheel back, right wheel forward
    }
    else
    {
        Serial.println("MOTORS: TURN RIGHT");
        stepWheels(TURN_STEPS, LEFT_FWD, !RIGHT_FWD);   // left wheel forward, right wheel back
    }
}

void setup(void)
{
    pinMode(TRIG_PIN, OUTPUT);
    pinMode(ECHO_PIN, INPUT);
    pinMode(BUZZER_PIN, OUTPUT);
    pinMode(RED_LED_PIN, OUTPUT);
    pinMode(GREEN_LED_PIN, OUTPUT);
    pinMode(L_STEP_PIN, OUTPUT);
    pinMode(L_DIR_PIN, OUTPUT);
    pinMode(R_STEP_PIN, OUTPUT);
    pinMode(R_DIR_PIN, OUTPUT);

    scanServo.attach(SERVO_PIN);
    scanServo.write(SCAN_CENTER_DEG);

    Serial.begin(115200);
    Serial.println("RoboGuard ready");
}

void loop(void)
{
    static unsigned int loopCount = 0;

    float distanceCm = readDistanceCm();
    bool obstacle = obstacle_detected(distanceCm);
    setIndicators(obstacle);

    if (loopCount % 5U == 0U)
    {
        Serial.print("Distance: ");
        Serial.print(distanceCm);
        Serial.println(obstacle ? " cm  OBSTACLE" : " cm  clear");
    }
    loopCount++;

    if (obstacle)
    {
        avoidObstacle();
    }
    else
    {
        if (loopCount % 5U == 1U)
        {
            Serial.println("MOTORS: FORWARD");
        }
        stepWheels(FORWARD_STEPS, LEFT_FWD, RIGHT_FWD);
    }
}
