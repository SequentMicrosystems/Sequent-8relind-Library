# Sequent-8relind-Library
Arduino library for Sequent Microsystems [Eight Relays 4A/120V 8-Layer Stackable HAT for Raspberry Pi](https://sequentmicrosystems.com/products/eight-relays-stackable-card-for-raspberry-pi)

The register map and behaviour are ported from the card's Raspberry Pi driver, [8relind-rpi](https://github.com/SequentMicrosystems/8relind-rpi).

> **Note:** the older [8relay-arduino](https://github.com/SequentMicrosystems/8relay-arduino) library was written for the previous 8-RELAYS card, which has a different relay order. Use this library for the Eight Relays 4A/120V card.

## Install
### Library manager
Go to **Tools**>>**Manage Libraries..** menu and search for *SM_8RELIND* and click install
### Manual install
To download click <>Code > [Download ZIP](https://github.com/SequentMicrosystems/Sequent-8relind-Library/archive/refs/heads/main.zip) button from the main [page](https://github.com/SequentMicrosystems/Sequent-8relind-Library), rename the uncompressed folder to "SM_8RELIND"
and copy to the libraries subdirectory of your sketchbook directory ("This PC > Documents > Arduino > libraries" for a Windows PC
 or "Home > arduino > libraries" on Linux PC). Now launch the Arduino environment. If you open the Sketch > Include Library menu, you should see SM_8RELIND inside.
 The library will be compiled with sketches that use it. Open an arduino sketch, go to File > Examples > SM_8RELIND > and choose your example to run.

## Usage
There are three ways to control the Eight Relays HAT from the Arduino environment.

### Method 1: Using any Arduino controller
You can use this method with any Arduino card with an I2C port by connecting I2C-SDA, I2C-SCL, +5V and GND, as shown in the following table.

| SIGNAL | PIN# |CONN| PIN# | SIGNAL|
|---|---|---|---|---|
| | --1 | O - O | 2-- |  +5V |
| I2C-SDA | --3| O - O | 4-- |  +5V |
| I2C-SCL |-- 5|O - O| 6--|  GND |
|  |-- 7|O - O| 8--||
| GND |-- 9|O - O|10--||
| |--11|O - O|12--||
| |--13|O - O|14--| GND|
| |--15|O - O|16--||
||--17|O - O|18--||
||--19|O - O|20--|  GND|
||--21|O - O|22--||
||--23|O - O|24--||
|GND |--25|O - O|26--||
||--27|O - O|28--||
||--29|O - O|30--|  GND|
||--31|O - O|32--||
||--33|O - O|34--|  GND|
||--35|O - O|36--||
||--37|O - O|38--||
|GND |--39|O - O|40--||

### Method 2: Using the SM Arduino Raspberry Pi Replacement Kit
Sequent Microsystems [Arduino Uno, Nano, Teensy, Feather or ESP32 Raspberry Pi Replacement Kit](https://sequentmicrosystems.com/products/raspberry-pi-replacement-card) is an inexpensive adapter which can be used to control any of our HATs using Uno, Nano, Teensy, Feather or ESP32. Plug the Eight Relays HAT into the 40 pin connector of the adapter and write your Arduino software.

### Method 3: Using the SM ESP32-Pi Raspberry Pi Alternative Card
ESP32-Pi is a Raspberry Pi alternate solution that can directly control the Eight Relays HAT.
In your sketchbook set the board type to DOIT ESP32 DEVKIT V1: Tool >> Board >> ESP32 Arduino >> DOIT ESP32 DEVKIT V1

If you start the I2C bus yourself (for example `Wire.begin(sda, scl)` on an ESP32), call `card.begin(false)` so the library does not restart it.

## Examples
- **relays**: turn the relays on and off and read their state.
- **watchdog**: set and reload the card watchdog, configure the failsafe states, read diagnostics.

## Functions prototypes
Relay numbers are 1..8 as printed on the card. Bitmaps use bit 0 for relay 1.

```C++
SM_8RELIND(uint8_t stack = 0, TwoWire *wire = &Wire); // stack level from the DIP switches [0..7]
bool begin(bool initWire = true);  // detect the card, returns true if found
bool isAlive();                    // card detected by begin()

// Relays
bool writeRelay(uint8_t relay, bool val);
bool writeRelay(uint8_t val);      // all relays as a bitmap
bool readRelay(uint8_t relay);
int readRelay();                   // bitmap, -1 on error

// Failsafe (the state each relay takes in failsafe condition; needs a firmware that supports it)
bool writeFailsafeEnable(uint8_t relay, bool val);
bool writeFailsafeEnable(uint8_t val);
bool readFailsafeEnable(uint8_t relay);
int readFailsafeEnable();
bool writeFailsafeState(uint8_t relay, bool val);
bool writeFailsafeState(uint8_t val);
bool readFailsafeState(uint8_t relay);
int readFailsafeState();

// Power LED: SM_8RELIND_LED_BLINK, SM_8RELIND_LED_ON, SM_8RELIND_LED_OFF
bool writePowerLedMode(uint8_t mode);

// Board info and diagnostics
bool readFirmwareVersion(uint8_t *major, uint8_t *minor);
float readCpuVoltage();            // volts
int readCpuTemperature();          // degrees Celsius

// Watchdog (all periods in seconds)
bool wdtReload();
bool wdtSetPeriod(uint16_t period);
long wdtGetPeriod();
bool wdtSetInitPeriod(uint16_t period);
long wdtGetInitPeriod();
bool wdtSetOffPeriod(uint32_t period);
long wdtGetOffPeriod();
long wdtGetResetCount();
bool wdtClearResetCount();

// RS485 port (Modbus RTU slave): mode 0 = disabled, 1 = Modbus RTU; parity 0 = none, 1 = even, 2 = odd
bool writeRS485Config(uint8_t mode, uint32_t baud, uint8_t stopBits, uint8_t parity, uint8_t address);
bool readRS485Config(uint8_t *mode, uint32_t *baud, uint8_t *stopBits, uint8_t *parity, uint8_t *address);
```
