#include "SM_8RELIND.h"

#define SM_8RELIND_OK 0

// Relay number (bit position) to I/O port bit, from 8relind-rpi relay.c
static const uint8_t relayMaskRemap[SM_8RELIND_RELAY_CH_NO] =
	{0x01, 0x04, 0x40, 0x10, 0x20, 0x80, 0x08, 0x02};
static const uint8_t relayChRemap[SM_8RELIND_RELAY_CH_NO] =
	{0, 2, 6, 4, 5, 7, 3, 1};

static uint8_t relayToIO(uint8_t relay)
{
	uint8_t val = 0;
	for (uint8_t i = 0; i < SM_8RELIND_RELAY_CH_NO; i++)
	{
		if ((relay & (1 << i)) != 0)
			val |= relayMaskRemap[i];
	}
	return val;
}

static uint8_t IOToRelay(uint8_t io)
{
	uint8_t val = 0;
	for (uint8_t i = 0; i < SM_8RELIND_RELAY_CH_NO; i++)
	{
		if ((io & relayMaskRemap[i]) != 0)
			val |= 1 << i;
	}
	return val;
}

SM_8RELIND::SM_8RELIND(uint8_t stack, TwoWire *wire)
{
	if (stack > 7)
		stack = 7;
	_stack = stack;
	_hwAdd = SM_8RELIND_HW_I2C_BASE_ADD + (stack ^ 0x07);
	_detected = false;
	_wire = wire;
}

bool SM_8RELIND::begin(bool initWire)
{
	uint8_t value = 0;

	if (initWire)
		_wire->begin();
	_detected = false;
	_hwAdd = SM_8RELIND_HW_I2C_BASE_ADD + (_stack ^ 0x07);
	if (SM_8RELIND_OK != readByte(SM_8RELIND_CFG_REG_ADD, &value))
	{
		_hwAdd = SM_8RELIND_HW_I2C_ALTERNATE_BASE_ADD + (_stack ^ 0x07);
		if (SM_8RELIND_OK != readByte(SM_8RELIND_CFG_REG_ADD, &value))
			return false;
	}
	if (value != 0) // non initialized I/O expander
	{
		// put all pins in 0-logic state, then make all pins outputs
		if (SM_8RELIND_OK != writeByte(SM_8RELIND_OUTPORT_REG_ADD, 0))
			return false;
		if (SM_8RELIND_OK != writeByte(SM_8RELIND_CFG_REG_ADD, 0))
			return false;
	}
	_detected = true;
	return true;
}

bool SM_8RELIND::isAlive()
{
	return _detected;
}

bool SM_8RELIND::writeRelayBit(uint8_t add, uint8_t relay, bool val)
{
	uint8_t rVal = 0;
	uint8_t readAdd = add;

	if (relay > SM_8RELIND_RELAY_CH_NO || relay == 0)
		return false;
	// relay outputs are read back from the input port
	if (add == SM_8RELIND_OUTPORT_REG_ADD)
		readAdd = SM_8RELIND_INPORT_REG_ADD;
	if (SM_8RELIND_OK != readByte(readAdd, &rVal))
		return false;
	if (val)
		rVal |= 1 << relayChRemap[relay - 1];
	else
		rVal &= ~(1 << relayChRemap[relay - 1]);
	return SM_8RELIND_OK == writeByte(add, rVal);
}

bool SM_8RELIND::readRelayBit(uint8_t add, uint8_t relay)
{
	uint8_t rVal = 0;

	if (relay > SM_8RELIND_RELAY_CH_NO || relay == 0)
		return false;
	if (SM_8RELIND_OK != readByte(add, &rVal))
		return false;
	return (rVal & (1 << relayChRemap[relay - 1])) != 0;
}

int SM_8RELIND::readRelayMap(uint8_t add)
{
	uint8_t rVal = 0;

	if (SM_8RELIND_OK != readByte(add, &rVal))
		return -1;
	return IOToRelay(rVal);
}

bool SM_8RELIND::writeRelayMap(uint8_t add, uint8_t val)
{
	return SM_8RELIND_OK == writeByte(add, relayToIO(val));
}

bool SM_8RELIND::writeRelay(uint8_t relay, bool val)
{
	return writeRelayBit(SM_8RELIND_OUTPORT_REG_ADD, relay, val);
}

bool SM_8RELIND::writeRelay(uint8_t val)
{
	return writeRelayMap(SM_8RELIND_OUTPORT_REG_ADD, val);
}

bool SM_8RELIND::readRelay(uint8_t relay)
{
	return readRelayBit(SM_8RELIND_INPORT_REG_ADD, relay);
}

int SM_8RELIND::readRelay()
{
	return readRelayMap(SM_8RELIND_INPORT_REG_ADD);
}

bool SM_8RELIND::writeFailsafeEnable(uint8_t relay, bool val)
{
	return writeRelayBit(SM_8RELIND_MEM_RELAY_FAILSAFE_EN_ADD, relay, val);
}

bool SM_8RELIND::writeFailsafeEnable(uint8_t val)
{
	return writeRelayMap(SM_8RELIND_MEM_RELAY_FAILSAFE_EN_ADD, val);
}

bool SM_8RELIND::readFailsafeEnable(uint8_t relay)
{
	return readRelayBit(SM_8RELIND_MEM_RELAY_FAILSAFE_EN_ADD, relay);
}

int SM_8RELIND::readFailsafeEnable()
{
	return readRelayMap(SM_8RELIND_MEM_RELAY_FAILSAFE_EN_ADD);
}

bool SM_8RELIND::writeFailsafeState(uint8_t relay, bool val)
{
	return writeRelayBit(SM_8RELIND_MEM_RELAY_FAILSAFE_VAL_ADD, relay, val);
}

bool SM_8RELIND::writeFailsafeState(uint8_t val)
{
	return writeRelayMap(SM_8RELIND_MEM_RELAY_FAILSAFE_VAL_ADD, val);
}

bool SM_8RELIND::readFailsafeState(uint8_t relay)
{
	return readRelayBit(SM_8RELIND_MEM_RELAY_FAILSAFE_VAL_ADD, relay);
}

int SM_8RELIND::readFailsafeState()
{
	return readRelayMap(SM_8RELIND_MEM_RELAY_FAILSAFE_VAL_ADD);
}

bool SM_8RELIND::writePowerLedMode(uint8_t mode)
{
	if (mode > SM_8RELIND_LED_OFF)
		return false;
	return SM_8RELIND_OK == writeByte(SM_8RELIND_MEM_LED_MODE, mode);
}

bool SM_8RELIND::readFirmwareVersion(uint8_t *major, uint8_t *minor)
{
	uint8_t buff[2];

	if (major == NULL || minor == NULL)
		return false;
	if (SM_8RELIND_OK != readBuff(SM_8RELIND_MEM_REVISION_MAJOR_ADD, buff, 2))
		return false;
	*major = buff[0];
	*minor = buff[1];
	return true;
}

float SM_8RELIND::readCpuVoltage()
{
	uint16_t val = 0;

	if (SM_8RELIND_OK != readWord(SM_8RELIND_MEM_DIAG_3V3_MV_ADD, &val))
		return -1;
	return val / 1000.0;
}

int SM_8RELIND::readCpuTemperature()
{
	uint8_t val = 0;

	if (SM_8RELIND_OK != readByte(SM_8RELIND_MEM_DIAG_TEMPERATURE_ADD, &val))
		return -273;
	return val;
}

bool SM_8RELIND::wdtReload()
{
	return SM_8RELIND_OK
		== writeByte(SM_8RELIND_MEM_WDT_RESET_ADD, SM_8RELIND_WDT_RESET_SIGNATURE);
}

bool SM_8RELIND::wdtSetPeriod(uint16_t period)
{
	if (period == 0)
		return false;
	return SM_8RELIND_OK == writeWord(SM_8RELIND_MEM_WDT_INTERVAL_SET_ADD, period);
}

long SM_8RELIND::wdtGetPeriod()
{
	uint16_t val = 0;

	if (SM_8RELIND_OK != readWord(SM_8RELIND_MEM_WDT_INTERVAL_GET_ADD, &val))
		return -1;
	return val;
}

bool SM_8RELIND::wdtSetInitPeriod(uint16_t period)
{
	if (period == 0)
		return false;
	return SM_8RELIND_OK
		== writeWord(SM_8RELIND_MEM_WDT_INIT_INTERVAL_SET_ADD, period);
}

long SM_8RELIND::wdtGetInitPeriod()
{
	uint16_t val = 0;

	if (SM_8RELIND_OK != readWord(SM_8RELIND_MEM_WDT_INIT_INTERVAL_GET_ADD, &val))
		return -1;
	return val;
}

bool SM_8RELIND::wdtSetOffPeriod(uint32_t period)
{
	if (period == 0 || period > SM_8RELIND_WDT_MAX_OFF_INTERVAL_S)
		return false;
	return SM_8RELIND_OK
		== writeDWord(SM_8RELIND_MEM_WDT_POWER_OFF_INTERVAL_SET_ADD, period);
}

long SM_8RELIND::wdtGetOffPeriod()
{
	uint32_t val = 0;

	if (SM_8RELIND_OK
		!= readDWord(SM_8RELIND_MEM_WDT_POWER_OFF_INTERVAL_GET_ADD, &val))
		return -1;
	return (long)val;
}

long SM_8RELIND::wdtGetResetCount()
{
	uint16_t val = 0;

	if (SM_8RELIND_OK != readWord(SM_8RELIND_MEM_WDT_RESET_COUNT_ADD, &val))
		return -1;
	return val;
}

bool SM_8RELIND::wdtClearResetCount()
{
	return SM_8RELIND_OK
		== writeByte(SM_8RELIND_MEM_WDT_CLEAR_RESET_COUNT_ADD,
			SM_8RELIND_WDT_RESET_COUNT_SIGNATURE);
}

/*
 * The card stores the settings as a packed 5 byte bit-field structure:
 * baud:24, mode:4, parity:2, stopBits:2, address:8 (LSB first).
 * It is packed by hand so it does not depend on the compiler bit-field layout.
 */
bool SM_8RELIND::writeRS485Config(uint8_t mode, uint32_t baud, uint8_t stopBits,
	uint8_t parity, uint8_t address)
{
	uint8_t buff[5];

	if (baud > 921600 || baud < 1200)
		return false;
	if (mode > 1)
		return false;
	if (stopBits < 1 || stopBits > 2)
		return false;
	if (parity > 2)
		return false;
	if (address < 1)
		return false;
	buff[0] = (uint8_t)(baud & 0xff);
	buff[1] = (uint8_t)((baud >> 8) & 0xff);
	buff[2] = (uint8_t)((baud >> 16) & 0xff);
	buff[3] = (mode & 0x0f) | ((parity & 0x03) << 4) | ((stopBits & 0x03) << 6);
	buff[4] = address;
	return SM_8RELIND_OK == writeBuff(SM_8RELIND_MODBUS_SETINGS_ADD, buff, 5);
}

bool SM_8RELIND::readRS485Config(uint8_t *mode, uint32_t *baud,
	uint8_t *stopBits, uint8_t *parity, uint8_t *address)
{
	uint8_t buff[5];

	if (mode == NULL || baud == NULL || stopBits == NULL || parity == NULL
		|| address == NULL)
		return false;
	if (SM_8RELIND_OK != readBuff(SM_8RELIND_MODBUS_SETINGS_ADD, buff, 5))
		return false;
	*baud = (uint32_t)buff[0] | ((uint32_t)buff[1] << 8)
		| ((uint32_t)buff[2] << 16);
	*mode = buff[3] & 0x0f;
	*parity = (buff[3] >> 4) & 0x03;
	*stopBits = (buff[3] >> 6) & 0x03;
	*address = buff[4];
	return true;
}

/*
 ***************** I2C access functions ****************************
 * Multi-byte values are little endian, as on the card.
 */
int SM_8RELIND::writeBuff(uint8_t add, uint8_t *buff, uint8_t size)
{
	_wire->beginTransmission(_hwAdd);
	_wire->write(add);
	for (uint8_t i = 0; i < size; i++)
		_wire->write(buff[i]);
	return _wire->endTransmission();
}

int SM_8RELIND::readBuff(uint8_t add, uint8_t *buff, uint8_t size)
{
	if (buff == NULL)
		return -1;
	_wire->beginTransmission(_hwAdd);
	_wire->write(add);
	if (_wire->endTransmission() != 0)
		return -1;
	_wire->requestFrom(_hwAdd, size);
	if (_wire->available() < size)
		return -1;
	for (uint8_t i = 0; i < size; i++)
		buff[i] = _wire->read();
	return 0;
}

int SM_8RELIND::writeByte(uint8_t add, uint8_t value)
{
	return writeBuff(add, &value, 1);
}

int SM_8RELIND::writeWord(uint8_t add, uint16_t value)
{
	uint8_t buff[2];

	buff[0] = (uint8_t)(value & 0xff);
	buff[1] = (uint8_t)(value >> 8);
	return writeBuff(add, buff, 2);
}

int SM_8RELIND::writeDWord(uint8_t add, uint32_t value)
{
	uint8_t buff[4];

	for (uint8_t i = 0; i < 4; i++)
		buff[i] = (uint8_t)((value >> (8 * i)) & 0xff);
	return writeBuff(add, buff, 4);
}

int SM_8RELIND::readByte(uint8_t add, uint8_t *value)
{
	return readBuff(add, value, 1);
}

int SM_8RELIND::readWord(uint8_t add, uint16_t *value)
{
	uint8_t buff[2];

	if (value == NULL)
		return -1;
	if (0 != readBuff(add, buff, 2))
		return -1;
	*value = (uint16_t)buff[0] | ((uint16_t)buff[1] << 8);
	return 0;
}

int SM_8RELIND::readDWord(uint8_t add, uint32_t *value)
{
	uint8_t buff[4];

	if (value == NULL)
		return -1;
	if (0 != readBuff(add, buff, 4))
		return -1;
	*value = (uint32_t)buff[0] | ((uint32_t)buff[1] << 8)
		| ((uint32_t)buff[2] << 16) | ((uint32_t)buff[3] << 24);
	return 0;
}
