#include "Systick.h"

void Delay_ms(uint32_t ms) {
  /* 8 MHz -> 8000 cycles = 1 ms */
  SYSTICK->LOAD = ms * 8000 - 1;

  /* Clear current value */
  SYSTICK->VAL = 0;

  /*
   * ENABLE    = bit0
   * CLKSOURCE = bit2 (Processor Clock)
   */
  SYSTICK->CTRL = (1 << 2) | (1 << 0);

  /* Wait COUNTFLAG */
  while (!(SYSTICK->CTRL & (1 << 16))) {
  }

  /* Stop SysTick */
  SYSTICK->CTRL = 0;
}
void Delay_us(uint32_t us) {
  SYSTICK->LOAD = us * 8 - 1; // 8MHz
  SYSTICK->VAL = 0;
  SYSTICK->CTRL = (1 << 2) | (1 << 0);

  while (!(SYSTICK->CTRL & (1 << 16)))
    ;

  SYSTICK->CTRL = 0;
}