/*
  Controle de 2 Servos + 2 LEDs via Serial
  Comunicação: 9600 bps
  Comandos: "1,90"  -> servo 1 para 90°
            "2,45"  -> servo 2 para 45°
  Os LEDs acendem quando o ângulo > 0 (indicam que o servo está ativo).
*/

#include <Servo.h>

// Definição dos pinos
#define SERVO1_PIN  9
#define SERVO2_PIN  10
#define LED1_PIN    3
#define LED2_PIN    5

Servo servo1;
Servo servo2;

int angulo1 = 0;
int angulo2 = 0;

void setup() {
  Serial.begin(9600);
  
  servo1.attach(SERVO1_PIN);
  servo2.attach(SERVO2_PIN);
  
  pinMode(LED1_PIN, OUTPUT);
  pinMode(LED2_PIN, OUTPUT);
  
  // Inicia servos em 0° e LEDs apagados
  servo1.write(0);
  servo2.write(0);
  digitalWrite(LED1_PIN, LOW);
  digitalWrite(LED2_PIN, LOW);
  
  // Pequeno delay para estabilização
  delay(100);
  
  Serial.println("Sistema pronto!");
}

void loop() {
  // Verifica se há dados disponíveis na Serial
  if (Serial.available() > 0) {
    String comando = Serial.readStringUntil('\n');
    comando.trim();  // remove espaços e quebras de linha
    
    if (comando.length() > 0) {
      // Formato esperado: "servo,angulo"  ex: "1,90"
      int separador = comando.indexOf(',');
      if (separador != -1) {
        String parteServo = comando.substring(0, separador);
        String parteAngulo = comando.substring(separador + 1);
        
        int servo = parteServo.toInt();
        int angulo = parteAngulo.toInt();
        
        // Limita ângulo entre 0 e 180
        angulo = constrain(angulo, 0, 180);
        
        // Executa comando
        if (servo == 1) {
          angulo1 = angulo;
          servo1.write(angulo1);
          // LED acende se ângulo > 0
          digitalWrite(LED1_PIN, (angulo1 > 0) ? HIGH : LOW);
          // Envia confirmação de volta (opcional)
          Serial.print("1,");
          Serial.println(angulo1);
        } 
        else if (servo == 2) {
          angulo2 = angulo;
          servo2.write(angulo2);
          digitalWrite(LED2_PIN, (angulo2 > 0) ? HIGH : LOW);
          Serial.print("2,");
          Serial.println(angulo2);
        }
        else {
          // Comando inválido
          Serial.println("ERRO: servo inválido");
        }
      } else {
        Serial.println("ERRO: formato inválido (use servo,angulo)");
      }
    }
  }
}