#include "PCF8563.h"

// ── BCD helpers ──────────────────────────────────────────────
uint8_t PCF8563::bcdToDec(uint8_t bcd) {
    return (bcd >> 4) * 10 + (bcd & 0x0F);
}
uint8_t PCF8563::decToBcd(uint8_t dec) {
    return ((dec / 10) << 4) | (dec % 10);
}

// ── Low-level I2C ─────────────────────────────────────────────
void PCF8563::writeReg(uint8_t reg, uint8_t val) {
    _wire->beginTransmission(PCF8563_ADDRESS);
    _wire->write(reg);
    _wire->write(val);
    _wire->endTransmission();
}

uint8_t PCF8563::readReg(uint8_t reg) {
    _wire->beginTransmission(PCF8563_ADDRESS);
    _wire->write(reg);
    _wire->endTransmission(false);           // repeated start
    _wire->requestFrom(PCF8563_ADDRESS, 1);
    return _wire->available() ? _wire->read() : 0xFF;
}

// ── Public API ────────────────────────────────────────────────
bool PCF8563::begin(TwoWire &wire, int sda, int scl) {
    _wire = &wire;
    if (sda >= 0 && scl >= 0)
        _wire->begin(sda, scl);  // custom pins on ESP32
    else
        _wire->begin();

    // Verify device is reachable
    _wire->beginTransmission(PCF8563_ADDRESS);
    return (_wire->endTransmission() == 0);
}

bool PCF8563::isRunning() {
    // Bit 7 of seconds register is the VL (Voltage Low) flag
    // VL = 0 means clock is reliable; VL = 1 means power was lost
    return !(readReg(PCF8563_REG_SEC) & 0x80);
}

void PCF8563::setDateTime(const DateTime &dt) {
    writeReg(PCF8563_REG_SEC,  decToBcd(dt.second) & 0x7F);   // clear VL
    writeReg(PCF8563_REG_MIN,  decToBcd(dt.minute) & 0x7F);
    writeReg(PCF8563_REG_HOUR, decToBcd(dt.hour)   & 0x3F);
    writeReg(PCF8563_REG_DAY,  decToBcd(dt.day)    & 0x3F);
    writeReg(PCF8563_REG_WDAY, dt.weekday           & 0x07);
    writeReg(PCF8563_REG_MON,  decToBcd(dt.month)  & 0x1F);
    writeReg(PCF8563_REG_YEAR, decToBcd(dt.year % 100));
}

DateTime PCF8563::getDateTime() {
    DateTime dt;
    dt.second  = bcdToDec(readReg(PCF8563_REG_SEC)  & 0x7F);
    dt.minute  = bcdToDec(readReg(PCF8563_REG_MIN)  & 0x7F);
    dt.hour    = bcdToDec(readReg(PCF8563_REG_HOUR) & 0x3F);
    dt.day     = bcdToDec(readReg(PCF8563_REG_DAY)  & 0x3F);
    dt.weekday =          readReg(PCF8563_REG_WDAY) & 0x07;
    dt.month   = bcdToDec(readReg(PCF8563_REG_MON)  & 0x1F);
    dt.year    = bcdToDec(readReg(PCF8563_REG_YEAR)) + 2000;
    return dt;
}