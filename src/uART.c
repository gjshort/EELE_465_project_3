/**********************************************************************************************
/ Author:   Gabe Story
/ Date:     02.05.2026
/ Class:    EELE 465 -- Microcontroller App.
/ Project:  3 -- LED bar, uART, RTC
/ Purpose:  This is test code for uART functionality
*********************************************************************************************/

#include <msp430fr2153.h>
#include "uART.h"

// Functions to setup and initialize uART comms.
void init_euSCI_A1() {

    // Setup euSCI_A1 to use SMCLK. 115200 Baud Rate
    UCA1CTLW0 |= UCSWRST;
    UCA1CTLW0 |= UCSSEL__SMCLK;
    UCA1BRW |= 8;
    UCA1MCTLW |= 0xD600;

}

void init_uART_TxRx() {

    P4SEL1 &= ~BIT3;            // set P4.3 to use UCA1TXD
    P4SEL0 |= BIT3;

    P4SEL1 &= ~BIT2;            // set P4.2 to use UCA1RXD
    P4SEL0 |= BIT2;

}

void euSCI_A1_SWRST() {

    // Take eUSCIA1 out of SW Reset
    UCA1CTLW0 &= ~UCSWRST;

}

void uART_interrupt_enable() {

    UCA1IE |= UCRXIE;           // Rx UCA1 interrupt enable

    UCB0IE |= UCTXIE0;          // Rx Tx UCB0 interrupt enable
    UCB0IE |= UCRXIE0;

}

// This funciton handles transmitting to the serial console
void uART_Tx(uART_vars *uart_vars) {

        int i, j, position;

	    for(position = 0; position < sizeof(uart_vars->Packet); position++){
	        UCA1TXBUF = uart_vars->Packet[position];
	        for(i=0; i<100; i=i+1) {}
	    }
	    for(j=0; j<30000; j=j+1) {}

}
