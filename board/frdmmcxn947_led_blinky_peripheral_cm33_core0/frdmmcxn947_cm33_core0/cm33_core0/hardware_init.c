/*
 * Copyright 2022 NXP
 * All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */

/*${header:start}*/
#include "pin_mux.h"
#include "peripherals.h"
#include "board.h"
/*${header:end}*/

/*${function:start}*/
void BOARD_InitHardware(void)
{
    CLOCK_EnableClock(kCLOCK_Gpio0);  //Powers the GPIO0 street (gives the street/neighborhood electricity)
    CLOCK_EnableClock(kCLOCK_Gpio1);

    BOARD_InitPins(); //Gives each pin its "job" 

    //formula: Seconds per Toggle = SysTick count / beats per second

    BOARD_BootClockFRO12M(); //Set the tempo/rhythm AKA the chips speed (beats per second) bottom of formula

    CLOCK_SetClkDiv(kCLOCK_DivFlexcom4Clk, 1u);   // power the part that sends text
    BOARD_InitDebugConsole();                     // turn on printing
    
    /* Initialize the systick module. */
    SysTick_Config(240000UL); //Sets the blinking speed (Systick Count) -- top of the formula

    LED_BLUE_INIT(LOGIC_LED_OFF);
    LED_RED_INIT(LOGIC_LED_ON);
    LED_GREEN_INIT(LOGIC_LED_OFF); //Set LED pin on street GPIO0 as the output -- start with LED off
}
/*${function:end}*/
