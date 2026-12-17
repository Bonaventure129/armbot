/*
 * robot_control.ino - Arduino Uno firmware for the armbot (6 servos).
 *
 * ROS 2 (armbot_controller/ArmbotInterface) sends one line per update:
 *     b090,s090,e090,r090,w090,g000\n
 * Each part is a letter + the servo angle in degrees (0..180):
 *     b = joint_1 (base)       pin 3   MG996R
 *     s = joint_2 (shoulder)   pin 5   MG996R
 *     e = joint_3 (elbow)      pin 6   MG996R
 *     r = joint_4 (roll)       pin 9   SG90
 *     w = joint_5 (wrist)      pin 10  SG90
 *     g = gripper              pin 11  SG90
 * You can also type a line in the Serial Monitor (115200 baud, "Newline"), e.g.  b120
 * or "?" to print the current angles. A part you leave out is simply not changed.
 *
 * All servos move together and never faster than MAX_SPEED_DPS, so a big command does
 * not make the arm jump.
 *
 * POWER: never feed the servos from the Arduino 5V pin. Use a separate 5-6 V supply
 * (at least 5 A for three MG996R + three SG90) and connect its GND to the Arduino GND.
 */
#include <Servo.h>

const uint8_t NUM_SERVOS = 6;
const uint8_t SERVO_PIN[NUM_SERVOS] = {3, 5, 6, 9, 10, 11};
const char    SERVO_ID[NUM_SERVOS]  = {'b', 's', 'e', 'r', 'w', 'g'};

// Angle each servo takes at power-up = the robot's zero pose.
// KEEP EQUAL to servo_zero in armbot_ros2_control.xacro (order: joint_1..joint_5, gripper).
const int START_DEG[NUM_SERVOS] = {90, 90, 90, 90, 90, 0};

// Hard safety limits, applied here as well (tighten them if a joint can hit something).
const int MIN_DEG[NUM_SERVOS] = {0, 0, 0, 0, 0, 0};
const int MAX_DEG[NUM_SERVOS] = {180, 180, 180, 180, 180, 180};

const float         MAX_SPEED_DPS = 120.0;   // degrees per second, per servo
const unsigned long UPDATE_MS     = 10;      // how often the servos are moved
const int           PULSE_MIN_US  = 500;     // pulse for 0 degrees
const int           PULSE_MAX_US  = 2400;    // pulse for 180 degrees

Servo servos[NUM_SERVOS];
float current_deg[NUM_SERVOS];
int   target_deg[NUM_SERVOS];
unsigned long last_update = 0;

char    rx_buffer[64];
uint8_t rx_length = 0;
bool    rx_overflow = false;

int degreesToMicroseconds(float degrees)
{
  return PULSE_MIN_US + (int)(degrees * (PULSE_MAX_US - PULSE_MIN_US) / 180.0f + 0.5f);
}

void parseLine(char * line)
{
  if (line[0] == '?') {
    for (uint8_t i = 0; i < NUM_SERVOS; i++) {
      Serial.print(SERVO_ID[i]);
      Serial.print((int)(current_deg[i] + 0.5f));
      Serial.print(i + 1 < NUM_SERVOS ? ',' : '\n');
    }
    return;
  }

  for (char * token = strtok(line, ","); token != NULL; token = strtok(NULL, ",")) {
    while (*token == ' ') {
      token++;
    }
    if (token[0] == '\0' || token[1] < '0' || token[1] > '9') {
      continue;                                  // not "letter + number": ignore
    }
    const int value = atoi(token + 1);
    for (uint8_t i = 0; i < NUM_SERVOS; i++) {
      if (token[0] == SERVO_ID[i]) {
        target_deg[i] = constrain(value, MIN_DEG[i], MAX_DEG[i]);
      }
    }
  }
}

void readSerial()
{
  while (Serial.available() > 0) {
    const char c = Serial.read();
    if (c == '\n' || c == '\r') {
      if (rx_length > 0 && !rx_overflow) {
        rx_buffer[rx_length] = '\0';
        parseLine(rx_buffer);
      }
      rx_length = 0;
      rx_overflow = false;
    } else if (rx_length < sizeof(rx_buffer) - 1) {
      rx_buffer[rx_length++] = c;
    } else {
      rx_overflow = true;                        // line too long: drop it
    }
  }
}

void updateServos()
{
  const unsigned long now = millis();
  if (now - last_update < UPDATE_MS) {
    return;
  }
  const float max_step = MAX_SPEED_DPS * (now - last_update) / 1000.0f;
  last_update = now;

  for (uint8_t i = 0; i < NUM_SERVOS; i++) {
    const float difference = target_deg[i] - current_deg[i];
    if (difference == 0.0f) {
      continue;
    }
    if (difference > max_step) {
      current_deg[i] += max_step;
    } else if (difference < -max_step) {
      current_deg[i] -= max_step;
    } else {
      current_deg[i] = target_deg[i];
    }
    servos[i].writeMicroseconds(degreesToMicroseconds(current_deg[i]));
  }
}

void setup()
{
  for (uint8_t i = 0; i < NUM_SERVOS; i++) {
    current_deg[i] = START_DEG[i];
    target_deg[i] = START_DEG[i];
    servos[i].attach(SERVO_PIN[i], PULSE_MIN_US, PULSE_MAX_US);
    servos[i].writeMicroseconds(degreesToMicroseconds(current_deg[i]));
  }
  Serial.begin(115200);
  last_update = millis();
  Serial.println(F("READY"));        // ROS waits for this line after the Arduino resets
}

void loop()
{
  readSerial();
  updateServos();
}