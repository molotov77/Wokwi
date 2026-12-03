#include <IRremote.h>

#define pinoIR A0
#define led 2

bool estadoLed = false;

void setup() {
  Serial.begin(9600);
  pinMode(pinoIR, INPUT);
  pinMode(led, OUTPUT);
  IrReceiver.begin(pinoIR, true);
}

void loop() {
  if (IrReceiver.decode()) {
    uint16_t comando = IrReceiver.decodedIRData.command;
    if (!(IrReceiver.decodedIRData.flags & IRDATA_FLAGS_IS_REPEAT)) {
      if(comando == 0xA2) {
        estadoLed = !estadoLed;
        digitalWrite(led, estadoLed);
      }
      Serial.println(estadoLed ? "Led ligado" : "Led desligado");
    }
    
    IrReceiver.resume();
  }
}
