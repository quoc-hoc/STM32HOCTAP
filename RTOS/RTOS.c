#include "RTOS.h"

static TCB_t task_list[MAX_TASKS];
static uint32_t task_stack[MAX_TASKS][STACK_SIZE];

static uint8_t task_count = 0;
static uint8_t current_task = 0;

extern void RTOS_StartFirstTask(void);

void RTOS_Init(void) {
  task_count = 0;

  for (uint8_t i = 0; i < MAX_TASKS; i++) {
    task_list[i].sp = 0;
    task_list[i].delay = 0;
    task_list[i].state = TASK_READY;
  }
}

int RTOS_CreateTask(TaskFunction_t task) {
  if (task_count >= MAX_TASKS) {
    return -1;
  }

  uint32_t *sp;

  /*
     Stack cua Cortex-M tang xuong.
     Nen ban dau SP tro ve cuoi mang stack.
  */
  sp = &task_stack[task_count][STACK_SIZE - 1];

  /*
     Tao stack frame gia lap nhu CPU vua bi interrupt.

     Khi restore context, CPU se lay:
     xPSR, PC, LR, R12, R3, R2, R1, R0
     de bat dau chay task.
  */

  *(sp--) = 0x01000000;     // xPSR, bit T = 1
  *(sp--) = (uint32_t)task; // PC = dia chi ham task
  *(sp--) = 0xFFFFFFFD;     // LR
  *(sp--) = 0x00000000;     // R12
  *(sp--) = 0x00000000;     // R3
  *(sp--) = 0x00000000;     // R2
  *(sp--) = 0x00000000;     // R1
  *(sp--) = 0x00000000;     // R0

  /*
     Cac thanh ghi R4-R11 duoc luu/khoi phuc bang software
     trong PendSV_Handler sau nay.
  */
  *(sp--) = 0x00000000; // R11
  *(sp--) = 0x00000000; // R10
  *(sp--) = 0x00000000; // R9
  *(sp--) = 0x00000000; // R8
  *(sp--) = 0x00000000; // R7
  *(sp--) = 0x00000000; // R6
  *(sp--) = 0x00000000; // R5
  *(sp--) = 0x00000000; // R4

  task_list[task_count].sp = sp + 1;
  task_list[task_count].delay = 0;
  task_list[task_count].state = TASK_READY;

  task_count++;

  return 0;
}
uint32_t *RTOS_GetCurrentTaskSP(void) { return task_list[current_task].sp; }

void RTOS_Start(void) {
  if (task_count == 0) {
    return;
  }

  current_task = 0;

  RTOS_StartFirstTask();
}