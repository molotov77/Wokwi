#include <IRremote.hpp>
#include <Servo.h>

#define IR_USE_AVR_TIMER2
#define PINO_IR A0
#define PINO_LED 2
#define PINO_SERVO 9

Servo meuServo;
const int ANGULO = 20;
bool ligado = false;

void setup() {
  Serial.begin(9600);
  IrReceiver.begin(PINO_IR);
  pinMode(PINO_LED, OUTPUT);
  digitalWrite(PINO_LED, LOW);
}

void loop() {
  if (IrReceiver.decode()) {
    uint16_t comando = IrReceiver.decodedIRData.command;

    if (!(IrReceiver.decodedIRData.flags & IRDATA_FLAGS_IS_REPEAT)) {

      if (comando == 0xA2) {
        // POWER: alterna LED e servo
        ligado = !ligado;
        digitalWrite(PINO_LED, ligado);

        if (ligado) {
          meuServo.attach(PINO_SERVO);
          meuServo.write(0);
          Serial.println("Ligado");
        } else {
          meuServo.write(0);
          delay(300);
          meuServo.detach();
          Serial.println("Desligado");
        }

      } else {
        int numero = obterNumero(comando);
        if (numero != -1) {
          if (ligado) {
            meuServo.write(numero * ANGULO);
            Serial.print("Angulo: ");
            Serial.println(numero * ANGULO);

            digitalWrite(PINO_LED, LOW);
            delay(200);
            digitalWrite(PINO_LED, HIGH);
          } else {
            Serial.println("Ligue o sistema primeiro");
          }
        }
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