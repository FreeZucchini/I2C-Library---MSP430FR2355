#include <msp430.h>
#include "I2C.h"
#include <stdint.h>
#include <stdbool.h>

uint8_t slaveAddr = 0x60;


uint32_t OUT_P_MSB;
uint32_t OUT_P_CSB;
uint32_t OUT_P_LSB;
uint32_t OUT_T_MSB;
uint32_t OUT_T_LSB;

int main(void) {

    configB0I2C();
    singleMasterConfig();
    masterMode = IDLE_MODE;

    UCB0IE |= UCTXIE;
    UCB0IE |= UCRXIE;
    __enable_interrupt();

    startWrite(slaveAddr, 0x26, 0xB8);
    while(masterMode != IDLE_MODE);
    startWrite(slaveAddr, 0x13, 0x07);
    while(masterMode != IDLE_MODE);

    startWrite(slaveAddr, 0x26, 0xB9);
    while(masterMode != IDLE_MODE);

    uint8_t STA = 0;
    while ((STA & 0x08) == 0) {
        uint8_t STA = startRead(slaveAddr, 0x00);
    }
    OUT_P_MSB = startRead(slaveAddr, 0x01);
    OUT_P_CSB = startRead(slaveAddr, 0x02);
    OUT_P_LSB = startRead(slaveAddr, 0x03);
    OUT_T_MSB = startRead(slaveAddr, 0x04);
    OUT_T_LSB = startRead(slaveAddr, 0x05);

    while(1);

}
