#ifndef TRAFFIC_LIGHT_H
#define TRAFFIC_LIGHT_H

typedef enum
{
  TRAFFIC_OFF   = 0U,  // 00
  TRAFFIC_AMBER = 1U,  // 01
  TRAFFIC_GREEN = 2U,  // 10
  TRAFFIC_RED   = 3U   // 11
} TrafficColor;

void traffic_set_pair(TrafficColor road1, TrafficColor road2);

#endif
