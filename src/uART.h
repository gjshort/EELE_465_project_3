/**********************************************************************************************
* Author:   Gabe Story
* Date:     02.05.2026
* Class:    EELE 465 -- Microcontroller App.
* Project:  3 -- LED bar, uART, RTC
* Purpose:  This is the header for the uART driver
*********************************************************************************************/

#ifndef uART
#define uART
//#pragma once                            // include once, don't overwrite

// Union to save different types of data into same memory location for uART handling
typedef struct uART_vars {

    unsigned int Data_In;
    unsigned int Data_Out;

    char Received[7];                   // This is to receive the time from the I2C
    char Packet[7];                     // This will send Tx to write the addressed to the I2C

    int const sec;                      // this variable points to the index that holds the seconds value in our Received array

} uART_vars;

#endif
