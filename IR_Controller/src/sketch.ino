#include <IRremote.hpp>

#define pinoIR A0
#define led 2

bool estadoLed = false;

void setup() {
  Serial.begin(9600);
  pinMode(led, OUTPUT);
  IrReceiver.begin(pinoIR, true);
}

void loop() {
  if (IrReceiver.decode()) {
    uint16_t comando = IrReceiver.decodedIRData.command;
    if (!(IrReceiver.decodedIRData.flags & IRDATA_FLAGS_IS_REPEAT)) {
      Serial.print("HEX: 0x");
      Serial.print(comando, HEX);
      Serial.print(" | Tecla: ");
      traduzirTecla(comando);

      if(comando == 0xA2) {
        estadoLed = !estadoLed;
        digitalWrite(led, estadoLed);
        Serial.println(estadoLed ? "Led ligado" : "Led desligado");
      }
    }
    IrReceiver.resume();
  }
}

// Mapeamento das teclas feito no braço
void traduzirTecla(uint16_t cmd) {
  switch (cmd) {
    case 0xA2: Serial.println("POWER"); break;
    case 0xE2: Serial.println("MENU"); break;
    case 0x22: Serial.println("TEST"); break;
    case 0x02: Serial.println("+ (MAIS)"); break;
    case 0xC2: Serial.println("VOLTAR"); break;
    case 0xE0: Serial.println("ANTERIOR"); break;
    case 0xA8: Serial.println("PLAY"); break;
    case 0x90: Serial.println("PROXIMO"); break;
    case 0x68: Serial.println("0"); break;
    case 0x98: Serial.println("- (MENOS)"); break;
    case 0xB0: Serial.println("C"); break;
    case 0x30: Serial.println("1"); break;
    case 0x18: Serial.println("2"); break;
    case 0x7A: Serial.println("3"); break;
    case 0x10: Serial.println("4"); break;
    case 0x38: Serial.println("5"); break;
    case 0x5A: Serial.println("6"); break;
    case 0x42: Serial.println("7"); break;
    case 0x4A: Serial.println("8"); break;
    case 0x52: Serial.println("9"); break;
    default:   Serial.println("Desconhecida"); break;
  }
}
