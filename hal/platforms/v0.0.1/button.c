//------------------------------------------------------------------------------

/// @file button.c
/// @note Copyright (C) Michał Łokcewicz. All rights reserved.

//------------------------------------------------------------------------------

#include "button.h"

#include <hal.h>

//------------------------------------------------------------------------------

bool button_is_pressed(void)
{
    bool is_pressed = false;

    if (HAL_GPIO_ReadPin(B1_GPIO_Port, B1_Pin) == B1_ActiveState)
    {
        is_pressed = true;
        
        while (HAL_GPIO_ReadPin(B1_GPIO_Port, B1_Pin) == B1_ActiveState)
        {

        };
    }

    return is_pressed;
}

//------------------------------------------------------------------------------
