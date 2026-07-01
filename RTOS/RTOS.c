#include "RTOS.h"
#include "Interrupt.h"

#define RTOS_CPU_CLOCK_HZ 8000000UL

#define SYSTICK_CTRL (*(volatile uint32_t *)0xE000E010)
#define SYSTICK_LOAD (*(volatile uint32_t *)0xE000E014)
#define SYSTICK_VAL  (*(volatile uint32_t *)0xE000E018)

#define SCB_ICSR  (*(volatile uint32_t *)0xE000ED04)
#define SCB_SHPR3 (*(volatile uint32_t *)0xE000ED20)

TCB_t task_list[MAX_TASKS];
/* Danh sách các task  gồm max mà MAX_TASK đã đc đặt ra*/
uint32_t task_stack[MAX_TASKS][STACK_SIZE];
/*tạo mảng stack cho các task*/

uint8_t task_count = 0;
uint8_t current_task = 0;

extern void RTOS_StartFirstTask(void);

void RTOS_Init(void)
{
    task_count = 0;
    current_task = 0;

    for (uint8_t i = 0; i < MAX_TASKS; i++)
    {
        task_list[i].sp = 0;
        task_list[i].delay = 0;
        task_list[i].state = TASK_READY;
        task_list[i].priority = 0;

    }
}
/* RTOS_init dùng để reset hệ thống RTOS đem về rõng */

int RTOS_CreateTask(TaskFunction_t task, uint8_t priority)
{
    if (task_count >= MAX_TASKS)
    {
        return -1;
    }
    /* kiểm tra xem số lượng task đã đạt max chưa, nếu rồi thì return -1 */

    uint32_t *sp;

    sp = &task_stack[task_count][STACK_SIZE - 1];

    *(sp--) = 0x01000000;     // xPSR
    *(sp--) = (uint32_t)task; // PC
    *(sp--) = 0xFFFFFFFD;     // LR
    *(sp--) = 0x00000000;     // R12
    *(sp--) = 0x00000000;     // R3
    *(sp--) = 0x00000000;     // R2
    *(sp--) = 0x00000000;     // R1
    *(sp--) = 0x00000000;     // R0
    // đây là các thanh ghi lõi hệ thống sẽ tự cất và đưa ra stack

    *(sp--) = 0x00000000;     // R11
    *(sp--) = 0x00000000;     // R10
    *(sp--) = 0x00000000;     // R9
    *(sp--) = 0x00000000;     // R8
    *(sp--) = 0x00000000;     // R7
    *(sp--) = 0x00000000;     // R6
    *(sp--) = 0x00000000;     // R5
    *(sp--) = 0x00000000;     // R4
    // các thanh ghi R4-R11 là các thanh ghi mà hệ thống không tự động lưu, nên ta phải tự lưu vào stack

    task_list[task_count].sp = sp + 1;// địa chỉ stack pointer của task hiện tại R4
    task_list[task_count].delay = 0;
    task_list[task_count].state = TASK_READY;
    task_list[task_count].priority = priority;


    task_count++;

    return 0;
}

static void RTOS_SysTick_Init(void)
{
    SYSTICK_LOAD = (RTOS_CPU_CLOCK_HZ / 1000UL) - 1UL;
    SYSTICK_VAL = 0;

    SYSTICK_CTRL = (1 << 2) | (1 << 1) | (1 << 0);
    // khi VAL đếm về 0 thì xảy ra ngắt tới hàm SysTick_Handler() ở Interrupt
}

void RTOS_IdleTask(void)
{
    while (1)
    {
        __asm volatile ("wfi");
    }
}
//hàm rảnh

void RTOS_Start(void)
{
    if (task_count == 0)
    {
        return;
    }

    RTOS_CreateTask(RTOS_IdleTask, RTOS_IDLE_PRIORITY);
    // tạo task idle (là task rảnh) để chạy khi không có task nào khác chạy

    current_task = 0;

    SCB_SHPR3 &= ~((0xFFUL << 16) | (0xFFUL << 24));
    SCB_SHPR3 |=  ((0xFFUL << 16) | (0xFEUL << 24));
    //systich có độ ưu tiên cao hơn PendSV, để khi xảy ra ngắt systick thì sẽ chạy trước PendSV

    RTOS_SysTick_Init();
    // xảy ra ngắt systick để chạy hàm RTOS_TickHandler() ở Interrupt 
    RTOS_StartFirstTask();
    //chay task đầu tiên
}
/*
systick chưa xảy ra ngắt ngay mà khi chạy task đầu tiên sau 1 thời gian
sẽ xảy ra ngắt lúc này giảm delay chọn task khác mới xảy ra cứ
*/
void RTOS_Delay(uint32_t ms)
{
    if (ms == 0)
    {
        return;
    }

    task_list[current_task].delay = ms;
    task_list[current_task].state = TASK_BLOCKED;

    RTOS_RequestContextSwitch();
}

void RTOS_TickHandler(void)
{
    for (uint8_t i = 0; i < task_count; i++)
    {
        if (task_list[i].state == TASK_BLOCKED)
        {
            if (task_list[i].delay > 0)
            {
                task_list[i].delay--;
                // nếu task đang bị block và có delay thì giảm delay đi 1  

                if (task_list[i].delay == 0)
                {
                    task_list[i].state = TASK_READY;
                    // nếu delay = 0 thì chuyển task sang trạng thái ready
                }
            }
        }
    }
}
// delay >0  giảm delay đi 1, delay =0 thì chuyển sang trạng thái ready

void RTOS_Scheduler(void)
{
    uint8_t best_task = current_task;
    uint8_t best_priority = 0;
    uint8_t found = 0;

    uint8_t index = current_task;

    for (uint8_t i = 0; i < task_count; i++)
    {
        index++;

        if (index >= task_count)
        {
            index = 0;
        }

        if (task_list[index].state == TASK_READY)
        {
            if (!found || task_list[index].priority > best_priority)
            {
                best_task = index;
                best_priority = task_list[index].priority;
                found = 1;
            }
        }
    }

    if (found)
    {
        current_task = best_task;
    }
}

void RTOS_SaveCurrentTaskSP(uint32_t *sp)
{
    task_list[current_task].sp = sp;
}

uint32_t *RTOS_GetCurrentTaskSP(void)
{
    return task_list[current_task].sp;
}

void RTOS_RequestContextSwitch(void)
{
    SCB_ICSR |= (1 << 28);
    // PendSV exception sẽ đc chạy đến hàm PendSV_Handler() ở port
}
