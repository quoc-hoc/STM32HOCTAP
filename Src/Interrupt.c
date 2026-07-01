#include "Interrupt.h"
#include "DMA.h"
#include "UART.h"
#include <stdint.h>
#include "RTOS.h"


void USART1_IRQHandler(void) {
  if (USART->SR & (1 << 4)) // IDLE flag
  {
    volatile uint32_t temp;

    temp = USART->SR;
    temp = USART->DR;
    (void)temp;

    DMA1_Channel5->CCR &= ~(1 << 0); // Disable DMA RX

    uart1_rx_len = UART_RX_DMA_SIZE - DMA1_Channel5->CNDTR;

    for (uint16_t i = 0; i < uart1_rx_len; i++) {
      uart1_rx_frame[i] = uart1_rx_dma_buf[i];
    }

    uart1_rx_done = 1;

    DMA1_Channel5->CNDTR = UART_RX_DMA_SIZE;
    DMA1_Channel5->CCR |= (1 << 0); // Enable DMA RX again
  }
}

void DMA1_Channel4_IRQHandler(void) {
  if (DMA1->ISR & (1 << 13)) // TCIF4
  {
    DMA1->IFCR |= (1 << 12); // Clear GIF4
    DMA1->IFCR |= (1 << 13); // Clear TCIF4
    DMA1->IFCR |= (1 << 14); // Clear HTIF4
    DMA1->IFCR |= (1 << 15); // Clear TEIF4

    DMA1_Channel4->CCR &= ~(1 << 0); // Disable DMA TX
    uart1_tx_busy = 0;
  }
}
void SysTick_Handler(void)
{
    RTOS_TickHandler();
    RTOS_RequestContextSwitch();
}