//------------------------------------------------------------------------------

/// @file quadspi.h
/// @note Copyright (C) Michał Łokcewicz. All rights reserved.

//------------------------------------------------------------------------------

#ifndef QUADSPI_H_
#define QUADSPI_H_

#ifdef __cplusplus
extern "C" {
#endif

//------------------------------------------------------------------------------

#include <stdbool.h>
#include <stdint.h>

//------------------------------------------------------------------------------

/// @brief Initializes QSPI and external FLASH in memory mapped mode 
/// @return true if initialized correctly
bool quadspi_init(void);

/// @brief Erases the Flash pages covering the requested address range.
/// @param start_addr Start address of the Flash range to erase.
/// @param size Size of the Flash range in bytes.
/// @return true if all required pages are erased successfully, otherwise false.
bool qspi_flash_erase(uint32_t start_addr, uint32_t size);

/// @brief Programs an array of 64-bit doublewords into Flash memory.
/// @param start_addr Start address of the Flash range to program. Must be aligned to 8 bytes.
/// @param data Array containing the doublewords to program.
/// @param dwords Number of doublewords in the data array.
/// @return true if all doublewords are programmed successfully, otherwise false.
bool qspi_flash_program(uint32_t start_addr, uint64_t data[], uint32_t dwords);

/// @brief Switched between memory mapped and indircet mode
/// @param enable true to enter memory mapped mode
/// @return true if switched correctly
bool qspi_set_memory_mapped_mode(bool enable);

//------------------------------------------------------------------------------

#ifdef __cplusplus
}
#endif

#endif /* QUADSPI_H_ */

//------------------------------------------------------------------------------
