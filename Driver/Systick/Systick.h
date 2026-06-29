#ifndef SYSTICK_H
#define SYSTICK_H

#include <stdint.h>

typedef struct {
  volatile uint32_t CTRL;
  volatile uint32_t LOAD;
  volatile uint32_t VAL;
  volatile uint32_t CALIB;
} SysTick_TypeDef;

#define SYSTICK_BASE 0xE000E010UL
#define SYSTICK ((SysTick_TypeDef *)SYSTICK_BASE)

void Delay_ms(uint32_t ms);
void Delay_us(uint32_t us);

#endif