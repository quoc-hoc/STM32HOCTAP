#ifndef GPIO_H
#define GPIO_H

#include <stdbool.h>
#include <stdint.h>

/* --- CẤU TRÚC THANH GHI GPIO --- */
typedef struct {
  volatile uint32_t CRL;  /* Cấu hình chân 0-7   (Offset 0x00) */
  volatile uint32_t CRH;  /* Cấu hình chân 8-15  (Offset 0x04) */
  volatile uint32_t IDR;  /* Dữ liệu đầu vào     (Offset 0x08) */
  volatile uint32_t ODR;  /* Dữ liệu đầu ra      (Offset 0x0C) */
  volatile uint32_t BSRR; /* Set/Reset bit nhanh (Offset 0x10) */
  volatile uint32_t BRR;  /* Reset bit           (Offset 0x14) */
} GPIO_RegTypeDef;

/* --- ĐỊA CHỈ GỐC CỦA 7 CỔNG (Theo Reference Manual RM0008) --- */
#define GPIOA_BASE 0x40010800UL
#define GPIOB_BASE 0x40010C00UL
#define GPIOC_BASE 0x40011000UL
#define GPIOD_BASE 0x40011400UL
#define GPIOE_BASE 0x40011800UL
#define GPIOF_BASE 0x40011C00UL
#define GPIOG_BASE 0x40012000UL
#define RCC_BASE 0x40021000UL

/* Ép kiểu sang con trỏ cấu trúc để truy cập thanh ghi */
#define GPIOA ((GPIO_RegTypeDef *)GPIOA_BASE)
#define GPIOB ((GPIO_RegTypeDef *)GPIOB_BASE)
#define GPIOC ((GPIO_RegTypeDef *)GPIOC_BASE)
#define GPIOD ((GPIO_RegTypeDef *)GPIOD_BASE)
#define GPIOE ((GPIO_RegTypeDef *)GPIOE_BASE)
#define GPIOF ((GPIO_RegTypeDef *)GPIOF_BASE)
#define GPIOG ((GPIO_RegTypeDef *)GPIOG_BASE)

#define RCC_APB2ENR (*(volatile uint32_t *)(RCC_BASE + 0x18))

/* --- ĐỊNH NGHĨA 8 CHẾ ĐỘ GPIO --- */
typedef enum {
  MODE_OUT_PP = 0x03, // Output Push-Pull 50MHz
  MODE_OUT_OD = 0x07, // Output Open-Drain 50MHz
  MODE_AF_PP = 0x0B,  // Alternate Function Push-Pull
  MODE_AF_OD = 0x0F,  // Alternate Function Open-Drain
  MODE_IN_AN = 0x00,  // Input Analog
  MODE_IN_FL = 0x04,  // Input Floating
  MODE_IN_PD = 0x08,  // Input Pull-Down (Cần ODR = 0)
  MODE_IN_PU = 0x09   // Input Pull-Up (Cần ODR = 1)
} GPIO_Mode_t;
void GPIO_ControlClock(GPIO_RegTypeDef *GPIOx, bool state);
void GPIO_InitPin(GPIO_RegTypeDef *GPIOx, uint8_t pin, GPIO_Mode_t mode);
#endif