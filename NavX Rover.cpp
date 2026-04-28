#include <SoftwareSerial.h>
#include <Servo.h>

// ----------------------
// Pin mapping
// ----------------------
const byte IN1 = 8;
const byte IN2 = 7;
const byte IN3 = 6;
const byte IN4 = 5;

const byte TRIG_PIN  = 11;
const byte ECHO_PIN  = 12;
const byte SERVO_PIN = 9;

const byte BT_RX = 2;
const byte BT_TX = 3;
SoftwareSerial BT(BT_RX, BT_TX);
Servo servo;

// ----------------------
// Constants
// ----------------------
#define MOTOR_SPEED    255   // full speed (L298N digital only)
#define OBSTACLE_DIST  15    // cm
#define TURN_DURATION  3000  // ms

bool automaticModeEnabled = false;
bool isMovingForward      = false;

// ----------------------
// Forward declarations
// ----------------------
void processCommand(String cmd);

// ----------------------
// Motor control
// ----------------------
void moveForward() {
  long dist = getDistance();
  if (dist < OBSTACLE_DIST) {
    BT.println(F("Obstacle ahead! Cannot move forward."));
    return;
  }
  BT.println(F("Moving Forward"));
  digitalWrite(IN1, HIGH); digitalWrite(IN2, LOW);
  digitalWrite(IN3, HIGH); digitalWrite(IN4, LOW);
}

void moveBackward() {
  BT.println(F("Moving Backward"));
  digitalWrite(IN1, LOW);  digitalWrite(IN2, HIGH);
  digitalWrite(IN3, LOW);  digitalWrite(IN4, HIGH);
}

void turnLeft() {
  BT.println(F("Turning Left"));
  digitalWrite(IN1, LOW);  digitalWrite(IN2, HIGH);
  digitalWrite(IN3, HIGH); digitalWrite(IN4, LOW);
}

void turnRight() {
  BT.println(F("Turning Right"));
  digitalWrite(IN1, HIGH); digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW);  digitalWrite(IN4, HIGH);
}

void stopMotors() {
  BT.println(F("Stopping"));
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, LOW);
}

// ----------------------
// Ultrasonic
// ----------------------
long getDistance() {
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);
  long duration = pulseIn(ECHO_PIN, HIGH, 25000UL);
  if (duration == 0) return 999; // no echo = clear
  return duration / 58;
}

// ----------------------
// Servo look + measure
// ----------------------
long lookAndMeasure(int angle) {
  servo.write(angle);
  delay(300);
  return getDistance();
}

// ----------------------
// Precise scan — same logic as 4WD code
// ----------------------
int preciseScan() {
  long distances[10];
  int  angles[10];
  int  readings = 0;

  BT.println(F("Scanning..."));

  for (int angle = 0; angle <= 180; angle += 20) {
    long distance = lookAndMeasure(angle);
    delay(200);

    BT.print(F("Angle: ")); BT.print(angle);
    BT.print(F(" Dist: ")); BT.print(distance);
    BT.println(F("cm"));

    distances[readings] = distance;
    angles[readings]    = angle;
    readings++;
  }

  servo.write(90);
  delay(300);

  long maxDistance = 0;
  int  bestAngle   = 90;

  // Check right side first (90-180)
  for (int i = 0; i < readings; i++) {
    if (angles[i] > 90 && distances[i] > maxDistance && distances[i] > OBSTACLE_DIST) {
      maxDistance = distances[i];
      bestAngle   = angles[i];
    }
  }

  // If nothing on right, check left (0-90)
  if (maxDistance == 0) {
    for (int i = 0; i < readings; i++) {
      if (angles[i] < 90 && distances[i] > maxDistance && distances[i] > OBSTACLE_DIST) {
        maxDistance = distances[i];
        bestAngle   = angles[i];
      }
    }
  }

  BT.print(F("Best angle: ")); BT.print(bestAngle);
  BT.print(F(" Dist: "));      BT.print(maxDistance);
  BT.println(F("cm"));

  return bestAngle;
}

// ----------------------
// Automatic mode — same logic as 4WD code
// ----------------------
void automaticMode() {
  static bool isCurrentlyMoving = false;

  long frontDistance = getDistance();

  if (frontDistance <= OBSTACLE_DIST) {
    stopMotors();
    isCurrentlyMoving = false;
    BT.println(F("Obstacle! Stopping"));
    delay(200);

    int bestAngle = preciseScan();

    // Check front again
    frontDistance = lookAndMeasure(90);
    if (frontDistance <= OBSTACLE_DIST) {
      BT.println(F("Still blocked. Backing up"));
      moveBackward();
      delay(800);
      stopMotors();
      delay(200);
      bestAngle = preciseScan();
    }

    if (bestAngle < 90) {
      BT.print(F("Turning left to angle: "));
      BT.println(bestAngle);
      turnLeft();
      int turnTime = map(bestAngle, 0, 90, TURN_DURATION * 1.5, TURN_DURATION * 0.75);
      delay(turnTime);
      stopMotors();
      delay(200);
      BT.println(F("Moving forward"));
      moveForward();
      isCurrentlyMoving = true;

    } else if (bestAngle > 90) {
      BT.print(F("Turning right to angle: "));
      BT.println(bestAngle);
      turnRight();
      int turnTime = map(bestAngle, 90, 180, TURN_DURATION * 0.75, TURN_DURATION * 1.5);
      delay(turnTime);
      stopMotors();
      delay(200);
      BT.println(F("Moving forward"));
      moveForward();
      isCurrentlyMoving = true;

    } else {
      BT.println(F("No clear path. Full reverse turn"));
      moveBackward();
      delay(1200);
      stopMotors();
      delay(200);
      turnRight();
      delay(TURN_DURATION * 1.5);
      stopMotors();
      delay(200);
      moveForward();
      isCurrentlyMoving = true;
    }

  } else {
    if (!isCurrentlyMoving) {
      BT.println(F("Path clear. Moving forward"));
      moveForward();
      isCurrentlyMoving = true;
    }
  }

  delay(100);
}

// ----------------------
// Command processing
// (voice + single char)
// ----------------------
void processCommand(String cmd) {
  cmd.trim();
  cmd.toLowerCase();

  // Voice commands
  if (cmd == "move forward" || cmd == "go forward" || cmd == "forward") {
    automaticModeEnabled = false;
    moveForward();
    isMovingForward = true;

  } else if (cmd == "move back" || cmd == "go back" || cmd == "backward") {
    automaticModeEnabled = false;
    moveBackward();
    isMovingForward = false;

  } else if (cmd == "turn left" || cmd == "go left" || cmd == "left") {
    automaticModeEnabled = false;
    turnLeft();
    delay(TURN_DURATION);
    stopMotors();
    isMovingForward = false;

  } else if (cmd == "turn right" || cmd == "go right" || cmd == "right") {
    automaticModeEnabled = false;
    turnRight();
    delay(TURN_DURATION);
    stopMotors();
    isMovingForward = false;

  } else if (cmd == "stop" || cmd == "halt") {
    automaticModeEnabled = false;
    stopMotors();
    isMovingForward = false;

  } else if (cmd == "automatic mode" || cmd == "auto mode" || cmd == "auto") {
    BT.println(F("Automatic Mode Enabled"));
    automaticModeEnabled = true;
    isMovingForward = false;

  } else if (cmd == "manual mode" || cmd == "manual") {
    BT.println(F("Manual Mode"));
    automaticModeEnabled = false;
    stopMotors();
    isMovingForward = false;

  } else if (cmd == "distance") {
    long d = getDistance();
    BT.print(F("Distance: ")); BT.print(d); BT.println(F("cm"));

  // Single char commands
  } else if (cmd.length() == 1) {
    char c = cmd[0];
    switch (c) {
      case 'f':
        automaticModeEnabled = false;
        moveForward();
        isMovingForward = true;
        break;
      case 'b':
        automaticModeEnabled = false;
        moveBackward();
        isMovingForward = false;
        break;
      case 'l':
        automaticModeEnabled = false;
        turnLeft();
        isMovingForward = false;
        break;
      case 'r':
        automaticModeEnabled = false;
        turnRight();
        isMovingForward = false;
        break;
      case 's':
        automaticModeEnabled = false;
        stopMotors();
        isMovingForward = false;
        break;
      case 'a':
        BT.println(F("Automatic Mode Enabled"));
        automaticModeEnabled = true;
        isMovingForward = false;
        break;
      case 'm':
        BT.println(F("Manual Mode"));
        automaticModeEnabled = false;
        stopMotors();
        isMovingForward = false;
        break;
      case 'd': {
        long d = getDistance();
        BT.print(F("Distance: ")); BT.print(d); BT.println(F("cm"));
        break;
      }
    }
  }
}

// ----------------------
// Bluetooth reading
// ----------------------
String btBuffer = "";

void readBluetooth() {
  while (BT.available()) {
    char c = BT.read();
    if (c == '\n' || c == '\r') {
      if (btBuffer.length() > 0) {
        processCommand(btBuffer);
        btBuffer = "";
      }
    } else {
      btBuffer += c;
      if (btBuffer.length() > 40) btBuffer = "";
    }
  }
}

// ----------------------
// Setup
// ----------------------
void setup() {
  pinMode(IN1, OUTPUT); pinMode(IN2, OUTPUT);
  pinMode(IN3, OUTPUT); pinMode(IN4, OUTPUT);
  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);

  digitalWrite(TRIG_PIN, LOW);
  stopMotors();

  servo.attach(SERVO_PIN);
  servo.write(90);

  Serial.begin(9600);
  BT.begin(9600);
  delay(1000);

  BT.println(F("Bluetooth started..."));
  BT.println(F("Waiting for commands..."));
}

// ----------------------
// Main loop
// ----------------------
void loop() {
  // Obstacle check while moving forward manually
  if (isMovingForward) {
    long dist = getDistance();
    if (dist < OBSTACLE_DIST) {
      BT.println(F("Obstacle while moving! Stopping"));
      stopMotors();
      isMovingForward = false;
    }
  }

  if (automaticModeEnabled) {
    automaticMode();
    // Check for stop command during auto
    readBluetooth();
  } else {
    readBluetooth();
  }

  delay(100);
}