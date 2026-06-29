#include "DMA.h"
#include "RCC.h"
#include "UART.h"


uint8_t uart1_rx_dma_buf[UART_RX_DMA_SIZE];
uint8_t uart1_rx_frame[UART_RX_DMA_SIZE];

volatile uint16_t uart1_rx_len = 0;
volatile uint8_t uart1_rx_done = 0;
volatile uint8_t uart1_tx_busy = 0;

void DMA1_USART1_RX_Init(void) {
  RCC->AHBENR |= (1 << 0); // DMA1 clock enable

  DMA1_Channel5->CCR &= ~(1 << 0); // Disable DMA channel

  DMA1_Channel5->CPAR = (uint32_t)&USART->DR;
  DMA1_Channel5->CMAR = (uint32_t)uart1_rx_dma_buf;
  DMA1_Channel5->CNDTR = UART_RX_DMA_SIZE;

  DMA1_Channel5->CCR = 0;

  DMA1_Channel5->CCR |= (1 << 7);  // MINC = 1
  DMA1_Channel5->CCR &= ~(1 << 4); // DIR = 0: Peripheral to Memory
  DMA1_Channel5->CCR |= (1 << 5);  // CIRC = 1: Circular mode

  DMA1_Channel5->CCR &= ~(3 << 8);  // PSIZE = 8-bit
  DMA1_Channel5->CCR &= ~(3 << 10); // MSIZE = 8-bit

  DMA1_Channel5->CCR |= (1 << 0); // Enable DMA channel
}

void DMA1_USART1_TX_Send(uint8_t *data, uint16_t len) {
  if (uart1_tx_busy || len == 0) {
    return;
  }

  uart1_tx_busy = 1;

  DMA1_Channel4->CCR &= ~(1 << 0); // Disable DMA channel

  DMA1_Channel4->CPAR = (uint32_t)&USART->DR;
  DMA1_Channel4->CMAR = (uint32_t)data;
  DMA1_Channel4->CNDTR = len;

  DMA1_Channel4->CCR = 0;

  DMA1_Channel4->CCR |= (1 << 7); // MINC = 1
  DMA1_Channel4->CCR |= (1 << 4); // DIR = 1: Memory to Peripheral
  DMA1_Channel4->CCR |= (1 << 1); // TCIE = 1

  DMA1_Channel4->CCR &= ~(3 << 8);  // PSIZE = 8-bit
  DMA1_Channel4->CCR &= ~(3 << 10); // MSIZE = 8-bit

  DMA1_Channel4->CCR |= (1 << 0); // Enable DMA channel
}