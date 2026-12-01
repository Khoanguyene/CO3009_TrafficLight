#include "traffic_light.h"
#include "main.h"

void traffic_set_pair(TrafficColor road1, TrafficColor road2)
{
  if ((uint32_t)road1 > TRAFFIC_RED ||
      (uint32_t)road2 > TRAFFIC_RED ||
      (road1 == TRAFFIC_GREEN && road2 == TRAFFIC_GREEN))
  {
    road1 = TRAFFIC_RED;
    road2 = TRAFFIC_RED;
  }

  const uint32_t all_pins =
      TL1_A_Pin | TL1_B_Pin | TL2_A_Pin | TL2_B_Pin;

  uint32_t set_pins = 0U;

  if ((road1 & 2U) != 0U) { set_pins |= TL1_A_Pin; }
  if ((road1 & 1U) != 0U) { set_pins |= TL1_B_Pin; }
  if ((road2 & 2U) != 0U) { set_pins |= TL2_A_Pin; }
  if ((road2 & 1U) != 0U) { set_pins |= TL2_B_Pin; }

  const uint32_t reset_pins = all_pins & ~set_pins;

  GPIOB->BSRR = (reset_pins << 16U) | set_pins;
}
