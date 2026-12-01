#include "software_timer.h"

typedef struct
{
  uint32_t remaining;
  uint8_t expired;
} SoftwareTimer;

static SoftwareTimer timers[SOFTWARE_TIMER_COUNT];

void software_timer_start(uint8_t id, uint32_t ticks)
{
  if (id < SOFTWARE_TIMER_COUNT)
  {
    timers[id].remaining = ticks;
    timers[id].expired = (ticks == 0U);
  }
}

void software_timer_cancel(uint8_t id)
{
  if (id < SOFTWARE_TIMER_COUNT)
  {
    timers[id] = (SoftwareTimer){0};
  }
}

/* Called periodically by the dispatcher in main, outside the TIM2 ISR. */
void software_timer_update(void)
{
  for (uint32_t i = 0U; i < SOFTWARE_TIMER_COUNT; i++)
  {
    SoftwareTimer *timer = &timers[i];
    if (timer->remaining > 0U)
    {
      timer->remaining--;
      if (timer->remaining == 0U)
      {
        timer->expired = 1U;
      }
    }
  }
}

uint32_t software_timer_remaining(uint8_t id)
{
  return (id < SOFTWARE_TIMER_COUNT) ? timers[id].remaining : 0U;
}

uint8_t software_timer_take_expired(uint8_t id)
{
  if (id >= SOFTWARE_TIMER_COUNT)
  {
    return 0U;
  }

  uint8_t expired = timers[id].expired;
  timers[id].expired = 0U;
  return expired;
}
