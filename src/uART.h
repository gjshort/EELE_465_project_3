/**********************************************************************************************
/ Author:   Gabe Story
/ Date:     02.05.2026
/ Class:    EELE 465 -- Microcontroller App.
/ Project:  3 -- LED bar, uART, RTC
/ Purpose:  This is the header for the uART driver
/*********************************************************************************************/

#define unsigned int Data_In = 0;       // Tx counter variable
#define unsigned int Data_Cnt = 0;      // Rx counter variable

#define char Received[7];                                                   // this is to receive the time from the I2C
#define char Packet[7]; //= {0x03, 0x04, 0x05, 0x06, 0x07, 0x08, 0x09};     // this will send Tx to write the addressed to the I2C
#define int position;                                                       // this variable will keep track of the index in our arrays
#define int const sec = 0;                                                  // this variable points to the index that holds the seconds value in our Received array

#define int i, j, k, l;                                                     // counter variables

// Functions to setup uART communication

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

void uART_Tx() {

	    for(position = 0; position < sizeof(Packet); position++){
	        UCA1TXBUF = Packet[position];
	        for(i=0; i<100; i=i+1) {}
	    }
	    for(j=0; j<30000; j=j+1) {}

}