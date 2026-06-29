#include "RCC.h"
#include "RTOS.h"
#include "UART.h"
#include "gpio.h"

static void LED_PC13_Init(void) {
  RCC->APB2ENR |= (1 << 4);

  GPIOC->CRH &= ~(0xF << 20);
  GPIOC->CRH |= (0x2 << 20);
}

void Task_LED(void) {
  while (1) {
    GPIOC->ODR ^= (1 << 13);

    for (volatile uint32_t i = 0; i < 500000; i++)
      ;
  }
}

void Task_UART(void) {
  while (1) {
    USART1_SendString("Hello Mini RTOS\r\n");

    for (volatile uint32_t i = 0; i < 500000; i++)
      ;
  }
}

int main(void) {
  RCC_SystemInit();

  LED_PC13_Init();
  USART1_Init();

  RTOS_Init();

  RTOS_CreateTask(Task_LED);
  RTOS_CreateTask(Task_UART);

  RTOS_Start();

  while (1) {
  }
}