/*!
 * @file SM_8RELIND.h
 *
 * Designed specifically to work with the Sequent Microsystems
 * Eight Relays 4A/120V 8-Layer Stackable HAT for Raspberry Pi
 *
 * ----> https://sequentmicrosystems.com/products/eight-relays-stackable-card-for-raspberry-pi
 *
 *   This card uses I2C to communicate.
 *   Register map and behaviour ported from the 8relind-rpi driver:
 *   https://github.com/SequentMicrosystems/8relind-rpi
 *
 *   Written for Sequent Microsystems
 *
 *   Software License Agreement (MIT License)
 *
 *  Copyright (c) 2026, Sequent Microsystems
 *
 */
#ifndef __SM_8RELIND__
#define __SM_8RELIND__

#include <Arduino.h>
#include <Wire.h>

#define SM_8RELIND_RELAY_CH_NO 8

#define SM_8RELIND_HW_I2C_BASE_ADD 0x38
#define SM_8RELIND_HW_I2C_ALTERNATE_BASE_ADD 0x20

#define SM_8RELIND_WDT_RESET_SIGNATURE 0xca
#define SM_8RELIND_WDT_RESET_COUNT_SIGNATURE 0xbe
#define SM_8RELIND_WDT_MAX_OFF_INTERVAL_S (1UL << 20)

// Power LED modes, see writePowerLedMode()
#define SM_8RELIND_LED_BLINK 0
#define SM_8RELIND_LED_ON 1
#define SM_8RELIND_LED_OFF 2

enum
{
	SM_8RELIND_INPORT_REG_ADD = 0,
	SM_8RELIND_OUTPORT_REG_ADD = 1,
	SM_8RELIND_POLINV_REG_ADD = 2,
	SM_8RELIND_CFG_REG_ADD = 3,
	SM_8RELIND_SW_MOM_ADD = 4,
	SM_8RELIND_SW_INT_ADD,
	SM_8RELIND_SW_INT_EN_ADD,
	SM_8RELIND_MEM_DIAG_3V3_MV_ADD,
	SM_8RELIND_MEM_DIAG_TEMPERATURE_ADD = SM_8RELIND_MEM_DIAG_3V3_MV_ADD + 2,
	SM_8RELIND_MEM_DIAG_5V_ADD,
	SM_8RELIND_MEM_WDT_RESET_ADD = SM_8RELIND_MEM_DIAG_5V_ADD + 2,
	SM_8RELIND_MEM_WDT_INTERVAL_SET_ADD,
	SM_8RELIND_MEM_WDT_INTERVAL_GET_ADD = SM_8RELIND_MEM_WDT_INTERVAL_SET_ADD + 2,
	SM_8RELIND_MEM_WDT_INIT_INTERVAL_SET_ADD = SM_8RELIND_MEM_WDT_INTERVAL_GET_ADD + 2,
	SM_8RELIND_MEM_WDT_INIT_INTERVAL_GET_ADD = SM_8RELIND_MEM_WDT_INIT_INTERVAL_SET_ADD + 2,
	SM_8RELIND_MEM_WDT_RESET_COUNT_ADD = SM_8RELIND_MEM_WDT_INIT_INTERVAL_GET_ADD + 2,
	SM_8RELIND_MEM_WDT_CLEAR_RESET_COUNT_ADD = SM_8RELIND_MEM_WDT_RESET_COUNT_ADD + 2,
	SM_8RELIND_MEM_WDT_POWER_OFF_INTERVAL_SET_ADD,
	SM_8RELIND_MEM_WDT_POWER_OFF_INTERVAL_GET_ADD = SM_8RELIND_MEM_WDT_POWER_OFF_INTERVAL_SET_ADD + 4,
	SM_8RELIND_MODBUS_SETINGS_ADD = SM_8RELIND_MEM_WDT_POWER_OFF_INTERVAL_GET_ADD + 4, //5 bytes
	SM_8RELIND_MEM_RELAY_FAILSAFE_EN_ADD = SM_8RELIND_MODBUS_SETINGS_ADD + 5, //8 bits
	SM_8RELIND_MEM_RELAY_FAILSAFE_VAL_ADD = SM_8RELIND_MEM_RELAY_FAILSAFE_EN_ADD + 1, //8 bits

	SM_8RELIND_MEM_CPU_RESET = 0xaa,
	SM_8RELIND_MEM_REVISION_HW_MAJOR_ADD,
	SM_8RELIND_MEM_REVISION_HW_MINOR_ADD,
	SM_8RELIND_MEM_REVISION_MAJOR_ADD,
	SM_8RELIND_MEM_REVISION_MINOR_ADD,
	SM_8RELIND_MEM_LED_MODE = 254,
};

/*!
 * @brief SM_8RELIND class
 */
class SM_8RELIND
{
public:
	/*!
	 * @brief Class constructor.
	 * @param stack - stack level set from the DIP switches on the card [0..7]
	 * @param wire - I2C bus to use (default Wire)
	 */
	SM_8RELIND(uint8_t stack = 0, TwoWire *wire = &Wire);

	/*!
	 * @brief Check card presence and initialize the relay outputs.
	 * @param initWire - call wire->begin() first; pass false if you already
	 *        started the bus yourself (e.g. Wire.begin(sda, scl) on ESP32)
	 * @return Returns true if the card is detected
	 */
	bool begin(bool initWire = true);

	/*!
	 * @brief Return card existence status
	 * @return Returns true if the card is present
	 */
	bool isAlive();

	/*!
	 * @brief Set one relay state
	 * @param relay - relay number 1..8 as printed on the card
	 * @param val - the new state of the relay, true: energised
	 * @return Returns true if successful
	 */
	bool writeRelay(uint8_t relay, bool val);

	/*!
	 * @brief Write all relays state as an 8 bits bitmap (bit0 = relay 1)
	 * @param val - the bitmap of the relays states
	 * @return Returns true if successful
	 */
	bool writeRelay(uint8_t val);

	/*!
	 * @brief Read one relay state
	 * @param relay - relay number 1..8
	 * @return true if the relay is energised, false if off or on error
	 */
	bool readRelay(uint8_t relay);

	/*!
	 * @brief Read all relays state as an 8 bits bitmap (bit0 = relay 1)
	 * @return the bitmap [0..255] or -1 on error
	 */
	int readRelay();

	/*!
	 * @brief Enable/disable the failsafe state for one relay.
	 *        Requires a card firmware that supports failsafe.
	 * @param relay - relay number 1..8
	 * @param val - true: enabled
	 * @return Returns true if successful
	 */
	bool writeFailsafeEnable(uint8_t relay, bool val);

	/*!
	 * @brief Enable/disable the failsafe state for all relays as a bitmap
	 * @param val - bitmap, bit0 = relay 1
	 * @return Returns true if successful
	 */
	bool writeFailsafeEnable(uint8_t val);

	/*!
	 * @brief Read if the failsafe state is enabled for one relay
	 * @param relay - relay number 1..8
	 * @return true if enabled
	 */
	bool readFailsafeEnable(uint8_t relay);

	/*!
	 * @brief Read the failsafe enable bitmap
	 * @return bitmap [0..255] or -1 on error
	 */
	int readFailsafeEnable();

	/*!
	 * @brief Set the state one relay takes in failsafe condition
	 * @param relay - relay number 1..8
	 * @param val - true: energised
	 * @return Returns true if successful
	 */
	bool writeFailsafeState(uint8_t relay, bool val);

	/*!
	 * @brief Set the failsafe state for all relays as a bitmap
	 * @param val - bitmap, bit0 = relay 1
	 * @return Returns true if successful
	 */
	bool writeFailsafeState(uint8_t val);

	/*!
	 * @brief Read the failsafe state of one relay
	 * @param relay - relay number 1..8
	 * @return true if the relay is energised in failsafe condition
	 */
	bool readFailsafeState(uint8_t relay);

	/*!
	 * @brief Read the failsafe state bitmap
	 * @return bitmap [0..255] or -1 on error
	 */
	int readFailsafeState();

	/*!
	 * @brief Set the power LED mode
	 * @param mode - SM_8RELIND_LED_BLINK, SM_8RELIND_LED_ON or SM_8RELIND_LED_OFF
	 * @return Returns true if successful (older firmware may not support it)
	 */
	bool writePowerLedMode(uint8_t mode);

	/*!
	 * @brief Read the card firmware version
	 * @param major - pointer to store the major version
	 * @param minor - pointer to store the minor version
	 * @return Returns true if successful
	 */
	bool readFirmwareVersion(uint8_t *major, uint8_t *minor);

	/*!
	 * @brief Read the card CPU supply voltage
	 * @return voltage in volts, negative on error
	 */
	float readCpuVoltage();

	/*!
	 * @brief Read the card CPU temperature
	 * @return temperature in degrees Celsius, -273 on error
	 */
	int readCpuTemperature();

	/*!
	 * @brief Reload the card watchdog timer (must be called before the period expires)
	 * @return Returns true if successful
	 */
	bool wdtReload();

	/*!
	 * @brief Set the watchdog period
	 * @param period - seconds [1..65535]
	 * @return Returns true if successful
	 */
	bool wdtSetPeriod(uint16_t period);

	/*!
	 * @brief Read the watchdog period
	 * @return period in seconds or -1 on error
	 */
	long wdtGetPeriod();

	/*!
	 * @brief Set the watchdog initial period, loaded after power-up to give the host time to boot
	 * @param period - seconds [1..65535]
	 * @return Returns true if successful
	 */
	bool wdtSetInitPeriod(uint16_t period);

	/*!
	 * @brief Read the watchdog initial period
	 * @return period in seconds or -1 on error
	 */
	long wdtGetInitPeriod();

	/*!
	 * @brief Set how long the power stays off when the watchdog expires
	 * @param period - seconds [1..1048576]
	 * @return Returns true if successful
	 */
	bool wdtSetOffPeriod(uint32_t period);

	/*!
	 * @brief Read the watchdog power off period
	 * @return period in seconds or -1 on error
	 */
	long wdtGetOffPeriod();

	/*!
	 * @brief Read how many times the watchdog has reset the host
	 * @return reset count or -1 on error
	 */
	long wdtGetResetCount();

	/*!
	 * @brief Clear the watchdog reset counter
	 * @return Returns true if successful
	 */
	bool wdtClearResetCount();

	/*!
	 * @brief Write the RS485 port settings (the card works as a Modbus RTU slave)
	 * @param mode - 0: disabled, 1: Modbus RTU
	 * @param baud - [1200..921600]
	 * @param stopBits - 1 or 2
	 * @param parity - 0: none, 1: even, 2: odd
	 * @param address - Modbus slave address [1..255]
	 * @return Returns true if successful
	 */
	bool writeRS485Config(uint8_t mode, uint32_t baud, uint8_t stopBits,
		uint8_t parity, uint8_t address);

	/*!
	 * @brief Read the RS485 port settings
	 * @return Returns true if successful
	 */
	bool readRS485Config(uint8_t *mode, uint32_t *baud, uint8_t *stopBits,
		uint8_t *parity, uint8_t *address);

private:
	uint8_t _stack;
	uint8_t _hwAdd;
	bool _detected;
	TwoWire *_wire;
	bool writeRelayBit(uint8_t add, uint8_t relay, bool val);
	bool readRelayBit(uint8_t add, uint8_t relay);
	int readRelayMap(uint8_t add);
	bool writeRelayMap(uint8_t add, uint8_t val);
	int writeBuff(uint8_t add, uint8_t *buff, uint8_t size);
	int readBuff(uint8_t add, uint8_t *buff, uint8_t size);
	int writeByte(uint8_t add, uint8_t value);
	int writeWord(uint8_t add, uint16_t value);
	int writeDWord(uint8_t add, uint32_t value);
	int readByte(uint8_t add, uint8_t *value);
	int readWord(uint8_t add, uint16_t *value);
	int readDWord(uint8_t add, uint32_t *value);
};

#endif //__SM_8RELIND__
