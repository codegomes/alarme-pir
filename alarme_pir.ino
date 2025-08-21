/*
  Alarme com Sensor de Movimento (PIR) + LCD 16x2 + LED + Buzzer
  --------------------------------------------------------------
  Funcionalidades:
    - Detecta movimento via sensor PIR (HC-SR501)
    - Quando detecta: LED aceso, buzzer toca, LCD mostra "Movimento Detectado!"
    - Quando não detecta: LCD mostra "Área Segura"
    - Mensagens também no Serial Monitor (9600 baud)

  Conexões:
    - PIR (HC-SR501) -> Sinal no pino 8 (5V e GND conforme módulo)
    - LED -> pino 7 (usar resistor de 220 Ω em série)
    - Buzzer -> pino 6
    - LCD 16x2 -> RS=12, E=11, D4=5, D5=4, D6=3, D7=2

  Autor: Vitor Barcelos (codegomes) + ChatGPT
  Licença: MIT
*/

#include <LiquidCrystal.h>

// Pinos do LCD: RS, E, D4, D5, D6, D7
LiquidCrystal lcd(12, 11, 5, 4, 3, 2);

// Pinos dos atuadores/sensores
const int PIR_PIN    = 8;
const int LED_PIN    = 7;
const int BUZZER_PIN = 6;

// Parâmetros do buzzer
const int BUZZER_FREQ_HZ = 1000; // frequência do tom
const int BEEP_ON_MS     = 120;
const int BEEP_OFF_MS    = 80;

// Controle de estado para evitar ficar atualizando LCD/Serial a cada loop
bool movimentoAnterior = false;
unsigned long ultimaAlternanciaBuzzer = 0;
bool buzzerLigado = false;

void setup() {
  pinMode(PIR_PIN, INPUT);         // HC-SR501 já tem sua própria eletrônica interna
  pinMode(LED_PIN, OUTPUT);
  pinMode(BUZZER_PIN, OUTPUT);

  Serial.begin(9600);

  lcd.begin(16, 2);
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Alarme PIR");
  lcd.setCursor(0, 1);
  lcd.print("Inicializando...");
  delay(1200);
  lcd.clear();

  mostrarEstadoSeguro();
}

void loop() {
  int leituraPIR = digitalRead(PIR_PIN);
  bool movimento = (leituraPIR == HIGH);

  // Se o estado mudou, atualiza LCD e Serial uma vez
  if (movimento != movimentoAnterior) {
    movimentoAnterior = movimento;
    if (movimento) {
      Serial.println("Movimento detectado!");
      mostrarEstadoAlerta();
    } else {
      Serial.println("Area segura.");
      pararAlarme();
      mostrarEstadoSeguro();
    }
  }

  // Enquanto houver movimento, toca o alarme (beep intermitente) e LED aceso
  if (movimento) {
    digitalWrite(LED_PIN, HIGH);

    unsigned long agora = millis();
    if (agora - ultimaAlternanciaBuzzer >= (buzzerLigado ? BEEP_ON_MS : BEEP_OFF_MS)) {
      ultimaAlternanciaBuzzer = agora;
      buzzerLigado = !buzzerLigado;
      if (buzzerLigado) {
        tone(BUZZER_PIN, BUZZER_FREQ_HZ);
      } else {
        noTone(BUZZER_PIN);
      }
    }
  } else {
    // Sem movimento: tudo desligado
    digitalWrite(LED_PIN, LOW);
    noTone(BUZZER_PIN);
  }

  // Pequeno atraso para estabilidade de leitura
  delay(10);
}

void mostrarEstadoSeguro() {
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Area Segura");
  lcd.setCursor(0, 1);
  lcd.print("Aguardando...");
}

void mostrarEstadoAlerta() {
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Movimento");
  lcd.setCursor(0, 1);
  lcd.print("Detectado!");
}

void pararAlarme() {
  digitalWrite(LED_PIN, LOW);
  noTone(BUZZER_PIN);
  buzzerLigado = false;
}