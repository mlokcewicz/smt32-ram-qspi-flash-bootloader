//------------------------------------------------------------------------------

/// @file qspi.c
/// @note Copyright (C) Michał Łokcewicz. All rights reserved.

//------------------------------------------------------------------------------

#include "qspi.h"

#include <stm32l4xx.h>

//------------------------------------------------------------------------------

bool qspi_init(struct qspi_cfg *cfg)
{
    if (!cfg)
        return false;

    if (cfg->io_init && !cfg->io_init())
        return false;

    RCC->AHB3ENR |= RCC_AHB3ENR_QSPIEN;

    QUADSPI->CR = 0;  // disable QSPI
    QUADSPI->CCR = 0; // clear control register

    /* Configure QSPI */
    QUADSPI->CR |= cfg->prescaler << QUADSPI_CR_PRESCALER_Pos;

    /* Configure FLASH memory */
    QUADSPI->DCR |= (cfg->flash_size_bits - 1) << QUADSPI_DCR_FSIZE_Pos; // flash size
    QUADSPI->DCR |= (cfg->cs_high_time_cycles - 1) << QUADSPI_DCR_CSHT_Pos;  // 1 cycle CS high time
    QUADSPI->DCR |= !!cfg->clock_mode << QUADSPI_DCR_CKMODE_Pos;             // clock mode

    QUADSPI->CR |= QUADSPI_CR_EN; // enable QSPI

    /* Get JEDEC ID */
    // if (cfg->jedec_id != 0)
    if (0)
    {
        QUADSPI->DLR = 2; // 3 bytes of data to read

        QUADSPI->AR = 0; // address 0

        uint32_t ccr = 0;

        ccr |= cfg->read_id_instruction << QUADSPI_CCR_INSTRUCTION_Pos; // instruction (Read ID)
        ccr |= 0b0000 << QUADSPI_CCR_DCYC_Pos;      // 0 dummy cycles
        ccr |= 0b00 << QUADSPI_CCR_ADSIZE_Pos;      // address size 8 bit
        ccr |= 0b00 << QUADSPI_CCR_ABSIZE_Pos;      // alternate bytes size 8 bit
        ccr |= 0b01 << QUADSPI_CCR_FMODE_Pos;       // indirect write mode
        ccr |= 0b01 << QUADSPI_CCR_IMODE_Pos;       // instruction on 1 line
        ccr |= 0b01 << QUADSPI_CCR_DMODE_Pos;       // data on 1 line
        ccr |= 0b00 << QUADSPI_CCR_ABMODE_Pos;      // alternate bytes none
        ccr |= 0b00 << QUADSPI_CCR_ADMODE_Pos;      // address none

        QUADSPI->CCR = ccr; // Send command

        while (!(QUADSPI->SR & QUADSPI_SR_TCF)) {}; // wait for transfer complete

        uint32_t id = QUADSPI->DR; // read ID

        if ((id & 0xFFFFFF) != cfg->jedec_id)
            return false;
    }






    // /////// POCZATEK: testowy zapis 0x12345678 pod adresem 0 (wymaga skasowanej pamieci)
    // QUADSPI->CR |= QUADSPI_CR_EN;
    // while (QUADSPI->SR & QUADSPI_SR_BUSY) {}
    // QUADSPI->FCR = QUADSPI_FCR_CTCF | QUADSPI_FCR_CTEF;

    // /* Write Enable */
    // QUADSPI->CCR = (0x06U << QUADSPI_CCR_INSTRUCTION_Pos) |
    //                (0b01U << QUADSPI_CCR_IMODE_Pos);
    // while (!(QUADSPI->SR & QUADSPI_SR_TCF)) {}
    // QUADSPI->FCR = QUADSPI_FCR_CTCF;

    // /* Page Program: 4 bajty, adres 0, kolejnosc little-endian */
    // QUADSPI->DLR = 3;
    // QUADSPI->CCR = (0x02U << QUADSPI_CCR_INSTRUCTION_Pos) |
    //                (0b01U << QUADSPI_CCR_IMODE_Pos) |
    //                (0b01U << QUADSPI_CCR_ADMODE_Pos) |
    //                (0b10U << QUADSPI_CCR_ADSIZE_Pos) |
    //                (0b01U << QUADSPI_CCR_DMODE_Pos);
    // QUADSPI->AR = 0;
    // QUADSPI->DR = 0x12345678U;
    // while (!(QUADSPI->SR & QUADSPI_SR_TCF)) {}
    // QUADSPI->FCR = QUADSPI_FCR_CTCF;

    // /* Read Status Register: czekaj na koniec programowania (WIP = 0). */
    // uint8_t status;
    // do
    // {
    //     QUADSPI->DLR = 0;
    //     QUADSPI->CCR = (0x05U << QUADSPI_CCR_INSTRUCTION_Pos) |
    //                    (0b01U << QUADSPI_CCR_IMODE_Pos) |
    //                    (0b01U << QUADSPI_CCR_DMODE_Pos) |
    //                    (0b01U << QUADSPI_CCR_FMODE_Pos);
    //     while (!(QUADSPI->SR & QUADSPI_SR_TCF)) {}
    //     status = *(volatile uint8_t *)&QUADSPI->DR;
    //     QUADSPI->FCR = QUADSPI_FCR_CTCF;
    // } while (status & 1U);

    // /* Odczyt pierwszego slowa: READ 0x03, adres 24 bity, indirect read. */
    // QUADSPI->DLR = 3;
    // QUADSPI->CCR = (0x03U << QUADSPI_CCR_INSTRUCTION_Pos) |
    //                (0b01U << QUADSPI_CCR_IMODE_Pos) |
    //                (0b01U << QUADSPI_CCR_ADMODE_Pos) |
    //                (0b10U << QUADSPI_CCR_ADSIZE_Pos) |
    //                (0b01U << QUADSPI_CCR_DMODE_Pos) |
    //                (0b01U << QUADSPI_CCR_FMODE_Pos);
    // QUADSPI->AR = 0;
    // while (!(QUADSPI->SR & QUADSPI_SR_TCF)) {}
    // volatile uint32_t test_read = QUADSPI->DR;
    // (void)test_read;
    // QUADSPI->FCR = QUADSPI_FCR_CTCF;
    // /////// KONIEC: testowy zapis

    /* Enter memory mapped mode */

    uint32_t ccr = 0;

    ccr |= cfg->fast_read_4_lines_instruction << QUADSPI_CCR_INSTRUCTION_Pos; // instruction (Fast Read)
    ccr |= cfg->fast_read_4_lines_dummy_cycles << QUADSPI_CCR_DCYC_Pos;    // dummy cycles
    ccr |= (cfg->flash_size_bits / 8 - 1) << QUADSPI_CCR_ADSIZE_Pos;      // address size 32 bit
    ccr |= 0b00 << QUADSPI_CCR_ABSIZE_Pos;                                // alternate bytes size 8 bit
    ccr |= 0b11 << QUADSPI_CCR_FMODE_Pos;                                 // memory mapped mode
    ccr |= 0b01 << QUADSPI_CCR_IMODE_Pos;                                 // instruction on 1 line
    ccr |= 0b11 << QUADSPI_CCR_DMODE_Pos;                                 // data on 4 lines
    ccr |= 0b00 << QUADSPI_CCR_ABMODE_Pos;                                // alternate bytes none
    ccr |= 0b11 << QUADSPI_CCR_ADMODE_Pos;                                // address on 4 lines

    QUADSPI->CCR = ccr;

      __asm( "NOP" );

    return true;
}

//------------------------------------------------------------------------------
