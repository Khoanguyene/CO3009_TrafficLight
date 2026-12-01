#ifndef CO3009_BUTTON_H
#define CO3009_BUTTON_H

#include <stdint.h>

typedef enum
{
  BUTTON_D7,
  BUTTON_D8,
  BUTTON_D9,
  BUTTON_D10,
  BUTTON_USER,
  BUTTON_COUNT
} ButtonId;

#define BUTTON_EVENT_PRESS       0x01U
#define BUTTON_EVENT_LONG_PRESS  0x02U

/* Call once every 10 ms from a scheduler task. */
void button_update(void);

/* Read and clear events for one button. */
uint8_t button_take_events(ButtonId id);

#endif
