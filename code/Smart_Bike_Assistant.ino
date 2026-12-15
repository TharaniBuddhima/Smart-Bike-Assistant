#include <Wire.h>
#include <LiquidCrystal_I2C.h>

LiquidCrystal_I2C lcd(0x27, 16, 2);


// ==================================================
// IR SENSOR + SPEED
// ==================================================

const int irPin = 2;

// 5 pulses = 1 complete wheel rotation
const int pulsesPerRotation = 5;

// Wheel diameter = 9 cm
// Circumference = PI × 0.09 = 0.2827 m
float wheelCircumference = 0.2827;

volatile int pulseCount = 0;

volatile unsigned long firstPulseTime = 0;
volatile unsigned long lastPulseTime = 0;

volatile unsigned long rotationTime = 0;

volatile bool newRotation = false;

float speedKmh = 0;


// ==================================================
// RAIN SENSOR
// ==================================================

int rainPin = A0;

int rainThreshold = 130;


// ==================================================
// BUZZER
// ==================================================

int buzzerPin = 8;

// For your toy-bike demonstration
float highSpeed = 2.0;


// ==================================================
// LDR + WHITE HEADLIGHT
// ==================================================

int ldrPin = A1;

int ledPin = 6;

// Current mounted LDR readings:
// Dark ≈ 0
// Light ≈ 40

int ldrOnThreshold = 30;
int ldrOffThreshold = 80;

bool headlightOn = false;


// ==================================================
// HC-SR04 ULTRASONIC SENSOR
// ==================================================

int trigPin = 9;
int echoPin = 10;

int obstacleDistance = 15;

long duration;

float distance;

bool obstacleDetected = false;


// ==================================================
// IR INTERRUPT
// ==================================================

void countIRPulse()
{
  unsigned long now = micros();


  // Ignore pulses that occur extremely close together.
  // This helps reduce electrical noise.

  if (lastPulseTime > 0 &&
      now - lastPulseTime < 5000)
  {
    return;
  }


  lastPulseTime = now;

  pulseCount++;


  // First pulse of the group

  if (pulseCount == 1)
  {
    firstPulseTime = now;
  }


  // ------------------------------------------------
  // 5 PULSES = 1 ROTATION
  //
  // Pulse 1 -> Pulse 6
  // contains 5 pulse intervals
  // ------------------------------------------------

  if (pulseCount == pulsesPerRotation + 1)
  {
    rotationTime = now - firstPulseTime;

    newRotation = true;


    // Start counting the next rotation
    pulseCount = 1;

    firstPulseTime = now;
  }
}


// ==================================================
// SETUP
// ==================================================

void setup()
{
  // ------------------------------------------------
  // IR SENSOR
  // ------------------------------------------------

  pinMode(irPin, INPUT);

  attachInterrupt(
    digitalPinToInterrupt(irPin),
    countIRPulse,
    FALLING
  );


  // ------------------------------------------------
  // BUZZER
  // ------------------------------------------------

  pinMode(buzzerPin, OUTPUT);

  digitalWrite(
    buzzerPin,
    LOW
  );


  // ------------------------------------------------
  // WHITE LED
  // ------------------------------------------------

  pinMode(ledPin, OUTPUT);

  digitalWrite(
    ledPin,
    LOW
  );


  // ------------------------------------------------
  // HC-SR04
  // ------------------------------------------------

  pinMode(trigPin, OUTPUT);

  pinMode(echoPin, INPUT);

  digitalWrite(
    trigPin,
    LOW
  );


  // ------------------------------------------------
  // LCD
  // ------------------------------------------------

  lcd.init();

  lcd.backlight();

  lcd.clear();


  // ------------------------------------------------
  // SERIAL MONITOR
  // ------------------------------------------------

  Serial.begin(9600);
}


// ==================================================
// MAIN LOOP
// ==================================================

void loop()
{

  // ==================================================
  // 1. SPEED CALCULATION
  // ==================================================

  if (newRotation)
  {
    unsigned long timeTaken;


    noInterrupts();

    timeTaken = rotationTime;

    newRotation = false;

    interrupts();


    // ------------------------------------------------
    // Ignore impossible timing values
    //
    // 50 ms = very fast rotation
    // 10 seconds = very slow rotation
    // ------------------------------------------------

    if (timeTaken >= 50000 &&
        timeTaken <= 10000000)
    {
      float timeSeconds =
        timeTaken / 1000000.0;


      // Distance travelled in one rotation

      float speedMs =
        wheelCircumference / timeSeconds;


      // Convert m/s to km/h

      float calculatedSpeed =
        speedMs * 3.6;


      // No artificial maximum speed limit.
      // Accept the calculated value.

      speedKmh = calculatedSpeed;
    }
  }


  // ==================================================
  // 2. DETECT WHEEL STOP
  // ==================================================

  unsigned long lastPulse;


  noInterrupts();

  lastPulse = lastPulseTime;

  interrupts();


  // If no pulse for 0.5 second,
  // consider the wheel stopped.

  if (lastPulse > 0 &&
      micros() - lastPulse > 500000UL)
  {
    speedKmh = 0;


    noInterrupts();

    pulseCount = 0;

    firstPulseTime = 0;

    lastPulseTime = 0;

    interrupts();
  }


  // ==================================================
  // 3. RAIN SENSOR
  // ==================================================

  int rainValue =
    analogRead(rainPin);

  bool roadWet = false;


  if (rainValue > rainThreshold)
  {
    roadWet = true;
  }


  // ==================================================
  // 4. LDR + AUTOMATIC HEADLIGHT
  // ==================================================

  int ldrValue =
    analogRead(ldrPin);


  if (ldrValue < ldrOnThreshold)
  {
    headlightOn = true;
  }

  else if (ldrValue > ldrOffThreshold)
  {
    headlightOn = false;
  }


  if (headlightOn)
  {
    digitalWrite(
      ledPin,
      HIGH
    );
  }

  else
  {
    digitalWrite(
      ledPin,
      LOW
    );
  }


  // ==================================================
  // 5. HC-SR04
  // ==================================================

  digitalWrite(
    trigPin,
    LOW
  );

  delayMicroseconds(2);


  digitalWrite(
    trigPin,
    HIGH
  );

  delayMicroseconds(10);


  digitalWrite(
    trigPin,
    LOW
  );


  duration =
    pulseIn(
      echoPin,
      HIGH,
      30000
    );


  if (duration > 0)
  {
    distance =
      duration * 0.0343 / 2;
  }

  else
  {
    distance = 999;
  }


  // Obstacle threshold = 15 cm

  if (distance <= obstacleDistance)
  {
    obstacleDetected = true;
  }

  else
  {
    obstacleDetected = false;
  }


  // ==================================================
  // 6. BUZZER
  // ==================================================

  if (obstacleDetected ||
      (roadWet &&
       speedKmh > highSpeed))
  {
    digitalWrite(
      buzzerPin,
      HIGH
    );
  }

  else
  {
    digitalWrite(
      buzzerPin,
      LOW
    );
  }


  // ==================================================
  // 7. LCD DISPLAY
  // ==================================================

  lcd.clear();


  // --------------------------------------------------
  // PRIORITY 1: OBSTACLE
  // --------------------------------------------------

  if (obstacleDetected)
  {
    lcd.setCursor(0, 0);

    lcd.print("Obstacle Detec");

    lcd.setCursor(0, 1);

    lcd.print("Be Carefull!");
  }


  // --------------------------------------------------
  // PRIORITY 2: WET + HIGH SPEED
  // --------------------------------------------------

  else if (roadWet &&
           speedKmh > highSpeed)
  {
    lcd.setCursor(0, 0);

    lcd.print("Road is Wet");

    lcd.setCursor(0, 1);

    lcd.print("Reduce Speed");
  }


  // --------------------------------------------------
  // PRIORITY 3: WET + NORMAL SPEED
  // --------------------------------------------------

  else if (roadWet)
  {
    lcd.setCursor(0, 0);

    lcd.print("Road is Wet");

    lcd.setCursor(0, 1);

    lcd.print("Drive Safe");
  }


  // --------------------------------------------------
  // PRIORITY 4: NORMAL
  // --------------------------------------------------

  else
  {
    lcd.setCursor(0, 0);

    lcd.print("Speed:");

    lcd.setCursor(7, 0);

    lcd.print(
      speedKmh,
      1
    );

    lcd.print(" km/h");
  }


  // ==================================================
  // 8. SERIAL MONITOR
  // ==================================================

  Serial.print("Speed: ");

  Serial.print(
    speedKmh,
    1
  );

  Serial.print(" km/h");


  Serial.print(" | Rain: ");

  Serial.print(
    rainValue
  );


  if (roadWet)
  {
    Serial.print(" | WET");
  }

  else
  {
    Serial.print(" | DRY");
  }


  Serial.print(" | LDR: ");

  Serial.print(
    ldrValue
  );


  Serial.print(" | Headlight: ");


  if (headlightOn)
  {
    Serial.print("ON");
  }

  else
  {
    Serial.print("OFF");
  }


  Serial.print(" | Distance: ");

  Serial.print(
    distance
  );

  Serial.print(" cm");


  Serial.print(" | Obstacle: ");


  if (obstacleDetected)
  {
    Serial.print("YES");
  }

  else
  {
    Serial.print("NO");
  }


  Serial.print(" | Buzzer: ");


  if (obstacleDetected ||
      (roadWet &&
       speedKmh > highSpeed))
  {
    Serial.println("ON");
  }

  else
  {
    Serial.println("OFF");
  }


  delay(100);
}