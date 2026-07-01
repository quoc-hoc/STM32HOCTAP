#include <stdint.h>
#include "RTOS.h"

void RTOS_StartFirstTask(void)
{
    __asm volatile
    (
        "bl RTOS_GetCurrentTaskSP  \n"

        "ldmia r0!, {r4-r11}       \n"
        "msr psp, r0               \n"

        "movs r0, #2               \n"
        "msr CONTROL, r0           \n"
        "isb                       \n"

        "pop {r0-r3}               \n"
        "pop {r12}                 \n"
        "pop {lr}                  \n"
        "pop {pc}                  \n"
    );
}

__attribute__((naked)) void PendSV_Handler(void)
{
    __asm volatile
    (
        "mrs r0, psp               \n"
        "stmdb r0!, {r4-r11}       \n"

        "push {lr}                 \n"// lưu địa chỉ trờ về củA PENDSV

        "bl RTOS_SaveCurrentTaskSP \n"
        "bl RTOS_Scheduler         \n"
        "bl RTOS_GetCurrentTaskSP  \n"

        "pop {lr}                  \n"//sau khi chạy xong các lênh bl cso thể làm thay đôi lr rồi mới lấy ra

        "ldmia r0!, {r4-r11}       \n"
        "msr psp, r0               \n"

        "bx lr                     \n"
    );
}

