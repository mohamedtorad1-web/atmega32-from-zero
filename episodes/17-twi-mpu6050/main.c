/*
  ATmega32 from Zero - Episode 17: TWI (I2C) Part 2: Motion Sensor MPU6050
  Interface: TWI
  Channel: Torad Robo Kids - https://www.youtube.com/@toradrobokids-u1x
  Code: https://github.com/mohamedtorad1-web/atmega32-from-zero
  Clock: 16 MHz crystal (fuses: lfuse 0xFF, hfuse 0xC9)

  Wiring:
    - MPU6050 VCC -> 5V, GND -> GND
    - SDA -> PC1, SCL -> PC0
*/

// Read the accelerometer and gyroscope, then work out the tilt.
#include <avr/io.h>
#include <stdio.h>
#include <math.h>
#include <util/delay.h>
#include "twi.h"
#include "uart.h"

#define MPU 0x68

int main(void) {
    uint8_t b[14];
    twi_init();
    uart_init(9600);
    twi_write_reg(MPU, 0x6B, 0x00);                 // wake the sensor up

    while (1) {
        twi_read_regs(MPU, 0x3B, b, 14);            // 14 bytes from ACCEL_XOUT_H
        int16_t ax = (b[0] << 8) | b[1], ay = (b[2] << 8) | b[3], az = (b[4] << 8) | b[5];
        int16_t gz = (b[12] << 8) | b[13];
        float roll = atan2(ay, az) * 57.3;
        float pitch = atan2(-ax, sqrt((float)ay * ay + (float)az * az)) * 57.3;
        printf("roll %d  pitch %d  turn %d deg/s\n", (int)roll, (int)pitch, gz / 131);
        _delay_ms(200);
    }
}
