/*
 * I2C.h
 *
 *  Created on: 11/09/2025
 *      Author: Ramanujan
 */

#ifndef I2C_H_
#define I2C_H_

#include <stdint.h>
#include <stdbool.h>

volatile uint8_t readData;
volatile uint8_t txByteCtr;
volatile uint8_t rxByteCtr;

volatile uint8_t regAddr;
volatile uint8_t writeData;

typedef enum i2cModeEnum{
    IDLE_MODE,
    TX_REG_ADDR_MODE,
    TX_DATA_MODE,
    RX_DATA_MODE
} i2cMode;

i2cMode masterMode;

void configB0I2C();
void singleMasterConfig();
void startWrite(uint8_t slaveAddr, uint8_t writeAddr, uint8_t data);
void startRead(uint8_t slaveAddr, uint8_t readAddr);




#endif /* I2C_H_ */
