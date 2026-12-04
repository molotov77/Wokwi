#define IR_USE_AVR_TIMER2
#include <IRremote.hpp>
#include <Servo.h>

#define PINO_IR A0
#define PINO_SERVO 9

Servo meuServo;
const int ANGULO = 20;

void setup() {
  Serial.begin(9600);
  IrReceiver.begin(PINO_IR);
  meuServo.attach(PINO_SERVO);
  meuServo.write(0);
}

void loop() {
  if (IrReceiver.decode()) {
    uint16_t comando = IrReceiver.decodedIRData.command;
    if (!(IrReceiver.decodedIRData.flags & IRDATA_FLAGS_IS_REPEAT)) {
      int numero = obterNumero(comando);
      if (numero != -1) {
        meuServo.write(numero * ANGULO);
        Serial.print("Angulo: ");
        Serial.println(numero * ANGULO);
      }
    }
    IrReceiver.resume();
  }
}

int obterNumero(uint16_t cmd) {
  switch (cmd) {
    case 0x68: return 0;
    case 0x30: return 1;
    case 0x18: return 2;
    case 0x7A: return 3;
    case 0x10: return 4;
    case 0x38: return 5;
    case 0x5A: return 6;
    case 0x42: return 7;
    case 0x4A: return 8;
    case 0x52: return 9;
    case 0xE0: return 0; // ANTERIOR
    case 0x90: return 9; // PROXIMO
    default:   return -1;
  }
}
