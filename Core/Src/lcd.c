#include "lcd.h"
#include "main.h"
#include <stddef.h>
#include <string.h>

#define LCD_ADDRESS (0x21U << 1U)
#define LCD_BACKLIGHT 0x08U
#define LCD_ENABLE 0x04U
#define LCD_RS 0x01U
#define LCD_TIMEOUT_MS 5U
#define LCD_CELLS (LCD_ROWS * LCD_COLUMNS)

extern I2C_HandleTypeDef hi2c1;

typedef enum
{
  LCD_INIT_PORT,
  LCD_INIT_NIBBLE,
  LCD_INIT_COMMAND
} InitWrite;

typedef struct
{
  uint8_t value;
  InitWrite write;
  uint16_t wait_after_ms;
} InitStep;

static const InitStep init_steps[] =
{
  /* Hold E, R/W and RS low before sending the 4-bit reset sequence. */
  {LCD_BACKLIGHT, LCD_INIT_PORT, 1000U},
  {0x30U, LCD_INIT_NIBBLE, 5U}, {0x30U, LCD_INIT_NIBBLE, 5U},
  {0x30U, LCD_INIT_NIBBLE, 1U}, {0x20U, LCD_INIT_NIBBLE, 1U},
  {0x28U, LCD_INIT_COMMAND, 1U}, {0x08U, LCD_INIT_COMMAND, 1U},
  {0x01U, LCD_INIT_COMMAND, 3U}, {0x06U, LCD_INIT_COMMAND, 1U},
  {0x0CU, LCD_INIT_COMMAND, 1U}
};

static uint8_t init_index;
static uint32_t waited_since;
static uint32_t wait_ms = 50U;

static char desired[LCD_ROWS][LCD_COLUMNS] =
{
  "                ",
  "                "
};
static char shown[LCD_ROWS][LCD_COLUMNS];
static uint8_t next_cell;

static void encode_nibble(uint8_t *bytes, uint8_t value, uint8_t rs)
{
  const uint8_t port = (value & 0xF0U) | LCD_BACKLIGHT | rs;
  bytes[0] = port;
  bytes[1] = port | LCD_ENABLE;
  bytes[2] = port;
}

static void encode_byte(uint8_t *bytes, uint8_t value, uint8_t rs)
{
  encode_nibble(bytes, value, rs);
  encode_nibble(bytes + 3, (uint8_t)(value << 4U), rs);
}

static void recover_later(void)
{
  init_index = 0U;
  waited_since = HAL_GetTick();
  wait_ms = 1000U;
}

void lcd_set_line(uint8_t row, const char *text)
{
  if (row >= LCD_ROWS || text == NULL)
  {
    return;
  }

  uint8_t i = 0U;
  while (i < LCD_COLUMNS && *text != '\0')
  {
    desired[row][i++] = *text++;
  }
  while (i < LCD_COLUMNS)
  {
    desired[row][i++] = ' ';
  }
}

void lcd_update(void)
{
  if (HAL_GetTick() - waited_since < wait_ms)
  {
    return;
  }

  if (init_index < sizeof(init_steps) / sizeof(init_steps[0]))
  {
    const InitStep *step = &init_steps[init_index];
    uint8_t bytes[6];
    uint16_t length;
    if (step->write == LCD_INIT_PORT)
    {
      bytes[0] = step->value;
      length = 1U;
    }
    else if (step->write == LCD_INIT_NIBBLE)
    {
      encode_nibble(bytes, step->value, 0U);
      length = 3U;
    }
    else
    {
      encode_byte(bytes, step->value, 0U);
      length = 6U;
    }

    if (HAL_I2C_Master_Transmit(&hi2c1, LCD_ADDRESS, bytes, length,
                                LCD_TIMEOUT_MS) != HAL_OK)
    {
      recover_later();
      return;
    }

    init_index++;
    waited_since = HAL_GetTick();
    wait_ms = step->wait_after_ms;
    if (init_index == sizeof(init_steps) / sizeof(init_steps[0]))
    {
      memset(shown, ' ', sizeof(shown));
      next_cell = 0U;
    }
    return;
  }

  for (uint8_t i = 0U; i < LCD_CELLS; i++)
  {
    const uint8_t row = next_cell / LCD_COLUMNS;
    const uint8_t column = next_cell % LCD_COLUMNS;
    next_cell = (uint8_t)((next_cell + 1U) % LCD_CELLS);

    const char value = desired[row][column];
    if (value == shown[row][column])
    {
      continue;
    }

    const uint8_t address = (uint8_t)(0x80U + row * 0x40U + column);
    uint8_t bytes[12];
    encode_byte(bytes, address, 0U);
    encode_byte(bytes + 6, (uint8_t)value, LCD_RS);

    if (HAL_I2C_Master_Transmit(&hi2c1, LCD_ADDRESS, bytes, sizeof(bytes),
                                LCD_TIMEOUT_MS) != HAL_OK)
    {
      recover_later();
    }
    else
    {
      shown[row][column] = value;
    }
    return;
  }
}
