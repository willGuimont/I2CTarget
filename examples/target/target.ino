#include <Arduino.h>
#include <Wire.h>

constexpr uint8_t TARGET_ADDRESS = 9;
constexpr uint8_t LED            = LED_BUILTIN;

volatile uint8_t x         = 0;
volatile bool    received  = false;
volatile bool    requested = false;

void receiveEvent(int bytes)
{
    (void)bytes;
    while (Wire.available() > 0)
    {
        x        = static_cast<uint8_t>(Wire.read());
        received = true;
    }
}

void requestEvent()
{
    Wire.write(x);
    requested = true;
}

void setup()
{
    Serial.begin(115200);
    pinMode(LED, OUTPUT);
    Wire.begin(TARGET_ADDRESS);
    Wire.onReceive(receiveEvent);
    Wire.onRequest(requestEvent);
    Serial.println("I2C Target ready on address 9");
}

void loop()
{
    if (requested)
    {
        requested = false;
        Serial.print("Replied: ");
        Serial.println(x);
    }

    if (!received)
    {
        return;
    }

    received    = false;
    uint8_t val = x;

    Serial.print("Received: ");
    Serial.println(val);

    if (val == 0)
    {
        digitalWrite(LED, HIGH);
        delay(200);
        digitalWrite(LED, LOW);
        delay(200);
    }
    else if (val == 3)
    {
        digitalWrite(LED, HIGH);
        delay(400);
        digitalWrite(LED, LOW);
        delay(400);
    }
}
