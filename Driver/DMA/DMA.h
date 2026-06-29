#ifndef DMA_H
#define DMA_H

#include <stdint.h>

#define DMA1_BASE 0x40020000UL

typedef struct {
  volatile uint32_t ISR;
  volatile uint32_t IFCR;
} DMA_TypeDef;

typedef struct {
  volatile uint32_t CCR;
  volatile uint32_t CNDTR;
  volatile uint32_t CPAR;
  volatile uint32_t CMAR;
} DMA_Channel_TypeDef;

#define DMA1 ((DMA_TypeDef *)DMA1_BASE)

#define DMA1_Channel4 ((DMA_Channel_TypeDef *)(DMA1_BASE + 0x44)) // USART1_TX
#define DMA1_Channel5 ((DMA_Channel_TypeDef *)(DMA1_BASE + 0x58)) // USART1_RX

#define UART_RX_DMA_SIZE 64

extern uint8_t uart1_rx_dma_buf[UART_RX_DMA_SIZE];
extern uint8_t uart1_rx_frame[UART_RX_DMA_SIZE];
extern volatile uint16_t uart1_rx_len;
extern volatile uint8_t uart1_rx_done;
extern volatile uint8_t uart1_tx_busy;

void DMA1_USART1_RX_Init(void);
void DMA1_USART1_TX_Send(uint8_t *data, uint16_t len);

#endif