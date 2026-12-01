#ifndef CO3009_DHT20_H
#define CO3009_DHT20_H

#include <stdint.h>

typedef enum
{
  DHT20_OK,
  DHT20_I2C_ERROR,
  DHT20_NOT_CALIBRATED,
  DHT20_BUSY_TIMEOUT,
  DHT20_CRC_ERROR
} Dht20Status;

typedef struct
{
  uint32_t samples;
  int32_t temperature_centi_c;
  uint32_t humidity_centi_pct;
  Dht20Status status;
} Dht20Reading;

/* Call from the scheduler every 10 ms. */
void dht20_update(void);
uint8_t dht20_get_latest(Dht20Reading *result);

#endif
