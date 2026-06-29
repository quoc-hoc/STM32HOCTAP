#include "rcc.h"

void RCC_SystemInit(void) {
  RCC->CR |= (1 << 16); // Bật HSE
  while ((RCC->CR & (1 << 17)) == 0)
    ; // Chờ HSE ổn định

  RCC->CFGR &= ~(0x3 << 0); // Xóa bit 0 và 1
  RCC->CFGR |= (0x1 << 0);  // Chọn HSE làm clock nguồn

  while (((RCC->CFGR >> 2) & 0x03) != 1)
    ; // Chờ HSE được chọn làm clock nguồn
}