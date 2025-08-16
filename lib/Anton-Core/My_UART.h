#ifndef My_UART_h
#define My_UART_h

#define UART_BAUDRATE 9600
#define UART_UBRR0_VAL (F_CPU / (8L * UART_BAUDRATE)) - 1;

    void UART_Init(uint32_t baudrate) {
      UCSR0A = (1 << U2X0);
      UCSR0B = (1 << TXEN0) | (1 << RXEN0);
      UCSR0C = (1 << UCSZ01) | (1 << UCSZ00);
    }
    void UART_End() {
      UCSR0B = 0;
    }
    void UART_Write(uint8_t data) {
      while (!(UCSR0A & (1 << UDRE0)));
      UDR0 = data;
    }
    bool UART_Available() {
      return (UCSR0A & (1 << RXC0));
    }
    uint8_t UART_Read() {
      uint8_t data = UDR0;
      return data;
    }




#endif