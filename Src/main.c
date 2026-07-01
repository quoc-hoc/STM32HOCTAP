#include <stdint.h>
#include "SPI.h"

int main(void)
{
    SPI1_Init();

    while (1)
    {
        SPI1_CS_Low();

        SPI1_Transfer(0x55);

        while (SPI1->SR & (1U << 7)) {
            // Wait BSY = 0
        }

        SPI1_CS_High();

        for (volatile int i = 0; i < 100000; i++);
    }
}