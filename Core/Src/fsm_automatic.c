#include "fsm_automatic.h"
#include "global.h"
#include "software_timer.h"

static uint32_t clearance_ticks(void)
{
  return (traffic_timings.red - traffic_timings.green - traffic_timings.amber)
         * (TICKS_PER_SECOND / 2U);
}

static void enter_phase(TrafficPhase next)
{
  traffic_apply_phase(next);

  uint32_t ticks;
  switch (next)
  {
    case ROAD1_GREEN:
    case ROAD2_GREEN:
      ticks = (uint32_t)traffic_timings.green * TICKS_PER_SECOND;
      break;
    case ROAD1_AMBER:
    case ROAD2_AMBER:
      ticks = (uint32_t)traffic_timings.amber * TICKS_PER_SECOND;
      break;
    default:
      /* Each road stays red through both clearances and the other road's turn. */
      ticks = clearance_ticks();
      break;
  }

  software_timer_start(PHASE_TIMER_ID, ticks);
}

void fsm_automatic_enter(void)
{
  enter_phase(ALL_RED_TO_ROAD1);
}

void fsm_automatic_run(void)
{
  if (software_timer_take_expired(PHASE_TIMER_ID) != 0U)
  {
    enter_phase((TrafficPhase)((traffic_current_phase() + 1U) % TRAFFIC_PHASE_COUNT));
  }
}

void fsm_automatic_remaining(unsigned int *road1, unsigned int *road2)
{
  const TrafficPhase phase = traffic_current_phase();
  const uint32_t ticks = software_timer_remaining(PHASE_TIMER_ID);
  const uint32_t clearance = clearance_ticks();
  const uint32_t green = (uint32_t)traffic_timings.green * TICKS_PER_SECOND;
  const uint32_t amber = (uint32_t)traffic_timings.amber * TICKS_PER_SECOND;
  uint32_t other = ticks + clearance;

  if (phase == ALL_RED_TO_ROAD1 || phase == ALL_RED_TO_ROAD2)
  {
    other += green + amber;
  }
  else if (phase == ROAD1_GREEN || phase == ROAD2_GREEN)
  {
    other += amber;
  }

  /* Round up so a phase displays 01 until its final tick. */
  const unsigned int active_seconds = (ticks + TICKS_PER_SECOND - 1U) / TICKS_PER_SECOND;
  const unsigned int other_seconds = (other + TICKS_PER_SECOND - 1U) / TICKS_PER_SECOND;
  const uint8_t road1_turn = phase <= ROAD1_AMBER;
  *road1 = road1_turn ? active_seconds : other_seconds;
  *road2 = road1_turn ? other_seconds : active_seconds;
}
