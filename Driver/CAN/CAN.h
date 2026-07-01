#ifndef CAN_H
#define CAN_H

#include <stdint.h>

#define CAN1_BASE 0x40006400UL

typedef struct {
    volatile uint32_t TIR;
    volatile uint32_t TDTR;
    volatile uint32_t TDLR;
    volatile uint32_t TDHR;
} CAN_TxMailBox_TypeDef;

typedef struct {
    volatile uint32_t RIR;
    volatile uint32_t RDTR;
    volatile uint32_t RDLR;
    volatile uint32_t RDHR;
} CAN_RxMailBox_TypeDef;

typedef struct {
    volatile uint32_t FR1;
    volatile uint32_t FR2;
} CAN_FilterRegister_TypeDef;

typedef struct {
    volatile uint32_t MCR;
    volatile uint32_t MSR;
    volatile uint32_t TSR;
    volatile uint32_t RF0R;
    volatile uint32_t RF1R;
    volatile uint32_t IER;
    volatile uint32_t ESR;
    volatile uint32_t BTR;

    uint32_t RESERVED0[88];

    CAN_TxMailBox_TypeDef TxMailBox[3];
    CAN_RxMailBox_TypeDef RxMailBox[2];

    uint32_t RESERVED1[12];

    volatile uint32_t FMR;
    volatile uint32_t FM1R;
    uint32_t RESERVED2;
    volatile uint32_t FS1R;
    uint32_t RESERVED3;
    volatile uint32_t FFA1R;
    uint32_t RESERVED4;
    volatile uint32_t FA1R;
    uint32_t RESERVED5[8];

    CAN_FilterRegister_TypeDef FilterRegister[28];
} CAN_TypeDef;

#define CAN1 ((CAN_TypeDef *)CAN1_BASE)

void CAN1_Init_Loopback_500K(void);
void CAN1_Init_Normal_500K(void);

void CAN1_Send_StdID(uint16_t id, uint8_t *data, uint8_t len);
uint8_t CAN1_Receive_FIFO0(uint16_t *id, uint8_t *data);

#endif