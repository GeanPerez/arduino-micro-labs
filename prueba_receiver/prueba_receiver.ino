#include <RH_ASK.h>
#include <SPI.h>

RH_ASK rf_driver;

void setup() {
  // put your setup code here, to run once:
  rf_driver.init();
  Serial.begin(9600);
}

void loop() {
 uint8_t buf[4];
 uint8_t buflen = sizeof(buf);

 if (rf_driver.recv(buf, &buflen))
 {
  Serial.println("Message Received: ");
  Serial.println((char*)buf);
 }
}
