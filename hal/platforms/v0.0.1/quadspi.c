//------------------------------------------------------------------------------

/// @file quadspi.c
/// @note Copyright (C) Michał Łokcewicz. All rights reserved.

//------------------------------------------------------------------------------

#include "quadspi.h"

#include <hal.h>

#include <n25q128.h>

#include <qspi.h>

//------------------------------------------------------------------------------

static bool qspi_io_init(void)
{   
    __HAL_RCC_GPIOE_CLK_ENABLE();

    GPIO_InitTypeDef GPIO_InitStruct = {0};

    GPIO_InitStruct.Pin = GPIO_PIN_10|GPIO_PIN_11|GPIO_PIN_12|GPIO_PIN_13
                          |GPIO_PIN_14|GPIO_PIN_15;
    GPIO_InitStruct.Mode = GPIO_MODE_AF_PP;
    GPIO_InitStruct.Pull = GPIO_NOPULL;
    GPIO_InitStruct.Speed = GPIO_SPEED_HIGH;
    GPIO_InitStruct.Alternate = GPIO_AF10_QUADSPI;
    HAL_GPIO_Init(GPIOE, &GPIO_InitStruct);

    return true;
}

//------------------------------------------------------------------------------

bool quadspi_init(void)
{
    struct qspi_cfg qspi_cfg = 
    {
        .io_init = qspi_io_init,

        .prescaler = 2,
        .clock_mode = N25Q128_CLOCK_MODE,
        .flash_size_bits = N25Q128_CAPACITY_BYTES_EXPONENT,
        .cs_high_time_cycles = N25Q128_CS_HIGH_TIME_CYCLES,
        .jedec_id = N25Q128_JEDEC_ID,
        .read_id_instruction = N25Q128_CMD_READ_ID,
        .fast_read_4_lines_instruction = N25Q128_CMD_FAST_READ_4_LINES,
        .fast_read_4_lines_dummy_cycles = N25Q128_CMD_FAST_READ_4_LINES_DUMMY_CYCLES,
    };

    return qspi_init(&qspi_cfg);
}