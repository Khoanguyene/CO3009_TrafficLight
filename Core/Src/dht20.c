#include "dht20.h"
#include "main.h"
#include <stddef.h>

#define DHT20_ADDRESS (0x38U << 1U)
#define DHT20_READY_MASK 0x18U
#define DHT20_BUSY_MASK 0x80U
#define I2C_TIMEOUT_MS 5U
#define SAMPLE_PERIOD_MS 2000U

extern I2C_HandleTypeDef hi2c1;

typedef enum
{
  CHECK_STATUS,
  TRIGGER_MEASUREMENT,
  READ_MEASUREMENT
} Dht20Step;

static Dht20Step step;
static uint32_t step_started;
static uint32_t delay_ms = 100U;
static volatile Dht20Reading latest;

static void set_step(Dht20Step next, uint32_t started, uint32_t delay)
{
  step = next;
  step_started = started;
  delay_ms = delay;
}

static void retry_later(Dht20Status error, uint32_t now)
{
  latest.status = error;
  set_step(CHECK_STATUS, now, SAMPLE_PERIOD_MS);
}

static uint8_t dht20_crc(const uint8_t *data)
{
  uint8_t crc = 0xFFU;
  for (uint32_t i = 0U; i < 6U; i++)
  {
    crc ^= data[i];
    for (uint32_t bit = 0U; bit < 8U; bit++)
    {
      crc = (uint8_t)((crc << 1U) ^ ((crc & 0x80U) ? 0x31U : 0U));
    }
  }
  return crc;
}

void dht20_update(void)
{
  const uint32_t now = HAL_GetTick();
  const uint32_t elapsed = now - step_started;
  if (elapsed < delay_ms)
  {
    return;
  }

  if (step == CHECK_STATUS)
  {
    uint8_t status_command = 0x71U;
    uint8_t status;
    if (HAL_I2C_Master_Transmit(&hi2c1, DHT20_ADDRESS, &status_command,
                                1U, I2C_TIMEOUT_MS) != HAL_OK ||
        HAL_I2C_Master_Receive(&hi2c1, DHT20_ADDRESS, &status,
                               1U, I2C_TIMEOUT_MS) != HAL_OK)
    {
      retry_later(DHT20_I2C_ERROR, now);
    }
    else if ((status & DHT20_READY_MASK) != DHT20_READY_MASK)
    {
      retry_later(DHT20_NOT_CALIBRATED, now);
    }
    else
    {
      set_step(TRIGGER_MEASUREMENT, HAL_GetTick(), 10U);
    }
    return;
  }

  if (step == TRIGGER_MEASUREMENT)
  {
    uint8_t command[] = {0xACU, 0x33U, 0x00U};
    if (HAL_I2C_Master_Transmit(&hi2c1, DHT20_ADDRESS, command,
                                sizeof(command), I2C_TIMEOUT_MS) != HAL_OK)
    {
      retry_later(DHT20_I2C_ERROR, now);
    }
    else
    {
      set_step(READ_MEASUREMENT, HAL_GetTick(), 85U);
    }
    return;
  }

  uint8_t frame[7];
  if (HAL_I2C_Master_Receive(&hi2c1, DHT20_ADDRESS, frame,
                             sizeof(frame), I2C_TIMEOUT_MS) != HAL_OK)
  {
    retry_later(DHT20_I2C_ERROR, now);
    return;
  }

  if ((frame[0] & DHT20_BUSY_MASK) != 0U)
  {
    if (elapsed >= 150U)
    {
      retry_later(DHT20_BUSY_TIMEOUT, now);
    }
    return;
  }
  if ((frame[0] & DHT20_READY_MASK) != DHT20_READY_MASK)
  {
    retry_later(DHT20_NOT_CALIBRATED, now);
    return;
  }
  if (dht20_crc(frame) != frame[6])
  {
    retry_later(DHT20_CRC_ERROR, now);
    return;
  }

  const uint32_t humidity = ((uint32_t)frame[1] << 12U) |
                            ((uint32_t)frame[2] << 4U) | (frame[3] >> 4U);
  const uint32_t temperature = ((uint32_t)(frame[3] & 0x0FU) << 16U) |
                               ((uint32_t)frame[4] << 8U) | frame[5];
  latest.humidity_centi_pct = (humidity * 625U + 32768U) >> 16U;
  latest.temperature_centi_c = (int32_t)((temperature * 625U + 16384U) >> 15U) - 5000;
  latest.status = DHT20_OK;
  latest.samples++;

  /* Measure again two seconds after the previous trigger. */
  set_step(TRIGGER_MEASUREMENT, step_started, SAMPLE_PERIOD_MS);
}

uint8_t dht20_get_latest(Dht20Reading *result)
{
  if (result == NULL)
  {
    return 0U;
  }
  *result = latest;
  return result->samples != 0U && result->status == DHT20_OK;
}
