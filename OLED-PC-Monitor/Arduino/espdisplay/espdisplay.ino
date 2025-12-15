#include <Arduino.h>
#include <U8g2lib.h>
#include <Wire.h>

// CONFIGURAÇÃO DA TELA
// configuração da placa esp8266: SCL=12 e SDA=14
U8G2_SSD1306_128X64_NONAME_F_SW_I2C u8g2(U8G2_R0, 12, 14, U8X8_PIN_NONE);

// Estados do Robô
enum Estado { OCIOSO, DIGITANDO, MOVENDO };
Estado estadoAtual = OCIOSO;

unsigned long ultimoComando = 0; // Para saber quando voltar a dormir
unsigned long ultimoPisco = 0;   // Para controlar o piscar dos olhos
bool olhosFechados = false;

void setup() {
  Serial.begin(115200); // Tem que ser igual ao BAUD_RATE do Python
  u8g2.begin();
  u8g2.setContrast(255); // Brilho máximo
}

// DESENHO: OCIOSO
void desenharOcioso() {
  // Lógica do Pisco (Aleatório entre 2 e 4 segundos)
  if (millis() - ultimoPisco > 3000) {
     olhosFechados = true;
     // Fica de olho fechado por 200ms
     if (millis() - ultimoPisco > 3200) { 
       olhosFechados = false;
       ultimoPisco = millis();
     }
  }

  if (olhosFechados) {
    // Linha reta (Olho fechado)
    u8g2.drawBox(30, 35, 20, 2); // Esq
    u8g2.drawBox(78, 35, 20, 2); // Dir
  } else {
    // Quadrados arredondados (Olhos abertos)
    u8g2.drawRBox(30, 25, 20, 20, 4); // Esq
    u8g2.drawRBox(78, 25, 20, 20, 4); // Dir
    
    // Pupila (brilho)
    u8g2.setDrawColor(0); // Cor preta
    u8g2.drawBox(42, 29, 4, 4);
    u8g2.drawBox(90, 29, 4, 4);
    u8g2.setDrawColor(1); // Volta para branco
  }
  
  // Boca pequena séria
  u8g2.drawBox(60, 55, 8, 2);
}

// DESENHO: MOVENDO (Olha para o lado)
void desenharMovendo() {
  // Olhos redondos grandes 
  u8g2.drawDisc(40, 35, 11, U8G2_DRAW_ALL); 
  u8g2.drawDisc(88, 35, 11, U8G2_DRAW_ALL); 
  
  // Pupilas olhando para a direita (seguindo o mouse)
  u8g2.setDrawColor(0);
  u8g2.drawDisc(46, 35, 4, U8G2_DRAW_ALL); 
  u8g2.drawDisc(94, 35, 4, U8G2_DRAW_ALL);
  u8g2.setDrawColor(1);

  // Boca em "O"
  u8g2.drawCircle(64, 55, 3, U8G2_DRAW_ALL);
}

// DESENHO: DIGITANDO 
void desenharDigitando() {
  // Olhos felizes 
  // Olho Esq
  u8g2.drawLine(30, 35, 40, 25);
  u8g2.drawLine(40, 25, 50, 35);
  
  // Olho Dir
  u8g2.drawLine(78, 35, 88, 25);
  u8g2.drawLine(88, 25, 98, 35);

  // Boca Sorrindo 
  u8g2.drawCircle(64, 50, 6, U8G2_DRAW_LOWER_LEFT | U8G2_DRAW_LOWER_RIGHT);
}

void loop() {
  // 1. CONFIGURAÇÂO DO PYTHON
  if (Serial.available() > 0) {
    char cmd = Serial.read();
    
    // Se receber 'M' (Mouse)
    if (cmd == 'M') {
      estadoAtual = MOVENDO;
      ultimoComando = millis();
    } 
    // Se receber 'D' (Digitando/Teclado)
    else if (cmd == 'D') {
      estadoAtual = DIGITANDO;
      ultimoComando = millis();
    }
  }

  // TEMPO DE VOLTAR A DORMIR
  // Se passar 1 segundo (1000ms) sem receber nada, volta para OCIOSO
  if (millis() - ultimoComando > 1000 && estadoAtual != OCIOSO) {
    estadoAtual = OCIOSO;
  }

  // DESENHAR NA TELA
  u8g2.clearBuffer();
  
  // Switch para escolher qual rosto desenhar
  switch (estadoAtual) {
    case OCIOSO:    desenharOcioso(); break;
    case MOVENDO:   desenharMovendo(); break;
    case DIGITANDO: desenharDigitando(); break;
  }
  
  u8g2.sendBuffer();
}