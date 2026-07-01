#ifndef RTOS_H
#define RTOS_H

#include <stdint.h>

#define MAX_TASKS   5
#define STACK_SIZE  128

#define TASK_READY    0
#define TASK_BLOCKED  1

#define RTOS_IDLE_PRIORITY 0

typedef void (*TaskFunction_t)(void);



typedef struct
{
    uint32_t *sp;
    uint32_t delay;
    uint8_t state;
    uint8_t priority;


} TCB_t;





void RTOS_Init(void);
int RTOS_CreateTask(TaskFunction_t task, uint8_t priority);
void RTOS_Start(void);

void RTOS_Delay(uint32_t ms);
void RTOS_TickHandler(void);

void RTOS_Scheduler(void);
void RTOS_SaveCurrentTaskSP(uint32_t *sp);
uint32_t *RTOS_GetCurrentTaskSP(void);
void RTOS_RequestContextSwitch(void);

void RTOS_IdleTask(void);



#endif