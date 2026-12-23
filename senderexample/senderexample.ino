#include <RH_ASK.h>    
#include <SPI.h>    
#include <dht.h>

dht DHT;
#define DHT11_PIN 13


float humedad;
float temperatura; 

String Stringhumedad;
String Stringtemp;
String stringHumidTemp;

RH_ASK rf_driver;   // crea objeto para modulacion por ASK


void setup(){
    rf_driver.init();   // inicializa objeto con valores por defecto
     Serial.begin(9600);
}
 
void loop(){ 
    delay(2000); 
    int Verificar = DHT.read11(DHT11_PIN);
    humedad = DHT.humidity;
    
    temperatura = DHT.temperature;
    

     Stringhumedad = String(humedad);
     Stringtemp = String(temperatura);
     stringHumidTemp = Stringhumedad + "," + Stringtemp;
   
     static char *msg = stringHumidTemp.c_str();

     rf_driver.send((uint8_t *)msg, strlen(msg));
     rf_driver.waitPacketSent();
    
     delay(20000);
}
