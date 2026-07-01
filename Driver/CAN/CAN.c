#include "CAN.h"
#include "RCC.h"
#include "gpio.h"




static void CAN1_GPIO_Init(void)
{
    RCC->APB2ENR |= (1 << 0);   // cấp clock cho AFIO
    RCC->APB2ENR |= (1 << 2);   // cấp clock cho GPIOA

    /*
       PA11 = CAN_RX input floating
       MODE11 = 00, CNF11 = 01 -> 0x4

       PA12 = CAN_TX alternate function push-pull 50MHz
       MODE12 = 11, CNF12 = 10 -> 0xB
    */
    GPIOA->CRH &= ~(0xFF << 12); // Xóa các bit MODE11, CNF11, MODE12, CNF12
    GPIOA->CRH |=  (0x4 << 12) | (0xB << 16); // Cấu hình PA11 và PA12
}

static void CAN1_Filter_Init(void)
{
    CAN1->FMR |= (1 << 0);       // FINIT = 1

    CAN1->FA1R &= ~(1 << 0);     // Disable filter 0
    CAN1->FM1R &= ~(1 << 0);     // Mask mode
    CAN1->FS1R |=  (1 << 0);     // 32-bit scale
    CAN1->FFA1R &= ~(1 << 0);    // FIFO0

    // Accept all IDs
    CAN1->FilterRegister[0].FR1 = 0x00000000;
    CAN1->FilterRegister[0].FR2 = 0x00000000;

    CAN1->FA1R |= (1 << 0);      // Activate filter 0
    CAN1->FMR &= ~(1 << 0);      // FINIT = 0
}

void CAN1_Init_Loopback_500K(void)
{
    CAN1_GPIO_Init();

    RCC->APB1ENR |= (1 << 25);    // CAN1 clock enable

    // Request initialization mode and leave sleep
    CAN1->MCR |=  (1 << 0);      // INRQ = 1
    CAN1->MCR &= ~(1 << 1);      // SLEEP = 0

    while (!(CAN1->MSR & (1 << 0))) {
        // Wait INAK = 1
    }

    CAN1->MCR |=  (1 << 6);      // ABOM = 1
    CAN1->MCR &= ~(1 << 4);      // NART = 0, auto retransmission

    /*
       PCLK1 = 8 MHz
       Baudrate = 8 MHz / (1 * 16) = 500000 bit/s

       BRP = 0  -> Prescaler = 1
       TS1 = 12 -> BS1 = 13 tq
       TS2 = 1  -> BS2 = 2 tq
       Total tq = 1 + 13 + 2 = 16 tq

       LBKM = 1 -> Loopback mode
    */
    CAN1->BTR = 0;
    CAN1->BTR |= (1 << 30);      // LBKM = 1
    CAN1->BTR |= (1 << 20);      // TS2 = 1 -> BS2 = 2 tq
    CAN1->BTR |= (12 << 16);     // TS1 = 12 -> BS1 = 13 tq
    CAN1->BTR |= (0 << 0);       // BRP = 0 -> Prescaler = 1

    CAN1_Filter_Init();

    CAN1->MCR &= ~(1 << 0);      // INRQ = 0, leave init mode

    while (CAN1->MSR & (1 << 0)) {
        // Wait INAK = 0
    }
}

void CAN1_Send_StdID(uint16_t id, uint8_t *data, uint8_t len)
{
    uint32_t low = 0;
    uint32_t high = 0;

    if (len > 8) {
        len = 8;
    }

    if (!(CAN1->TSR & (1 << 26))) {
        return;                  // Mailbox 0 not empty
    }

    for (uint8_t i = 0; i < len && i < 4; i++) {
        low |= ((uint32_t)data[i] << (8 * i));
    }

    for (uint8_t i = 4; i < len && i < 8; i++) {
        high |= ((uint32_t)data[i] << (8 * (i - 4)));
    }

    CAN1->TxMailBox[0].TIR = ((uint32_t)(id & 0x7FF) << 21);
    CAN1->TxMailBox[0].TDTR = len & 0x0F;
    CAN1->TxMailBox[0].TDLR = low;
    CAN1->TxMailBox[0].TDHR = high;

    CAN1->TxMailBox[0].TIR |= (1 << 0); // TXRQ = 1
}

uint8_t CAN1_Receive_FIFO0(uint16_t *id, uint8_t *data)
{
    if ((CAN1->RF0R & 0x03) == 0) {
        return 0;
    }

    *id = (CAN1->RxMailBox[0].RIR >> 21) & 0x7FF;

    uint8_t len = CAN1->RxMailBox[0].RDTR & 0x0F;

    uint32_t low  = CAN1->RxMailBox[0].RDLR;
    uint32_t high = CAN1->RxMailBox[0].RDHR;

    data[0] = (low >> 0)  & 0xFF;
    data[1] = (low >> 8)  & 0xFF;
    data[2] = (low >> 16) & 0xFF;
    data[3] = (low >> 24) & 0xFF;

    data[4] = (high >> 0)  & 0xFF;
    data[5] = (high >> 8)  & 0xFF;
    data[6] = (high >> 16) & 0xFF;
    data[7] = (high >> 24) & 0xFF;

    CAN1->RF0R |= (1 << 5);      // RFOM0 = 1, release FIFO0

    return len;
}