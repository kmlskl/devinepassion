// ---------- Sensor 1 (installed now) ----------
const int trigPin1 = 15;   // TRIG (blue)
const int echoPin1 = 14;   // ECHO (yellow)

// ---------- Sensor 2 (coming tomorrow) ----------
const int trigPin2 = 16;   // TRIG
const int echoPin2 = 10;   // ECHO

// Tuning range for "proximity" normalization
const float NEAR_CM = 10.0;
const float FAR_CM  = 150.0;

// pulseIn timeout
const unsigned long ECHO_TIMEOUT_US = 25000;

float clamp01(float x) {
  if (x < 0.0) return 0.0;
  if (x > 1.0) return 1.0;
  return x;
}

// Read distance in cm from a given trig/echo pair. Returns -1 on timeout.
float readDistanceCm(int trigPin, int echoPin) {
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);

  unsigned long duration = pulseIn(echoPin, HIGH, ECHO_TIMEOUT_US);
  if (duration == 0) return -1.0;

  return (float)duration / 58.0;
}

float cmToProx(float cm) {
  if (cm < 0.0) return 0.0; // timeout treated as far
  float t = (cm - NEAR_CM) / (FAR_CM - NEAR_CM); // 0 near -> 1 far
  return 1.0 - clamp01(t);
}

void setup() {
  Serial.begin(115200);

  pinMode(trigPin1, OUTPUT);
  pinMode(echoPin1, INPUT);
  digitalWrite(trigPin1, LOW);

  // Tomorrow: enable these when sensor 2 is connected
  // pinMode(trigPin2, OUTPUT);
  // pinMode(echoPin2, INPUT);
  // digitalWrite(trigPin2, LOW);

  delay(200);
}

void loop() {
  // ---- Sensor 1 (real) ----
  float cm1 = readDistanceCm(trigPin1, echoPin1);
  float prox1 = cmToProx(cm1);

  delay(30); // small gap so pings don't interfere

  // ---- Sensor 2 (placeholder for TouchDesigner testing) ----
  // Tomorrow: replace this block with the real read (uncomment below)
  static float fake = 0.0;
  static float step = 0.02;
  fake += step;
  if (fake >= 1.0) { fake = 1.0; step = -step; }
  if (fake <= 0.0) { fake = 0.0; step = -step; }
  float prox2 = fake;

  /*
  // ---- Sensor 2 (real - uncomment tomorrow) ----
  float cm2 = readDistanceCm(trigPin2, echoPin2);
  float prox2 = cmToProx(cm2);
  */

  // Output: two channels per line for Serial DAT
  Serial.print(prox1, 3);
  Serial.print(",");
  Serial.println(prox2, 3);

  delay(30);
}