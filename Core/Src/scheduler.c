#include "scheduler.h"
#include "main.h"
#include <stddef.h>

#define SCH_MAX_TASKS 16U

typedef struct Task
{
  void (*function)(void);
  volatile uint32_t delay;
  uint32_t period;
  uint32_t id;
  struct Task *next;
} Task;

static Task slots[SCH_MAX_TASKS];
static Task *volatile head;
static volatile uint32_t overdue_ticks;
static uint32_t next_id;

/* Call in main with interrupts masked. Delay is relative to the queue origin. */
static void insert_task(Task *task, uint32_t delay)
{
  Task *current = head;
  Task *previous = NULL;

  while (current != NULL && delay >= current->delay)
  {
    delay -= current->delay;
    previous = current;
    current = current->next;
  }

  task->delay = delay;
  task->next = current;
  if (current != NULL)
  {
    current->delay -= delay;
  }

  if (previous == NULL)
  {
    head = task;
  }
  else
  {
    previous->next = task;
  }
}

/* After removing a due head, carry elapsed ticks to the new head. */
static void advance_head(void)
{
  if (head == NULL)
  {
    overdue_ticks = 0U;
  }
  else if (head->delay > overdue_ticks)
  {
    head->delay -= overdue_ticks;
    overdue_ticks = 0U;
  }
  else
  {
    overdue_ticks -= head->delay;
    head->delay = 0U;
  }
}

void SCH_Init(void)
{
  uint32_t primask = __get_PRIMASK();
  __disable_irq();

  head = NULL;
  overdue_ticks = 0U;
  next_id = 1U;
  for (uint32_t i = 0U; i < SCH_MAX_TASKS; i++)
  {
    slots[i] = (Task){0};
  }

  __set_PRIMASK(primask);
}

/* Called from TIM2. A delay of zero means that the head is ready. */
void SCH_Update(void)
{
  Task *task = head;
  if (task == NULL)
  {
    return;
  }

  if (task->delay > 0U)
  {
    task->delay--;
  }
  else if (overdue_ticks < UINT32_MAX)
  {
    overdue_ticks++;
  }
}

uint32_t SCH_Add_Task(void (*function)(void), uint32_t delay, uint32_t period)
{
  if (function == NULL)
  {
    return SCH_INVALID_TASK_ID;
  }

  uint32_t primask = __get_PRIMASK();
  __disable_irq();

  uint32_t id = SCH_INVALID_TASK_ID;
  if (delay <= UINT32_MAX - overdue_ticks)
  {
    for (uint32_t i = 0U; i < SCH_MAX_TASKS; i++)
    {
      if (slots[i].id == SCH_INVALID_TASK_ID)
      {
        slots[i].function = function;
        slots[i].period = period;
        slots[i].id = next_id++;
        if (next_id == SCH_INVALID_TASK_ID)
        {
          next_id = 1U;
        }
        insert_task(&slots[i], delay + overdue_ticks);
        id = slots[i].id;
        break;
      }
    }
  }

  __set_PRIMASK(primask);
  return id;
}

uint8_t SCH_Delete_Task(uint32_t task_id)
{
  uint32_t primask = __get_PRIMASK();
  __disable_irq();

  Task *task = head;
  Task *previous = NULL;
  while (task != NULL && task->id != task_id)
  {
    previous = task;
    task = task->next;
  }

  if (task == NULL)
  {
    __set_PRIMASK(primask);
    return 0U;
  }

  if (task->next != NULL)
  {
    task->next->delay += task->delay;
  }

  if (previous == NULL)
  {
    head = task->next;
    advance_head();
  }
  else
  {
    previous->next = task->next;
  }

  *task = (Task){0};
  __set_PRIMASK(primask);
  return 1U;
}

void SCH_Dispatch_Tasks(void)
{
  uint32_t primask = __get_PRIMASK();
  __disable_irq();

  Task *task = head;
  if (task == NULL || task->delay != 0U)
  {
    __set_PRIMASK(primask);
    return;
  }

  void (*function)(void) = task->function;
  head = task->next;
  if (task->period == 0U)
  {
    *task = (Task){0};
  }
  else
  {
    /* The next deadline is measured from the scheduled release. */
    insert_task(task, task->period);
  }
  advance_head();

  __set_PRIMASK(primask);
  function();
}
