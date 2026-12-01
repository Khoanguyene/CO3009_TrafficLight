#include "fsm_tuning.h"
#include "global.h"
#include "lcd.h"
#include "software_timer.h"
#include <stdio.h>

typedef enum
{
  TUNE_RED,
  TUNE_GREEN,
  TUNE_AMBER,
  TUNE_COLOR_COUNT
} TuningColor;

static TrafficTimings pending;
static TuningColor color;

static void show_value(const char *message)
{
  static const char *const names[] = { "RED", "GRN", "AMB" };
  const unsigned int seconds = color == TUNE_RED ? pending.red :
                               color == TUNE_GREEN ? pending.green : pending.amber;
  char line[LCD_COLUMNS + 1U];

  if (message == NULL)
  {
    snprintf(line, sizeof(line), "TUNE [%s] %02us", names[color], seconds);
    lcd_set_line(0U, line);
  }
  else
  {
    lcd_set_line(0U, message);
  }

  snprintf(line, sizeof(line), "R:%02u G:%02u Y:%02u",
           (unsigned int)pending.red, (unsigned int)pending.green,
           (unsigned int)pending.amber);
  lcd_set_line(1U, line);
}

void fsm_tuning_enter(void)
{
  pending = traffic_timings;
  color = TUNE_RED;
  software_timer_cancel(PHASE_TIMER_ID);
  traffic_apply_phase(ALL_RED_TO_ROAD1);
  show_value(NULL);
}

void fsm_tuning_run(uint8_t select, uint8_t increase, uint8_t decrease)
{
  if (select != 0U)
  {
    color = (TuningColor)((color + 1U) % TUNE_COLOR_COUNT);
  }

  int change = (increase != 0U) - (decrease != 0U);
  if (change != 0)
  {
    uint8_t *value = color == TUNE_RED ? &pending.red :
                     color == TUNE_GREEN ? &pending.green : &pending.amber;
    int next = *value + change;
    if (next >= 1 && next <= 99)
    {
      *value = (uint8_t)next;
    }
  }

  if (select != 0U || change != 0)
  {
    show_value(NULL);
  }
}

uint8_t fsm_tuning_apply(void)
{
  if (pending.red < pending.green + pending.amber + 2U)
  {
    show_value("RED >= G + A + 2");
    return 0U;
  }

  traffic_timings = pending;
  return 1U;
}
