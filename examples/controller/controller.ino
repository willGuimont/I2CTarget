#include <Arduino.h>
#include <Wire.h>

constexpr uint8_t TARGET_ADDRESS = 9;
uint8_t           x              = 0;

void setup()
{
    Serial.begin(115200);
    Wire.begin();
    Serial.println("I2C Controller ready");
}

void loop()
{
    Wire.beginTransmission(TARGET_ADDRESS);
    Wire.write(x);
    uint8_t status = Wire.endTransmission();

    Serial.print("Sent: ");
    Serial.print(x);
    Serial.print(" | endTransmission status: ");
    Serial.print(status);

    uint8_t count = Wire.requestFrom(TARGET_ADDRESS, static_cast<uint8_t>(1));
    if (count == 1 && Wire.available() > 0)
    {
        uint8_t reply = static_cast<uint8_t>(Wire.read());
        Serial.print(" | Read: ");
        Serial.println(reply);
    }
    else
    {
        Serial.println(" | Read: failed (no response)");
    }

    x++;
    if (x > 5)
    {
        x = 0;
    }
    delay(500);
}
