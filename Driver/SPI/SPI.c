#include "SPI.h"
#include "RCC.h"
#include "GPIO.h"

void SPI1_CS_Low(void)
{
    GPIOA->BRR = (1U << 4);
}

void SPI1_CS_High(void)
{
    GPIOA->BSRR = (1U << 4);
}

void SPI1_Init(void)
{
    /* Enable clock GPIOA, AFIO, SPI1 */
    RCC->APB2ENR |= (1U << 2);    // GPIOAEN
    RCC->APB2ENR |= (1U << 0);    // AFIOEN
    RCC->APB2ENR |= (1U << 12);   // SPI1EN

    /*
        PA4 = CS   output push-pull 50MHz
        PA5 = SCK  alternate function push-pull 50MHz
        PA6 = MISO input floating
        PA7 = MOSI alternate function push-pull 50MHz
    */

    GPIOA->CRL &= ~(0xFFFFU << 16);

    GPIOA->CRL |= (0x3U << 16);   // PA4 output push-pull 50MHz
    GPIOA->CRL |= (0xBU << 20);   // PA5 AF push-pull 50MHz
    GPIOA->CRL |= (0x4U << 24);   // PA6 input floating
    GPIOA->CRL |= (0xBU << 28);   // PA7 AF push-pull 50MHz

    SPI1_CS_High();

    /* Disable SPI before config */
    SPI1->CR1 &= ~(1U << 6);

    SPI1->CR1 = 0;
    SPI1->CR2 = 0;

    /*
        SPI mode 0:
        CPOL = 0
        CPHA = 0

        Master mode
        8-bit data
        MSB first
        Software NSS
    */

    SPI1->CR1 |= (1U << 2);       // MSTR = 1, master mode

    SPI1->CR1 |= (0x3U << 3);     // BR = PCLK / 16, an toàn khi test
    // SPI1->CR1 |= (0x2U << 3);  // BR = PCLK / 8, nhanh hơn

    SPI1->CR1 &= ~(1U << 7);      // MSB first
    SPI1->CR1 |=  (1U << 8);      // SSI = 1
    SPI1->CR1 |=  (1U << 9);      // SSM = 1, software slave management
    SPI1->CR1 &= ~(1U << 10);     // RXONLY = 0, full duplex
    SPI1->CR1 &= ~(1U << 11);     // DFF = 0, 8-bit data
    SPI1->CR1 &= ~(1U << 1);      // CPOL = 0
    SPI1->CR1 &= ~(1U << 0);      // CPHA = 0

    /* Enable SPI */
    SPI1->CR1 |= (1U << 6);
}

uint8_t SPI1_Transfer(uint8_t data)
{
    while (!(SPI1->SR & (1U << 1))) {
        // Wait TXE = 1
    }

    SPI1->DR = data;

    while (!(SPI1->SR & (1U << 0))) {
        // Wait RXNE = 1
    }

    return (uint8_t)SPI1->DR;
}

void SPI1_SendByte(uint8_t data)
{
    SPI1_Transfer(data);

    while (SPI1->SR & (1U << 7)) {
        // Wait BSY = 0
    }
}

uint8_t SPI1_ReadByte(void)
{
    return SPI1_Transfer(0xFF);
}