/**********************************************************************************************
/ Author:   Gabe Story
/ Date:     02.05.2026
/ Class:    EELE 465 -- Microcontroller App.
/ Project:  3 -- LED bar, uART, RTC
/ Purpose:  This is subsytem code to develop the uART to handle writing the time to the RTC
**********************************************************************************************/

#include <msp430fr2153.h>
#include <stdbool.h>
#include <stdint.h>
#include "uART.h"


uART_vars uart_vars = {.Data_In = 0, .Data_Out = 0, .Received = {0}, .Packet = {0}};

int main(void)
{
    // Stop the watchdog timer
    WDTCTL = WDTPW | WDTHOLD;

    // Disable low-power mode
    PM5CTL0 &= ~LOCKLPM5;

    while(true)
    {
    }
}
