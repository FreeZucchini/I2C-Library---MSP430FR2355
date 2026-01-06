/*
 * bmp390.cpp
 *
 *  Created on: 7/09/2025
 *      Author: Ramanujan
 */

#include <msp430.h>
#include "bmp390.h"
#include <stdint.h>


// BMP390 Register Map

#define CMD             0x7E
#define CONFIG          0x1F
#define ODR             0x1D
#define OSR             0x1C
#define PWR_CTRL        0x1B
#define IF_CONF         0x1A
#define INT_CTRL        0x19

#define FIFO_CONFIG_2   0x18
#define FIFO_CONFIG_1   0x17
#define FIFO_WTM_1      0x16
#define FIFO_WTM_0      0x15
#define FIFO_DATA       0x14
#define FIFO_LENGTH_1   0x13
#define FIFO_LENGTH_0   0x12

#define INT_STATUS      0x11
#define EVENT           0x10

// Sensor time data
#define SENSORTIME_2    0x0E
#define SENSORTIME_1    0x0D
#define SENSORTIME_0    0x0C

// Temperature data
#define DATA_5          0x09
#define DATA_4          0x08
#define DATA_3          0x07

// Pressure data
#define DATA_2          0x06
#define DATA_1          0x05
#define DATA_0          0x04

#define STATUS          0x03
#define ERR_REG         0x02
#define REV_ID          0x01
#define CHIP_ID         0x00






