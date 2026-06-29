#ifndef RTOS_H
#define RTOS_H

#include <stdint.h>

#define MAX_TASKS 4
#define STACK_SIZE 128

#define TASK_READY 0
#define TASK_BLOCKED 1

typedef void (*TaskFunction_t)(void);

typedef struct {
  uint32_t *sp;
  uint32_t delay;
  uint8_t state;
} TCB_t;

void RTOS_Init(void);
int RTOS_CreateTask(TaskFunction_t task);
void RTOS_Start(void);

uint32_t *RTOS_GetCurrentTaskSP(void);

#endif