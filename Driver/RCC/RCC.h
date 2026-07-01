#ifndef RCC_H
#define RCC_H

#include <stdint.h>

typedef struct {
  volatile uint32_t CR;       // Offset 0x00
  volatile uint32_t CFGR;     // Offset 0x04
  volatile uint32_t CIR;      // Offset 0x08
  volatile uint32_t APB2RSTR; // Offset 0x0C
  volatile uint32_t APB1RSTR; // Offset 0x10
  volatile uint32_t AHBENR;   // Offset 0x14
  volatile uint32_t APB2ENR;  // Offset 0x18
  volatile uint32_t APB1ENR;  // Offset 0x1C
  volatile uint32_t BDCR;     // Offset 0x20
} RCC_TypeDef;

// Ánh xạ địa chỉ gốc của khối RCC
#define RCC ((RCC_TypeDef *)0x40021000)

void RCC_SystemInit(void);

#endif // RCC_H