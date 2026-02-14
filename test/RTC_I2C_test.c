/**********************************************************************************************
/ Author:   Gabe Story
/ Date:     02.10.2026
/ Class:    EELE 465 -- Microcontroller App.
/ Project:  3 -- LED bar, uART, I2C/RTC
/ Purpose:  This is subsytem code to develop the I2C/RTC policy
**********************************************************************************************/

#include <msp430fr2153.h>
#include <stdbool.h>
#include <stdint.h>
#include "eUSCI.h"
#include "RTC.h"

MCP7940N_time DisplayTime;       // global variable to see while debugging
MCP7940N_time TimeSet;

int main(void)
{
    // Stop the watchdog timer
    WDTCTL = WDTPW | WDTHOLD;

    // I2C init.
    init_eUSCI_B0();
    init_I2C_ports();

    PM5CTL0 &= ~LOCKLPM5;
    UCB0IE |= UCTXIE0;
    UCB0IE |= UCRXIE0;
    __enable_interrupt();

    // the following set the time in the RTC to (02.10.2026 -- 22:14:07 pm)
    TimeSet.seconds = 7;
    TimeSet.minutes = 14;
    TimeSet.hours = 22;
    TimeSet.weekday = 2;
    TimeSet.date = 10;
    TimeSet.month = 2;
    TimeSet.year = 26;

    // Send to RTC
    // MCP7940N_SetTime(&TimeSet);


/************************************
* This section receives time, storing
* it in a buffer
***********************************************/

    while(1) {

        // Setting up the Tx and Rx message conditions
        UCB0CTLW0 |= UCTR;
        UCB0TBCNT = 0x07;                          // put into Tx mode, send over 1 byte, start transmission
        UCB0CTLW0 |= UCTXSTT;

        while((UCB0IFG & UCSTPIFG) == 0);          // wait for first message to send, then generate STOP
            UCB0IFG &= ~UCSTPIFG;


        UCB0CTLW0 &= ~UCTR;
        UCB0TBCNT = 0x07;                          // put into Rx mode, receive over 7 bytes, start receiving
        UCB0CTLW0 |= UCTXSTT;

        while((UCB0IFG & UCSTPIFG) == 0);          // wait for receive to complete, then generate STOP
            UCB0IFG &= ~UCSTPIFG;

    }

}

/******************************
*           ISRs
*******************************/

// This ISR will handle all the eUSCI_B0 functionality
#pragma vector = EUSCI_B0_VECTOR
__interrupt void eUSCI_B0_Function(void) {

    switch(UCB0IV) {
        case 0x16:
            MCP7940N_GetTime(&DisplayTime);
            break;

        case 0x18:
            MCP7940N_SetTime(&TimeSet);
            break;

        default:
            break;
    }

}
