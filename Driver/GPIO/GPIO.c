#include "gpio.h"

/**
 * @brief Bật/Tắt Clock cho bất kỳ Port nào từ A-G
 */
void GPIO_ControlClock(GPIO_RegTypeDef *GPIOx, bool state) {
  uint8_t bit_pos = 0;

  /* Tính toán vị trí bit trong thanh ghi APB2ENR */
  if (GPIOx == GPIOA)
    bit_pos = 2;
  else if (GPIOx == GPIOB)
    bit_pos = 3;
  else if (GPIOx == GPIOC)
    bit_pos = 4;
  else if (GPIOx == GPIOD)
    bit_pos = 5;
  else if (GPIOx == GPIOE)
    bit_pos = 6;
  else if (GPIOx == GPIOF)
    bit_pos = 7;
  else if (GPIOx == GPIOG)
    bit_pos = 8;
  else
    return;
    

  if (state)
    RCC_APB2ENR |= (1U << bit_pos);
  else
    RCC_APB2ENR &= ~(1U << bit_pos);
}

/**
 * @brief Cấu hình chân GPIO đa năng
 */
void GPIO_InitPin(GPIO_RegTypeDef *GPIOx, uint8_t pin, GPIO_Mode_t mode) {
  volatile uint32_t *reg;
  uint8_t shift;

  /* Xác định thanh ghi CRL (0-7) hay CRH (8-15) */
  if (pin < 8) {
    reg = &GPIOx->CRL;
    shift = pin * 4;
  } else {
    reg = &GPIOx->CRH;
    shift = (pin - 8) * 4;
  }

  /* Xóa 4 bit cấu hình cũ */
  *reg &= ~(0xF << shift);

  /* Cấu hình Pull-Up / Pull-Down đặc biệt */
  if (mode == MODE_IN_PU) {
    GPIOx->ODR |= (1 << pin); /* Set ODR để kéo lên */
    *reg |= (0x08 << shift);  /* Ghi mã 1000 */
  } else if (mode == MODE_IN_PD) {
    GPIOx->ODR &= ~(1 << pin); /* Clear ODR để kéo xuống */
    *reg |= (0x08 << shift);   /* Ghi mã 1000 */
  } else {
    /* Ghi các chế độ Mode/Config thông thường */
    *reg |= (mode << shift);
  }
}