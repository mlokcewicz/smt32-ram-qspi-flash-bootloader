//------------------------------------------------------------------------------

/// @file qspi.h
/// @note Copyright (C) Michał Łokcewicz. All rights reserved.

//------------------------------------------------------------------------------

#ifndef QSPI_H_
#define QSPI_H_

#ifdef __cplusplus
extern "C" {
#endif

//------------------------------------------------------------------------------

#include <stdbool.h>
#include <stdint.h>

//------------------------------------------------------------------------------

#define QSPI_FLASH_START_ADDRESS 0x90000000

//------------------------------------------------------------------------------

typedef bool (*qspi_io_init_cb)(void);

//------------------------------------------------------------------------------

struct qspi_cfg
{
    qspi_io_init_cb io_init;

    uint32_t prescaler;
    uint32_t flash_size_bits;
    uint32_t cs_high_time_cycles;
    uint32_t clock_mode;

    uint32_t jedec_id;
    uint8_t read_id_instruction;
    uint8_t fast_read_4_lines_instruction;
    uint8_t fast_read_4_lines_dummy_cycles;
};

//------------------------------------------------------------------------------

bool qspi_init(struct qspi_cfg *cfg);

//------------------------------------------------------------------------------

#ifdef __cplusplus
}
#endif

#endif /* QSPI_H_ */

//------------------------------------------------------------------------------
