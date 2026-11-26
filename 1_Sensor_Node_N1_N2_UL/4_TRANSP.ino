//================ RECEBE O PACOTE DE DL DA CAMADA DE REDE ========
void Transp_radio_receive_DL() { 

  contador_pkt_DL = contador_pkt_DL + 1;
  App_radio_receive_DL();

}


//================ ENVIA O PACOTE DE UL À CAMADA DE REDE ========
void Transp_radio_send_UL() { 

  contador_pkt_UL = contador_pkt_UL + 1;  // Incrementa o contador de pacote de UL

  PacoteUL[12] = contador_pkt_DL/256; //PacoteDL[DL_COUNTER_MSB];
  PacoteUL[13] = contador_pkt_DL%256; //PacoteDL[DL_COUNTER_LSB];

  PacoteUL[14] = contador_pkt_UL/256; // = (contadorUL >> 8) & 0xFF; 
  PacoteUL[15] = contador_pkt_UL%256; // = contadorUL & 0xFF;

  Net_radio_send_UL();

}
