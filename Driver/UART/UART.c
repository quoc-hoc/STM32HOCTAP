#include "UART.h"
#include "RCC.h"
#include "gpio.h"

#define NVIC_ISER1 (*(volatile uint32_t *)0xE000E104)

void USART1_Init(void) {
  /* Enable clock */
  RCC->APB2ENR |= (1 << 0);  // AFIO clock
  RCC->APB2ENR |= (1 << 2);  // GPIOA clock
  RCC->APB2ENR |= (1 << 14); // USART1 clock

  /* PA9 = USART1_TX, Alternate Function Push-Pull, 50 MHz */
  GPIOA->CRH &= ~(0xF << 4);
  GPIOA->CRH |= (0xB << 4);

  /* PA10 = USART1_RX, Input Floating */
  GPIOA->CRH &= ~(0xF << 8);
  GPIOA->CRH |= (0x4 << 8);

  /* Disable USART before config */
  USART->CR1 &= ~(1 << 13);

  /* Baudrate 115200, PCLK2 = 8 MHz */
  USART->BRR = 0x45;

  /* 8 data bits, no parity */
  USART->CR1 &= ~(1 << 12); // M = 0: 8-bit
  USART->CR1 &= ~(1 << 10); // PCE = 0: no parity

  /* Enable TX and RX */
  USART->CR1 |= (1 << 3); // TE = 1
  USART->CR1 |= (1 << 2); // RE = 1

  /* Enable IDLE interrupt */
  USART->CR1 |= (1 << 4); // IDLEIE = 1

  /* 1 stop bit */
  USART->CR2 &= ~(3 << 12);

  /* Enable DMA for RX and TX */
  USART->CR3 |= (1 << 6); // DMAR = 1
  USART->CR3 |= (1 << 7); // DMAT = 1

  /* Enable USART1 interrupt in NVIC
     USART1_IRQn = 37
     37 - 32 = bit 5 in ISER1
  */
  NVIC_ISER1 |= (1 << 5);

  /* Enable USART */
  USART->CR1 |= (1 << 13); // UE = tai1
}

void USART1_SendByte(uint8_t data) {
  while (!(USART->SR & (1 << 7))) {
    // Wait TXE = 1
  }

  USART->DR = data;
}

void USART1_SendString(char *str) {
  while (*str) {
    USART1_SendByte((uint8_t)*str);
    str++;
  }
}
