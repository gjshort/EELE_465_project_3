/**********************************************************************************************
/ Author:   Gabe Story
/ Date:     02.05.2026
/ Class:    EELE 465 -- Microcontroller App.
/ Project:  3 -- LED bar, uART, RTC
/ Purpose:  This is test code for uART functionality
/*********************************************************************************************/

#include <msp430fr2153.h>
#include <stdbool.h>
#include <stdint.h>
#include <uART.h>

int main(void)
{
    // Stop the watchdog timer
    WDTCTL = WDTPW | WDTHOLD;

    // Disable low-power mode
    PM5CTL0 &= ~LOCKLPM5;

    // call uART functions
    init_euSCI_A1();
    init_uART_TxRx();
    uART_interrupt_enable();

    while(true)
    {

            // Declare message to be sent
            Packet[] = "C H O P P E D";

            

    }
}