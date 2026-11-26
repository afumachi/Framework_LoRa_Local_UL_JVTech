void App_radio_receive_DL() {
  //Nesta camada são feitos os acionamentos ou ajustes enviados pela base no pacote de DL
  #if defined(PKLORA_ESP32)
    if (PacoteDL[16] == 1){
      digitalWrite(LED_AMARELO_PIN, HIGH);
      feedback_led_amarelo = 1;
    }
    if (PacoteDL[16] == 0){
      digitalWrite(LED_AMARELO_PIN, LOW);
      feedback_led_amarelo = 0;
    }
  #endif

  #if defined(JVTECH_ESP32)
    if (PacoteDL[16] == 1){
      // Acende em VERDE (Pino, Vermelho, Verde, Amarelo de 0 a 255)
      neopixelWrite(PIN_RGB, 255, 255, 0);
      feedback_led_amarelo = 1;
      }
    if (PacoteDL[16] == 0){
      neopixelWrite(PIN_RGB, 0, 0, 0);
      feedback_led_amarelo = 0;
    }      
  #endif

  App_radio_send_UL();  // Chama a função da camada de Aplicação de UL

}

void App_radio_send_UL() {
  // Neste ponto zeramos o pacote de UL para garantir que ele não está carregando nenhuma informação de comunicação anterior.
  for (int i = 0; i < TAMANHO_PACOTE_UL; i++) {
    PacoteUL[i] = 0;
  }

  // Armazena as informações da Camada de Aplicação no PacoteUL[] que será enviado ao gateway LoRa
  #if defined(PKLORA_ESP32)
    // Feedback do estado do Led Amarelo
    if (feedback_led_amarelo == 1){
      PacoteUL[16] = 1;
    }
    else{
      PacoteUL[16] = 0;
    }
  #endif

  #if defined(PKLORA_ESP32) || defined(PKLORA_NODEMCU)
    // Lê o sensor LDR
    luminosidade = analogRead(LDR_PIN);

  #else
    // Gera um número aleatório entre 0 e 4000 e salva na variável
    luminosidade = random(0, 4001);   
  #endif

  PacoteUL[17] = (luminosidade/256);
  PacoteUL[18] = (luminosidade%256);
  PacoteUL[19] = 2; // Aqui está o tipo de Placa PKLoRa (1) ou JVTECH (2)

  Transp_radio_send_UL();

}
