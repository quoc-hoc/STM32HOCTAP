#ifndef SPI_H
#define SPI_H

#include <stdint.h>

#define SPI1_BASE  0x40013000UL

typedef struct {
    volatile uint32_t CR1;
    volatile uint32_t CR2;
    volatile uint32_t SR;
    volatile uint32_t DR;
    volatile uint32_t CRCPR;
    volatile uint32_t RXCRCR;
    volatile uint32_t TXCRCR;
    volatile uint32_t I2SCFGR;
    volatile uint32_t I2SPR;
} SPI_TypeDef;

#define SPI1 ((SPI_TypeDef *)SPI1_BASE)

/* SPI1 pins:
   PA4 = CS
   PA5 = SCK
   PA6 = MISO
   PA7 = MOSI
*/

void SPI1_Init(void);

uint8_t SPI1_Transfer(uint8_t data);
void SPI1_SendByte(uint8_t data);
uint8_t SPI1_ReadByte(void);

void SPI1_CS_Low(void);
void SPI1_CS_High(void);

#endif