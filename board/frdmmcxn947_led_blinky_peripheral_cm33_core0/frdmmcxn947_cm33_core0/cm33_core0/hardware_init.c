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

    //NXP's sensor code expects 150 million ticks per second
    BOARD_InitBootClocks();     // run the board at 150 million ticks per second //Set the tempo/rhythm AKA the chips speed (beats per second) bottom of formula

    // give the sensor connection its speed: 150 million / 6 = 25 million
    CLOCK_AttachClk(kPLL0_to_I3C1FCLK);
    CLOCK_SetClkDiv(kCLOCK_DivI3c1FClk, 6U);

    // slow 1 million clock the sensor connection also needs
    SYSCON->CLOCK_CTRL |= SYSCON_CLOCK_CTRL_FRO1MHZ_CLK_ENA_MASK;
    CLOCK_AttachClk(kCLK_1M_to_I3C1FCLKS);
    CLOCK_SetClkDiv(kCLOCK_DivI3c1FClkS, 1U);

    CLOCK_SetClkDiv(kCLOCK_DivFlexcom4Clk, 1u);   // power the part that sends text
    BOARD_InitDebugConsole();                     // turn on printing
    
    /* Initialize the systick module. */
    SysTick_Config(3000000UL); //Sets the blinking speed (Systick Count) -- top of the formula

    LED_BLUE_INIT(LOGIC_LED_OFF);
    LED_RED_INIT(LOGIC_LED_ON);
    LED_GREEN_INIT(LOGIC_LED_OFF); //Set LED pin on street GPIO0 as the output -- start with LED off
}
/*${function:end}*/
