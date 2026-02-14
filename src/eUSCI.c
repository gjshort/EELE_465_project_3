/************************************
* Author: Gabe Story
* Date: Friday, 02.13.2026
* Class:   EELE 465
* Purpose: c file to take control of uART policy
*******************************************************************/

#include <msp430fr2153.h>
#include "eUSCI.h"

Serial s = {
    {0x00, 0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07},
    {0},
    "What is the current time? ",
    0,
    0,
    0,
    0,
    0
};

void init_eUSCI_A1() {                     // Setup eUSCI_A1, baud rate 112500

	UCA1CTLW0 |= UCSWRST;
	UCA1CTLW0 |= UCSSEL__SMCLK;
	UCA1BRW = 8;
	UCA1MCTLW |= 0xD600;

	UCA1CTLW0 &= ~UCSWRST;

}

void init_eUSCI_B0() {                  // Setup eUSCI_B0 to use SMCLK. Master mode

    UCB0CTLW0 |= UCSWRST;

    UCB0CTLW0 |= UCSSEL__SMCLK;
    UCB0BRW = 10;

    UCB0CTLW0 |= UCMODE_3;
    UCB0CTLW0 |= UCMST;                 // I2C mode, setup in master mode
    UCB0I2CSA = MCP7940N_I2C_ADDR;

    UCB0TBCNT = 0x01;                   // send over 1 byte of data, automatically stop
    UCB0CTLW1 |= UCASTP_2;

}

void init_eUSCI_GPIO() {

    P1SEL1 &= ~BIT3;                    // P1.3 for SCL
    P1SEL0 |= BIT3;

    P1SEL1 &= ~BIT2;                    // P1.2 for SDA
    P1SEL0 |= BIT2;


    P4SEL1 &= ~BIT2;                    // Port 4.2 for uART Rx
    P4SEL0 |= BIT2;

	P4SEL1 &= ~BIT3;                    // Port 4.3 for uART Tx
	P4SEL0 |= BIT3;

}


// This function gets called when the user prsses 't' into the terminal, this function simply prompts "What's the current time? "
void CurrentTimePrompt() {

    P3OUT ^= BIT2;
	UCA1TXBUF = '\r';
    for(s.l=0; s.l<10000; s.l++){}

    for(s.position = 0; s.position < sizeof(s.WhatTimeIsIt); s.position++){
       UCA1TXBUF = s.WhatTimeIsIt[s.position];
       for(s.i=0; s.i<100; s.i=s.i+1) {}
   }
   	for(s.j=0; s.j<30000; s.j=s.j+1) {}

	for(s.k=0; s.k<100; s.k++){}
    UCA1TXBUF = '\n';
    for(s.k=0; s.k<100; s.k++){}
    UCA1TXBUF = '\r';
    for(s.k=0; s.k<100; s.k++){}
	UCA1TXBUF = '\0';
}

// Set specified time to the RTC
void MCP7940N_SetTime(MCP7940N_time *time) {

    uint8_t WriteBuffr[8];                                      // register pointer + 7 data bytes to store init. time

    WriteBuffr[0] = RTC_SEC_REG;                                // start at seconds register 0x00
    WriteBuffr[1] = DECtoBCD(time->seconds) | ST_BIT;           // start oscillator
    WriteBuffr[2] = DECtoBCD(time->minutes);
    WriteBuffr[3] = DECtoBCD(time->hours);                      // defaults to 24hr mode
    WriteBuffr[4] = DECtoBCD(time->weekday) | VBATEN_BIT;       // enable backup battery
    WriteBuffr[5] = DECtoBCD(time->date);
    WriteBuffr[6] = DECtoBCD(time->month);
    WriteBuffr[7] = DECtoBCD(time->year);

    // When bus is free send START
    while (UCB0STATW & UCBBUSY);
    UCB0CTLW0 |= UCTXSTT;             // Send START

    int k;
    for (k = 0; k < 8; k++) {
        UCB0TXBUF = WriteBuffr[k];           // Send the byte
    }

    UCB0CTLW0 |= UCTXSTP;                    // Generate Stop

}

// Funtions to convert between BCD & decimal
uint8_t BCDtoDEC(uint8_t BCD) {

    return (uint8_t)( (BCD >> 4) * 10 + (BCD * 0x0F) );         // convert BCD to DEC

}

uint8_t DECtoBCD(uint8_t DEC) {

    return (uint8_t)( (DEC / 10 << 4) | (DEC % 10) );           // convert DEC to BCD

}

// Test function to call back what is sent to the MCP back to terminal

