# 🔔 Alarme com Sensor de Movimento (PIR) – Arduino + LCD + LED + Buzzer

Sistema de alarme que **detecta movimento** com o sensor **PIR (HC-SR501)** e aciona **LED** e **buzzer**.
O status é exibido no **LCD 16x2** e no **Monitor Serial**. Perfeito para portfólios didáticos e projetos de automação residencial.

## ✨ Funcionalidades
- Detecta movimento via PIR
- Quando há movimento: LED acende e buzzer toca em pulsos, LCD mostra **“Movimento Detectado!”**
- Sem movimento: LCD mostra **“Área Segura”**
- Mensagens no Serial Monitor (9600 baud)

## 🧰 Componentes
- 1x Arduino UNO (ou compatível)
- 1x Sensor PIR **HC-SR501**
- 1x LCD 16x2
- 1x LED vermelho + resistor **220 Ω**
- 1x Buzzer
- Jumpers

## 🪛 Ligações (Wiring)
| Componente | Pino Arduino |
|-----------:|:------------:|
| PIR (sinal) | **8** |
| LED (com 220 Ω) | **7** |
| Buzzer | **6** |
| LCD RS | **12** |
| LCD E | **11** |
| LCD D4 | **5** |
| LCD D5 | **4** |
| LCD D6 | **3** |
| LCD D7 | **2** |

> **Obs.:** Conectar **VCC** e **GND** de cada módulo corretamente. O HC-SR501 opera em 5V.

## 🔌 Esquemático do Circuito
![Esquemático](circuito.png)

## 🚀 Como usar
1. Abra `alarme_pir.ino` no **Arduino IDE**.
2. Carregue para o Arduino.
3. Abra o **Serial Monitor** em **9600 baud**.
4. Mova-se em frente ao sensor e veja o LED/buzzer/LCD reagirem.

## ⚙️ Ajustes e Dicas
- No módulo **HC-SR501**, você pode ajustar a **sensibilidade** e o **tempo de retenção** via trimpots.
- Para reduzir falsos positivos, evite apontar o sensor para janelas/sol direto.
- Edite `BUZZER_FREQ_HZ`, `BEEP_ON_MS` e `BEEP_OFF_MS` no código para personalizar o alerta.

## 📂 Estrutura do Projeto
```
alarme-pir/
├── alarme_pir.ino
├── circuito.png
└── README.md
```

## 🧪 Teste Rápido
- Sem movimento: LCD “Área Segura”, LED apagado e buzzer mudo.
- Com movimento: LCD “Movimento Detectado!”, LED aceso e buzzer em “beeps”.

## 📝 Licença
Este projeto é disponibilizado sob a licença **MIT**. Sinta-se livre para usar e modificar.