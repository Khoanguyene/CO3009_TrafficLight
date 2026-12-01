#ifndef CO3009_FSM_TUNING_H
#define CO3009_FSM_TUNING_H

#include <stdint.h>

void fsm_tuning_enter(void);
void fsm_tuning_run(uint8_t select, uint8_t increase, uint8_t decrease);
uint8_t fsm_tuning_apply(void);

#endif
