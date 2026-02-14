#include <msp430fr2153.h>
#include "eUSCI.h"

volatile unsigned char SetTimeSerial[8];
volatile int rxIndex = -1;

int main(void)
{
	WDTCTL = WDTPW | WDTHOLD;	// stop watchdog timer
	
// Setup eUSCI_A1
    init_eUSCI_A1();
    init_eUSCI_B0();
    init_eUSCI_GPIO();

// Setup eUSCI_B0

// Configure ports
    P3DIR |= BIT2;
    P3OUT &= ~BIT2;

	PM5CTL0 &= ~LOCKLPM5;


    UCA1IE |= UCRXIE;
	__enable_interrupt();

	while(1) {

        if(rxIndex == 7) {

            UCA1TXBUF = '\n';
            UCA1TXBUF = '\r';

            // populate RTC time struct with received time from serial console
            MCP7940N_time newTime;
            newTime.seconds = SetTimeSerial[0];
            newTime.minutes = SetTimeSerial[1];
            newTime.hours   = SetTimeSerial[2];
            newTime.weekday = SetTimeSerial[3];
            newTime.date    = SetTimeSerial[4];
            newTime.month   = SetTimeSerial[5];
            newTime.year    = SetTimeSerial[6];

            MCP7940N_SetTime(&newTime);

            __delay_cycles(1000);

        // Setting up the Tx and Rx message conditions
        UCB0CTLW0 |= UCTR;
        UCB0TBCNT = 0x01;                          // put into Tx mode, send over 1 byte, start transmission
        UCB0CTLW0 |= UCTXSTT;

        while((UCB0IFG & UCSTPIFG) == 0);          // wait for first message to send, then generate STOP
            UCB0IFG &= ~UCSTPIFG;


        UCB0CTLW0 &= ~UCTR;
        UCB0TBCNT = 0x07;                          // put into Rx mode, receive over 7 bytes, start receiving
        UCB0CTLW0 |= UCTXSTT;

        while((UCB0IFG & UCSTPIFG) == 0);          // wait for receive to complete, then generate STOP
            UCB0IFG &= ~UCSTPIFG;

            P3OUT ^= BIT2;
            rxIndex = -1;
        }

    }

}

void InputTime(void) {
    rxIndex = 0;
}

/***************************
 *       IRQ
***************************/


#pragma vector = EUSCI_A1_VECTOR
__interrupt void ISR_EUSCI_A1(void) {

    if(UCA1IFG & UCRXIFG) {

        if(rxIndex == -1) {
            if(UCA1RXBUF == 't') {
                CurrentTimePrompt();
                rxIndex = 0;
            }
        } else {
            SetTimeSerial[rxIndex++] = UCA1RXBUF;
        }

    }

}

#pragma vector = EUSCI_B0_VECTOR
__interrupt void ISR_EUSCI_B0(void) {

    int i = 0;

    switch(UCB0IV) {
        case 0x16:
            SetTimeSerial[i] = UCB0RXBUF;
            if(i == (sizeof(SetTimeSerial) - 1)) {
                UCB0RXBUF = SetTimeSerial[i];
                i = 0;
            } else {
                UCB0RXBUF = SetTimeSerial[i];
                i++;
            }
            break;
        case 0x18:
            UCB0TXBUF = SetTimeSerial[8];

}

}
