// Transmisor RF 433 MHz (VirtualWire) + lectura DHT11
#include <VirtualWire.h>
#include <dht.h>

#define dhtPin 12
#define txPowerPin 8

dht DHT;

char msg0[4];
char msg1[4];

int tem = 0;
int hum = 0;

void setup() {
  pinMode(txPowerPin, OUTPUT);
  digitalWrite(txPowerPin, LOW);
  vw_setup(4800);
  vw_set_tx_pin(9);
}

void loop() {
  digitalWrite(txPowerPin, HIGH);
  DHT.read11(dhtPin);
  hum = (int)DHT.humidity;
  tem = (int)DHT.temperature;
  itoa(hum, msg1, 10);
  itoa(tem, msg0, 10);
  strcat(msg0, msg1);
  vw_send((uint8_t *)msg0, strlen(msg0));
  vw_wait_tx();

  digitalWrite(txPowerPin, LOW);
  delay(5000);
}