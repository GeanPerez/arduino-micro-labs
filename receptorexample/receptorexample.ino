#include <RH_ASK.h>    
#include <SPI.h>    

String humedad;
String temperatura;
String valorRecibidoString;

RH_ASK rf_driver;   
 
void setup(){
    rf_driver.init();  
    Serial.begin(9600);    
}
void loop(){
    uint8_t MenAlmacenamiento[11];      
    uint8_t MenAlmacenamientoLong = sizeof(MenAlmacenamiento);
    if (rf_driver.recv(MenAlmacenamiento, &MenAlmacenamientoLong)) // si existen datos correctos recibidos
    {
      valorRecibidoString = String((char*)MenAlmacenamiento);
     
      for  (int i = 0; i < valorRecibidoString.length(); i++) {
        if (valorRecibidoString.substring(i, i+1) ==","){
          humedad = valorRecibidoString.substring(0, i);
          temperatura = valorRecibidoString.substring(i+1);
          
          break;    
        }
      }
    Serial.print("La temperatura actual es: "); 
    Serial.println(temperatura);
    Serial.print("La humedad actual es: ");
    Serial.println(humedad);
    delay(2000);
 }
  
}
