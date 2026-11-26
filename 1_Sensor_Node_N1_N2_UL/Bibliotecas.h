
//=======================================================================
// 1 - Bibliotecas
//=======================================================================

// Bibliotecas comuns para os Hardwares ESP32 e NodeMCU

#include <SPI.h>  // A SPI é usada para conectar o Módulo de Processamento ao RFM95
#include <LoRa.h> // Biblioteca do Módulo de Rádio LoRa RFM95W
// Para ESP32
#include <Arduino.h> // Biblioteca nativa do ESP32

//=======================================================================
// 2 - Mapeamento dos Pinos
//=======================================================================


#if defined(JVTECH_ESP32)
  // ============= Pinagem na placa da JVTECH da ligação do RFM95 com o ESP32
  #define SCK_PIN   18 // JVtech 18 // PKLoRa 5
  #define MISO_PIN  19
  #define MOSI_PIN  23 // JVtech 23 // PKLoRa 27
  #define NSS_PIN   5  // JVtech 5  // PKLoRa 18
  #define RST_PIN   14
  #define DIO0_PIN  26
  #define DIO1_PIN  13 // JVtech 13 // PKLoRa 35

  // ============= CAMADA DE APLICAÇÃO
  // Pinos dos LEDs  
  #define PIN_RGB 2 // GPIO02 conforme o diagrama

#elif defined(PKLORA_ESP32)
  // ============= Pinagem na placa da PK-LoRa da ligação do RFM95 com o ESP32
  #define SCK_PIN   5
  #define MISO_PIN  19
  #define MOSI_PIN  27
  #define NSS_PIN   18
  #define RST_PIN   14
  #define DIO0_PIN  26
  #define DIO1_PIN  35
  #define DIO2_PIN  34

  // ============= CAMADA DE APLICAÇÃO
  // ESP32 I/Os - DIAGRAMA DE PINOS ENTRADAS E SAÍDAS
  // Pinos de Saída Digitais (Opcional, mas útil para debug no Gateway)
  #define LED_VERMELHO_PIN  15
  #define LED_VERDE_PIN     4
  #define LED_AMARELO_PIN   2
  #define BOTAO_PIN         39

  #define LDR_PIN 36   // ADC1_CH0 — sensor LDR - PIN VP

#elif defined(PKLORA_NODEMCU)
  // ============= Pinagem na placa da PK-LoRa da ligação do RFM95 com o Node-MCU
  #define SCK_PIN   14    // PIN D5
  #define MISO_PIN  12    // PIN D6
  #define MOSI_PIN  13    // PIN D7
  #define NSS_PIN   15    // PIN D8
  #define RST_PIN   0     // PIN D3
  #define DIO0_PIN  5     // PIN D1

  // ============= CAMADA DE APLICAÇÃO
  // Pinos dos LEDs
  #define LED_VERMELHO_PIN  4    // PINO D4
  #define LED_VERDE_PIN     2    // PINO D2
  #define LDR_PIN A0   // ADC1_CH0 — sensor LDR - PIN VP

#else
  #error "Por favor, definir a placa de hardware  (PKLORA_ESP32 ou JVTECH_ESP32 ou PKLORA_NODEMCU) no topo deste código!"
#endif

