#include <stdint.h>
#include "CAN.h"

static void delay(volatile uint32_t t)
{
    while (t--) {
    }
}

int main(void)
{
    uint8_t tx[8] = {0x11, 0x22, 0x33, 0x44, 0, 0, 0, 0};
    uint8_t rx[8];
    uint16_t id;
    uint8_t len;

    CAN1_Init_Loopback_500K();

    while (1) {
        CAN1_Send_StdID(0x123, tx, 4);

        delay(500000);

        len = CAN1_Receive_FIFO0(&id, rx);

        if (len > 0) {
            // id = 0x123
            // rx[0] = 0x11
            // rx[1] = 0x22
            // rx[2] = 0x33
            // rx[3] = 0x44
        }
    }
}