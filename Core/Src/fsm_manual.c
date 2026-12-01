#include "fsm_manual.h"
#include "global.h"
#include "software_timer.h"

static uint8_t ready;

static void enter_phase(TrafficPhase phase)
{
  traffic_apply_phase(phase);

  uint32_t hold_ticks = 0U;
  if (phase == ALL_RED_TO_ROAD1 || phase == ALL_RED_TO_ROAD2)
  {
    hold_ticks = TICKS_PER_SECOND;
  }
  else if (phase == ROAD1_AMBER || phase == ROAD2_AMBER)
  {
    hold_ticks = (uint32_t)traffic_timings.amber * TICKS_PER_SECOND;
  }

  ready = 0U;
  software_timer_start(PHASE_TIMER_ID, hold_ticks);
}

void fsm_manual_enter(void)
{
  enter_phase(ALL_RED_TO_ROAD1);
}

void fsm_manual_run(uint8_t advance)
{
  ready |= software_timer_take_expired(PHASE_TIMER_ID);
  if (advance != 0U && ready != 0U)
  {
    enter_phase((TrafficPhase)((traffic_current_phase() + 1U) % TRAFFIC_PHASE_COUNT));
  }
}
