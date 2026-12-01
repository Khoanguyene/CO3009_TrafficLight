#ifndef CO3009_SCHEDULER_H
#define CO3009_SCHEDULER_H

#include <stdint.h>

#define SCH_INVALID_TASK_ID 0U

void SCH_Init(void);
void SCH_Update(void);
void SCH_Dispatch_Tasks(void);

/* Delay and period are in ticks. A period of zero runs the task once. */
uint32_t SCH_Add_Task(void (*function)(void), uint32_t delay, uint32_t period);

/* Returns 1 if a queued task was removed, or 0 otherwise. */
uint8_t SCH_Delete_Task(uint32_t task_id);

#endif
