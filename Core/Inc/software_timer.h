#ifndef CO3009_SOFTWARE_TIMER_H
#define CO3009_SOFTWARE_TIMER_H

#include <stdint.h>

#define SOFTWARE_TIMER_COUNT 4U

/* Timer lengths are expressed in 10 ms ticks. */
void software_timer_start(uint8_t id, uint32_t ticks);
void software_timer_cancel(uint8_t id);
void software_timer_update(void);
uint32_t software_timer_remaining(uint8_t id);
uint8_t software_timer_take_expired(uint8_t id);

#endif
