/*
 * Copyright 2019 NXP
 * All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */

#include "board.h"
#include "app.h"

/*******************************************************************************
 * Definitions
 ******************************************************************************/

/*******************************************************************************
 * Prototypes
 ******************************************************************************/

/*******************************************************************************
 * Variables
 ******************************************************************************/

/*******************************************************************************
 * Code
 ******************************************************************************/
int current_color = 0;   // sticky note: 0 = red is on, 1 = green is on

void SysTick_Handler(void)
{

    if (GPIO_PinRead(BOARD_SW2_GPIO, BOARD_SW2_GPIO_PIN) == 0)   // SW2 is pressed
    {
        if (current_color == 0)      // red is on now
        {
            LED_RED_OFF();
            LED_GREEN_ON();
            current_color = 1;       // update the note: green is on now
        }

        else if (current_color == 1)
        {
            LED_GREEN_OFF();
            LED_BLUE_ON();
            current_color = 2;


        }
        else if (current_color == 2)                         // green is on now
        {
            LED_BLUE_OFF();
            LED_RED_ON();  
            current_color = 0;       // update the note: red is on now
        
        }
    }
}

/*!
 * @brief Main function
 */
int main(void)
{
    /* Board pin init */
    BOARD_InitHardware();

    while (1)
    {
    }
}
