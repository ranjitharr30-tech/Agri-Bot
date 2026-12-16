const int LEFT_RELAY  = 7;
const int RIGHT_RELAY = 8;
const int PUMP_RELAY  = 9;
const int TRIG = 10;
const int ECHO = 11;

const int ON  = LOW;   // relay modules are usually active-LOW
const int OFF = HIGH;  // if everything is backwards, swap these two

const int STOP_DISTANCE = 20;  // cm

void motors(bool run) {
  digitalWrite(LEFT_RELAY,  run ? ON : OFF);
  digitalWrite(RIGHT_RELAY, run ? ON : OFF);
}

long getDistance() {
  digitalWrite(TRIG, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG, LOW);
  long t = pulseIn(ECHO, HIGH, 30000);
  if (t == 0) return 999;          // no echo = nothing close
  return t * 0.034 / 2;
}

void setup() {
  digitalWrite(LEFT_RELAY, OFF);
  digitalWrite(RIGHT_RELAY, OFF);
  digitalWrite(PUMP_RELAY, OFF);
  pinMode(LEFT_RELAY, OUTPUT);
  pinMode(RIGHT_RELAY, OUTPUT);
  pinMode(PUMP_RELAY, OUTPUT);
  pinMode(TRIG, OUTPUT);
  pinMode(ECHO, INPUT);
  delay(2000);
  motors(true);
}

void loop() {
  long d1 = getDistance();
  delay(30);
  long d2 = getDistance();

  if (d1 < STOP_DISTANCE && d2 < STOP_DISTANCE) {
    motors(false);                  // stop motors
    digitalWrite(PUMP_RELAY, ON);   // pump on
    delay(5000);                    // 5 seconds
    digitalWrite(PUMP_RELAY, OFF);  // pump off
    delay(500);
    motors(true);                   // drive again
    delay(2000);                    // move away before checking again
  }
  delay(50);
}
