/* DME_Demo --- demo the Decca DME display for Dorkbot Bristol 2026-02-08 */

#define STOP_LED_PIN (2)
#define LAMP_PIN     (3)
#define SOLENOID_PIN (8)

void setup(void)
{
  pinMode(STOP_LED_PIN, OUTPUT);
  pinMode(LAMP_PIN, OUTPUT);
  pinMode(SOLENOID_PIN, OUTPUT);
  
  pinMode(10, OUTPUT);
  pinMode(11, OUTPUT);
  pinMode(12, OUTPUT);

  digitalWrite(STOP_LED_PIN, LOW);
  digitalWrite(LAMP_PIN, LOW);
  digitalWrite(SOLENOID_PIN, LOW);
  digitalWrite(10, LOW);
  digitalWrite(11, LOW);
  digitalWrite(12, LOW);
}

void loop(void)
{
  int delay_ms = 50;
  int direction = 1;
  int step = 0;
  long int now;
  int ana0, ana1;
  int ticks, tickDelay;

  analogWrite(LAMP_PIN, 255);
  digitalWrite(SOLENOID_PIN, HIGH);

  ticks = 0;
  tickDelay = 50;
  
  for (;;) {
    now = millis();
    while (millis() == now)
      ;

    // Read the two analog controls
    ana0 = analogRead(0);
    ana1 = analogRead(1);

    // Speed/direction control
    if (ana0 < 500) {
      direction = -1;
      tickDelay = map(ana0, 500, 0, 500, 10);
    }
    else if (ana0 > 524) {
      direction = 1;
      tickDelay = map(ana0, 524, 1023, 500, 10);
    }
    else
      direction = 0;

    if (direction == 0)
      digitalWrite(STOP_LED_PIN, HIGH);
    else
      digitalWrite(STOP_LED_PIN, LOW);
    
    // Brightness control
    analogWrite(LAMP_PIN, ana1 / 4);
    
    if (ticks++ > tickDelay) {
      step = NextStep(step, direction);

      ticks = 0;
    }

    SetStep(step);
  }
}


int NextStep(const int step, const int direction)
{
  int newStep;
  
  if (direction == 1) {
    if (step == 2)
      newStep = 0;
    else
      newStep = step + 1;
  }
  else if (direction == 0) {
    newStep = step;
  }
  else {
    if (step == 0)
      newStep = 2;
    else
      newStep = step - 1;
  }

  return (newStep);
}


void SetStep(const int step)
{
  switch (step) {
  case 0:
    digitalWrite(10, HIGH);
    digitalWrite(11, LOW);
    digitalWrite(12, LOW);
    break;
  case 1:
    digitalWrite(10, LOW);
    digitalWrite(11, HIGH);
    digitalWrite(12, LOW);
    break;
  case 2:
    digitalWrite(10, LOW);
    digitalWrite(11, LOW);
    digitalWrite(12, HIGH);
    break;
  }
}
