#ifndef BNO085_H
#define BNO085_H

#include <stdbool.h>
#include <stdint.h>

/*
 * Minimal BNO085 driver over I2C (SHTP protocol, polling, no INT pin).
 * Enables Game Rotation Vector (gyro + accel fusion, no magnetometer,
 * good indoors) and Calibrated Gyroscope, both at 100 Hz.
 */
typedef struct {
    bool     valid;        /* at least one rotation report received */
    float    yaw_deg;      /* -180..180, relative to bno085_zero_yaw() */
    float    pitch_deg;
    float    roll_deg;
    float    gyro_z_dps;   /* yaw rate, deg/s */
    uint8_t  accuracy;     /* 0 = unreliable .. 3 = high */
    uint32_t count;        /* rotation reports received */
} bno085_data_t;

/* addr: 0x4A (SA0 = GND) or 0x4B (SA0 = 3V3). Returns false if no device. */
bool bno085_init(int i2c_port, int sda_gpio, int scl_gpio, uint8_t addr);
/* Read every pending report. Call at least every 50 ms. */
void bno085_poll(void);
const bno085_data_t *bno085_get(void);
/* Make the current heading 0 deg. */
void bno085_zero_yaw(void);

#endif