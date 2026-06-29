#include "RTOS.h"
#include <stdint.h>

void RTOS_StartFirstTask(void) {
  __asm volatile("bl RTOS_GetCurrentTaskSP  \n"

                 "ldmia r0!, {r4-r11}       \n"
                 "msr psp, r0               \n"

                 "movs r0, #2               \n"
                 "msr CONTROL, r0           \n"
                 "isb                       \n"

                 "mov lr, #0xFFFFFFFD       \n"
                 "bx lr                     \n");
}