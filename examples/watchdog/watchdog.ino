/*
  Watchdog, failsafe and diagnostics example for Sequent Microsystems Eight Relays 4A/120V HAT
    -->https://github.com/SequentMicrosystems/Sequent-8relind-Library

  The card has a watchdog timer. If it is not reloaded within the period, the card
  cuts the power it supplies to the host for the "off period", then restores it.
  This example sets the watchdog period, reloads it regularly and prints the
  card diagnostics. See the relays example for the wiring options.
*/
#include <SM_8RELIND.h>

SM_8RELIND card(0);

void setup() {
  Serial.begin(115200);
  delay(2000);

  if (!card.begin()) {
    Serial.println("Eight Relays card NOT detected!");
    return;
  }
  Serial.print("CPU voltage: ");
  Serial.print(card.readCpuVoltage());
  Serial.print(" V, temperature: ");
  Serial.print(card.readCpuTemperature());
  Serial.println(" C");

  card.wdtSetPeriod(30);   // reload at least every 30 s
  Serial.print("Watchdog period: ");
  Serial.print(card.wdtGetPeriod());
  Serial.print(" s, resets so far: ");
  Serial.println(card.wdtGetResetCount());

  // relay 1 turns on and the others off when the card enters failsafe
  card.writeFailsafeEnable((uint8_t)0xff);
  card.writeFailsafeState((uint8_t)0x01);
}

void loop() {
  if (card.isAlive()) {
    card.wdtReload();
  }
  delay(10000);
}
