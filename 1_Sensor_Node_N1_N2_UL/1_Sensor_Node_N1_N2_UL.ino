/*
  MoT LoRa Uplink | WissTek IoT
  Última versão: Branquinho / Anderson / Filipe
  Hardware: PKLoRa ESP32 ou PKLoRa NodeMCU ou JVTech
  Nó Sensor - LDR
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

// ============= CAMADA FÍSICA
// Parâmetros do LoRa
#define FREQUENCY_IN_HZ            903E6    // LoRa Frequency
#define txPower                    17       // TX power in dBm, defaults to 17
#define spreadingFactor            7        // SF ranges from 6-12, default 7
#define signalBandwidth            500E3    // BW signal bandwidth in Hz [125E3, 250E3, 500E3]
#define codingRateDenominator      5        // CR denominator of the coding rate from 5 to 8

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

unsigned long tempo_radio = 200UL;                     // Tempo recebido em DL[6] (em ms ou unidade definida pelo protocolo)

// Variável global para armazenar o tempo da última execução
unsigned long ultimoTempo = 0; 
// Intervalo de tempo desejado em milissegundos
const long intervalo = 200;

// ============= CAMADA DE REDE
// Identificação do sensor e tamanho de pacote
int ID_sensor = 1; // Variável de iIdentificação do sensor que está no pacote de DL byte 8
int ID_gateway = 0;    // Variável com o ID_gateway que estará no pacote de DL byte 10

// ============== CAMADA DE TRANSPORTE
uint16_t contador_pkt_DL = 0; // Variável para o contador de pacotes de DL
uint16_t contador_pkt_UL = 0; // Variável para o contador de pacotes de UL

// ============== CAMADA DE APLICAÇÃO
int luminosidade; // Variável que vai receber o valor da luminosidade entre 0 e 4095 - ADC 12 bits
uint8_t feedback_led_amarelo = 0;

//=======================================================================
// 4 - Setup de inicialização
//=======================================================================
// Inicializa as camadas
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

  #if defined(PKLORA_ESP32)
    pinMode(BOTAO_PIN, INPUT); 
    pinMode(LED_AMARELO_PIN, OUTPUT);
    // Configuração ADC para o LDR
    analogReadResolution(12);
    analogSetAttenuation(ADC_11db);
  #endif

  #if defined(PKLORA_ESP32) || defined(PKLORA_NODEMCU)
    // Garante que os LEDs iniciem desligados
    digitalWrite(LED_VERMELHO_PIN, LOW);
    digitalWrite(LED_VERDE_PIN, LOW);
  #endif

  #if defined(PKLORA_ESP32)
    digitalWrite(LED_AMARELO_PIN, LOW);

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

  Serial.println("LoRa Inicializado com Sucesso!");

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

//=======================================================================
//  5 - Loop de repetição
//=======================================================================
// A função loop irá executar repetidamente
void loop() {

  // Lê Rádio LoRa se não há pacote de Downlink transmitido pelo Gateway
  Phy_radio_receive_DL(); // Função que recebe os pacotes pelo rádio

  // Transmite um Pacote de Uplink para o Gateway LoRa
  // independente de ter recebido ou não um pacote de Downlink    
  unsigned long tempoAtual = millis(); // estava fora, antes do if aaf 09/11
  // Verifica se a diferença entre o tempo atual e a última execução é de 500ms ou mais
  if (tempoAtual - ultimoTempo >= intervalo) {
    // Salva o tempo atual como o tempo da última execução
    ultimoTempo = tempoAtual;
    // Chama a sua função
    App_radio_send_UL();
  }

}



