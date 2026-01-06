/*
 * I2C.cpp
 *
 *  Created on: 11/09/2025
 *      Author: Ramanujan
 */

#include <msp430.h>
#include "I2C.h"
#include <stdint.h>

// Done
void configB0I2C() {
    // Setup B0 for I2C
    P1SEL1 &= ~BIT3;
    P1SEL0 |= BIT3;     // P1.3 = SCL

    P1SEL1 &= ~BIT2;
    P1SEL0 |= BIT2;     // P1.2 = SDA

    PM5CTL0 &= ~LOCKLPM5;
}

//Done
void singleMasterConfig()
{
    // Release software reset to change registers
    UCB0CTLW0 |= UCSWRST;

    UCB0CTLW0 |= UCSSEL_3;  // choose SMCLK (1MHz)

    UCB0BRW = 10;   // Standard I2C frequency = 100kHz so set divider to 10

    UCB0CTLW0 |= UCMODE_3;  // I2C mode
    UCB0CTLW0 |= UCMST;     // set as master
    UCB0CTLW0 |= UCSYNC;     // set to synchronous mode

    UCB0I2CSA = 0x60;

    UCB0CTLW0 &= ~UCSWRST;
}

void startWrite(uint8_t slaveAddr, uint8_t writeAddr, uint8_t data) {
    masterMode = TX_REG_ADDR_MODE;
    regAddr = writeAddr;
    writeData = data;
    txByteCtr = 1;
    rxByteCtr = 0;

    UCB0I2CSA = slaveAddr;
    UCB0IFG &= ~(UCTXIFG + UCRXIFG);    // Clear any pending interrupts
    UCB0IE |= UCTXIE;
    UCB0IE &= ~UCRXIE;

    UCB0CTLW0 |= UCTR + UCTXSTT;
}

void startRead(uint8_t slaveAddr, uint8_t readAddr) {
    masterMode = TX_REG_ADDR_MODE;
    regAddr = readAddr;
    txByteCtr = 0;
    rxByteCtr = 1;

    UCB0I2CSA = slaveAddr;
    UCB0IFG &= ~(UCTXIFG + UCRXIFG);    // Clear any pending interrupts
    UCB0IE |= UCTXIE;
    UCB0IE &= ~UCRXIE;

    UCB0CTLW0 |= UCTR + UCTXSTT;
}

#pragma vector = EUSCI_B0_VECTOR
__interrupt void EUSCI_B0_ISR(void) {
    switch (UCB0IV)
    {
        case 0x16: // Vector 22: RXIFG0
            readData = UCB0RXBUF;
            UCB0IE &= ~UCRXIE;
            masterMode = IDLE_MODE;
            break;
        case 0x18: // Vector 24: TXIFG0
            switch(masterMode)
            {
                case TX_REG_ADDR_MODE:
                    UCB0TXBUF = regAddr;
                    if(rxByteCtr)
                    {
                        masterMode = RX_DATA_MODE;
                    }
                    else
                    {
                        masterMode = TX_DATA_MODE;
                    }
                    break;
                case RX_DATA_MODE:
                    UCB0IE &= ~UCTXIE;
                    UCB0IE |= UCRXIE;
                    readData = UCB0RXBUF;
                    UCB0CTLW0 &= ~UCTR;
                    UCB0CTLW0 |= UCTXSTT;
                    while(UCB0CTLW0 & UCTXSTT);
                    UCB0CTLW0 |= UCTXSTP;
                    break;

                case TX_DATA_MODE:
                    if(txByteCtr)
                    {
                        UCB0TXBUF = writeData;
                        txByteCtr--;
                        UCB0CTLW0 |= UCTXSTP;
                        masterMode = IDLE_MODE;
                        UCB0IE &= ~UCTXIE;
                    }
                    break;
                default:
                    break;
            }
            break;
        default:
            break;
    }
}

