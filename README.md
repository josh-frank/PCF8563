# `PCF8563`

*Real time clock for ESP32 boards*

## Example usage

```
#include "PCF8563.h"

PCF8563 rtc;

void setup() {
    Serial.begin(115200);

    // ESP32 default I2C: SDA=21, SCL=22
    if (!rtc.begin(Wire, 21, 22)) {
        Serial.println("PCF8563 not found! Check wiring.");
        while (1);
    }

    if (!rtc.isRunning()) {
        Serial.println("Clock lost power — setting time...");
        DateTime now = {2025, 6, 15, 10, 30, 0, 0}; // Y,M,D,H,Min,Sec,Wday
        rtc.setDateTime(now);
    }
}

void loop() {
    DateTime dt = rtc.getDateTime();
    Serial.printf("%04d-%02d-%02d %02d:%02d:%02d\n",
        dt.year, dt.month, dt.day,
        dt.hour, dt.minute, dt.second);
    delay(1000);
}
```