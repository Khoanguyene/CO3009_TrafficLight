#include "global.h"

TrafficMode current_mode = MODE_AUTOMATIC;
TrafficTimings traffic_timings = { .red = 7U, .green = 3U, .amber = 2U };

static TrafficPhase current_phase = ALL_RED_TO_ROAD1;

static const TrafficColor colors[TRAFFIC_PHASE_COUNT][2] =
{
  [ALL_RED_TO_ROAD1] = { TRAFFIC_RED,   TRAFFIC_RED },
  [ROAD1_GREEN]     = { TRAFFIC_GREEN, TRAFFIC_RED },
  [ROAD1_AMBER]     = { TRAFFIC_AMBER, TRAFFIC_RED },
  [ALL_RED_TO_ROAD2] = { TRAFFIC_RED,   TRAFFIC_RED },
  [ROAD2_GREEN]     = { TRAFFIC_RED,   TRAFFIC_GREEN },
  [ROAD2_AMBER]     = { TRAFFIC_RED,   TRAFFIC_AMBER }
};

void traffic_apply_phase(TrafficPhase phase)
{
  current_phase = phase;
  traffic_set_pair(colors[phase][0], colors[phase][1]);
}

TrafficPhase traffic_current_phase(void)
{
  return current_phase;
}

void traffic_current_colors(TrafficColor *road1, TrafficColor *road2)
{
  *road1 = colors[current_phase][0];
  *road2 = colors[current_phase][1];
}
