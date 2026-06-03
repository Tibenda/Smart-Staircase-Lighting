/*
==========================================================
      SMART STAIRCASE LIGHTING SYSTEM
==========================================================

Features:
✓ 2 IR Sensors (Bottom & Top)
✓ 8 Stair Lamps (can be changed)
✓ Bottom -> Top animation
✓ Top -> Bottom animation
✓ Prevents double triggering
✓ Timeout protection
✓ Lights stay ON while person walks
✓ Auto OFF after destination reached

IR Sensors:
Bottom IR -> D10
Top IR    -> D11

Lamp Outputs:
Lamp1 -> D2
Lamp2 -> D3
Lamp3 -> D4
Lamp4 -> D5
Lamp5 -> D6
Lamp6 -> D7
Lamp7 -> D8
Lamp8 -> D9

For AC lamps:
Connect these outputs to an 8-channel relay module.

Most IR modules:
Detected = LOW
Idle     = HIGH

==========================================================
*/

#define BOTTOM_IR 10
#define TOP_IR 11

const byte NUM_STAIRS = 8;

byte lampPins[NUM_STAIRS] =
{
  2, 3, 4, 5, 6, 7, 8, 9
};

const int animationDelay = 180;
const int lightHoldTime = 5000;
const unsigned long sensorTimeout = 15000;

bool systemBusy = false;

void setup()
{
  pinMode(BOTTOM_IR, INPUT);
  pinMode(TOP_IR, INPUT);

  for (int i = 0; i < NUM_STAIRS; i++)
  {
    pinMode(lampPins[i], OUTPUT);
    digitalWrite(lampPins[i], LOW);
  }

  Serial.begin(9600);
}

void loop()
{
  if (systemBusy)
    return;

  // Person enters from bottom
  if (digitalRead(BOTTOM_IR) == LOW)
  {
    systemBusy = true;

    Serial.println("Direction: UP");

    turnOnBottomToTop();

    unsigned long startTime = millis();

    while (digitalRead(TOP_IR) == HIGH)
    {
      if (millis() - startTime > sensorTimeout)
      {
        Serial.println("Timeout!");
        break;
      }
    }

    delay(lightHoldTime);

    turnOffBottomToTop();

    delay(1000);
    systemBusy = false;
  }

  // Person enters from top
  if (digitalRead(TOP_IR) == LOW)
  {
    systemBusy = true;

    Serial.println("Direction: DOWN");

    turnOnTopToBottom();

    unsigned long startTime = millis();

    while (digitalRead(BOTTOM_IR) == HIGH)
    {
      if (millis() - startTime > sensorTimeout)
      {
        Serial.println("Timeout!");
        break;
      }
    }

    delay(lightHoldTime);

    turnOffTopToBottom();

    delay(1000);
    systemBusy = false;
  }
}

void turnOnBottomToTop()
{
  for (int i = 0; i < NUM_STAIRS; i++)
  {
    digitalWrite(lampPins[i], HIGH);
    delay(animationDelay);
  }
}

void turnOffBottomToTop()
{
  for (int i = 0; i < NUM_STAIRS; i++)
  {
    digitalWrite(lampPins[i], LOW);
    delay(animationDelay);
  }
}

void turnOnTopToBottom()
{
  for (int i = NUM_STAIRS - 1; i >= 0; i--)
  {
    digitalWrite(lampPins[i], HIGH);
    delay(animationDelay);
  }
}

void turnOffTopToBottom()
{
  for (int i = NUM_STAIRS - 1; i >= 0; i--)
  {
    digitalWrite(lampPins[i], LOW);
    delay(animationDelay);
  }
}