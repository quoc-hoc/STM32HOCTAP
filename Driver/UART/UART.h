#ifndef UART_H
#define UART_H

#include <stdint.h>

#define USART1_BASE 0x40013800UL

typedef struct {
  volatile uint32_t SR;
  volatile uint32_t DR;
  volatile uint32_t BRR;
  volatile uint32_t CR1;
  volatile uint32_t CR2;
  volatile uint32_t CR3;
  volatile uint32_t GTPR;
} USART_TypeDef;

#define USART ((USART_TypeDef *)USART1_BASE)

void USART1_Init(void);
void USART1_SendByte(uint8_t data);
void USART1_SendString(char *str);

#endif