/*
  MoT LoRa Uplink | WissTek IoT
  Última versão: Branquinho / Anderson / Filipe
  Hardware: PKLoRa ESP32 ou PKLoRa NodeMCU ou JVTech
  Gateway LoRa - 
*/

//=======================================================================
// 1 - Escolha do Módulo - ESP32 (Wisstek IoT ou JVTECH) ou NodeMCU
//=======================================================================

// Remova o comentário da linha referente ao módulo que você está utilizando e comente a outro

//#define PKLORA_ESP32 // HARDWARE COM ESP32 + RFM95W do Wisstek IoT

//#define PKLORA_NODEMCU // HARDWARE COM ESP12E - NODEMCU + RFM95W do Wisstek IoT

#define JVTECH_ESP32   // HARDWARE COM ESP32 +  Rádio SX1276 da JVTECH
// https://jvtech.lojaintegrada.com.br/placa-base-modulo-iot-jvtech

//=======================================================================
// 2 - Biblioteca - chama o arquivo Biblioteca.h
//=======================================================================

#include "Bibliotecas.h"  // Arquivo contendo declaração de bibliotecas e variáveis

//=======================================================================
// 3 - Configuração de Setup de Rádio LoRa
//=======================================================================

#define FREQUENCY_IN_HZ       903E6     // Frequência de operação
#define txPower               17        // Potência de transmissão 17 dBm
#define spreadingFactor       7         // Configuração SRC = 7     |  LRC=12
#define signalBandwidth       500E3     // Configuração SRC = 500E3  |  LRC=125E3
#define codingRateDenominator 5         // Configuração SRC = 5     |  LRC=8 

// Habilita ou disabilita o uso CRC, por padrão o CRC não é usado.
//#define loraCRC

// ============== CAMADA FÍSICA
// Váriáveis utilizadas no código
int RSSI_dBm_DL; // Variável com a potência rádio recebida (RSSI) em dBm
int RSSI_DL;     // Variável de mapeamento da RSSI em um valor de 0 a 255 para colocar no pacote

float SNR_DL_bruto;   // Variável com a relação sinal ruído
uint8_t SNR_DL;           // Variável inteira para enviar a SNR, que será convertida para a SNR original no Python

// ============== CAMADA MAC

#define TAMANHO_PACOTE_DL 20
#define TAMANHO_PACOTE_UL 20

byte PacoteDL[TAMANHO_PACOTE_DL];
byte PacoteUL[TAMANHO_PACOTE_UL];

uint8_t   ID_gateway;

float RSSI_dBm_UL;    // Variável com a potência rádio recebida (RSSI) em dBm
int RSSI_UL;          // Variável de mapeamento da RSSI em um valor de 0 a 255 para colocar no pacote

float SNR_UL_bruto;   // Variável com a relação sinal ruído
uint8_t SNR_UL_inteiro;           // Variável inteira para enviar a SNR, que será convertida para a SNR original no Python

int Conta_Pacote_DL = 0;

// =====================================================================
//                    10 - Setup
// =====================================================================
void setup() {

  Serial.begin(115200);
  delay(20);
  Serial.println("--- Iniciando Nó Sensor LoRa ---");

  #if defined(PKLORA_ESP32) || defined(PKLORA_NODEMCU)
    // --- Inicialização de I/O ---
    pinMode(LED_VERMELHO_PIN, OUTPUT);
    pinMode(LED_VERDE_PIN, OUTPUT);
    pinMode(LDR_PIN, INPUT);

  #endif

  #if defined(PKLORA_ESP32) || defined(PKLORA_NODEMCU)
    // Garante que os LEDs iniciem desligados
    digitalWrite(LED_VERMELHO_PIN, LOW);
    digitalWrite(LED_VERDE_PIN, LOW);
  #endif

    // --- Inicialização Módulo RF95 (LoRa) ---
  #if defined(PKLORA_ESP32) || defined(JVTECH_ESP32)
    // 1. Remapeia e inicializa o barramento SPI com os pinos do seu Kit
    SPI.begin(SCK_PIN, MISO_PIN, MOSI_PIN, NSS_PIN);
  #endif
  
  // 2. Informa à biblioteca LoRa os pinos de controle
  LoRa.setPins(NSS_PIN, RST_PIN, DIO0_PIN);

  if (!LoRa.begin(FREQUENCY_IN_HZ)) {
    Serial.println("Erro ao iniciar módulo RFM95");
  }

  LoRa.sleep();
  LoRa.setSpreadingFactor(spreadingFactor);
  LoRa.setSignalBandwidth(signalBandwidth);
  LoRa.setCodingRate4(codingRateDenominator);
  LoRa.setTxPower(txPower);
  LoRa.idle(); // Retorna ao modo standby-recepção

  #ifdef loraCRC   // Habilitação do CRC do chip lora  (Configurado em bibliotecas.h)
    LoRa.enableCrc();
  #endif

  #if defined(PKLORA_ESP32) || defined(PKLORA_NODEMCU)
    // Pisca o LED Verde para indicar inicialização bem-sucedida
    digitalWrite(LED_VERDE_PIN, HIGH);
    delay(2000);
    digitalWrite(LED_VERDE_PIN, LOW);
  #endif

  #if defined(JVTECH_ESP32)
    // Acende em VERDE (Pino, Vermelho, Verde, Azul de 0 a 255)
    neopixelWrite(PIN_RGB, 0, 255, 0);
    delay(2000);
    neopixelWrite(PIN_RGB, 0, 0, 0);
  #endif  

} // FIM DO SETUP

// =====================================================================
//                    10 - Loop principal
// =====================================================================
void loop() {

  // Verifica se chegou pacote DL via Serial e o envia pelo rádio LoRa
  Phy_serial_receive_DL();

  // Verifica se chegou pacote UL via rádio LoRa e o publica no broker
  Phy_radio_receive_UL();
}
