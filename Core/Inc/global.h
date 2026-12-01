#ifndef CO3009_GLOBAL_H
#define CO3009_GLOBAL_H

#include "traffic_light.h"
#include <stdint.h>

#define TICKS_PER_SECOND 100U
#define PHASE_TIMER_ID 0U

typedef enum
{
  MODE_AUTOMATIC,
  MODE_MANUAL,
  MODE_TUNING
} TrafficMode;

typedef enum
{
  ALL_RED_TO_ROAD1,
  ROAD1_GREEN,
  ROAD1_AMBER,
  ALL_RED_TO_ROAD2,
  ROAD2_GREEN,
  ROAD2_AMBER,
  TRAFFIC_PHASE_COUNT
} TrafficPhase;

typedef struct
{
  uint8_t red;
  uint8_t green;
  uint8_t amber;
} TrafficTimings;

extern TrafficMode current_mode;
extern TrafficTimings traffic_timings;

void traffic_apply_phase(TrafficPhase phase);
TrafficPhase traffic_current_phase(void);
void traffic_current_colors(TrafficColor *road1, TrafficColor *road2);

#endif
