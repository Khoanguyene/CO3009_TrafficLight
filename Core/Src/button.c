#include "button.h"
#include "main.h"

#define DEBOUNCE_SAMPLES 3U
#define LONG_PRESS_TICKS 100U

typedef struct
{
  GPIO_TypeDef *port;
  uint16_t pin;
} ButtonPin;

typedef struct
{
  uint8_t pressed;
  uint8_t changed_samples;
  uint8_t events;
  uint16_t held_ticks;
} ButtonState;

static const ButtonPin pins[BUTTON_COUNT] =
{
  {GPIOA, GPIO_PIN_8},   /* D7 */
  {GPIOA, GPIO_PIN_9},   /* D8 */
  {GPIOC, GPIO_PIN_7},   /* D9 */
  {GPIOB, GPIO_PIN_6},   /* D10 */
  {GPIOC, GPIO_PIN_13}   /* USER */
};

static ButtonState states[BUTTON_COUNT];

void button_update(void)
{
  for (uint32_t i = 0U; i < BUTTON_COUNT; i++)
  {
    ButtonState *state = &states[i];
    uint8_t pressed =
        HAL_GPIO_ReadPin(pins[i].port, pins[i].pin) == GPIO_PIN_RESET;

    if (pressed != state->pressed)
    {
      state->changed_samples++;
      if (state->changed_samples == DEBOUNCE_SAMPLES)
      {
        state->pressed = pressed;
        state->changed_samples = 0U;
        state->held_ticks = 0U;
        if (pressed != 0U)
        {
          state->events |= BUTTON_EVENT_PRESS;
        }
      }
      continue;
    }

    state->changed_samples = 0U;
    if (state->pressed != 0U && state->held_ticks < LONG_PRESS_TICKS)
    {
      state->held_ticks++;
      if (state->held_ticks == LONG_PRESS_TICKS)
      {
        state->events |= BUTTON_EVENT_LONG_PRESS;
      }
    }
  }
}

uint8_t button_take_events(ButtonId id)
{
  if ((uint32_t)id >= BUTTON_COUNT)
  {
    return 0U;
  }

  uint8_t events = states[id].events;
  states[id].events = 0U;
  return events;
}
