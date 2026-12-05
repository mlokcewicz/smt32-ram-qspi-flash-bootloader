//------------------------------------------------------------------------------

/// @file hal.h
/// @note Copyright (C) Michał Łokcewicz. All rights reserved.

//------------------------------------------------------------------------------

#ifndef HAL_H_
#define HAL_H_

//------------------------------------------------------------------------------

#include "stm32l4xx_hal.h"

#include <gpio.h>
#include <iwdg.h>
#include <dma.h>
#include <usart.h>
#include <flash.h>
#include <quadspi.h>
#include <crc.h>

#include <button.h>
#include <led.h>
#include <n25q128a.h>

//------------------------------------------------------------------------------

#define BOARD_NUCLEO_L476 0
#define BOARD_DISCOVERY_L476 1

#define CURRENT_PLATFORM BOARD_DISCOVERY_L476

#if CURRENT_PLATFORM == BOARD_NUCLEO_L476
#define B1_ActiveState GPIO_PIN_RESET
#define B1_Pin GPIO_PIN_13
#define B1_GPIO_Port GPIOC
#define USART_TX_Pin GPIO_PIN_2
#define USART_TX_GPIO_Port GPIOA
#define USART_RX_Pin GPIO_PIN_3
#define USART_RX_GPIO_Port GPIOA
#define LD2_Pin GPIO_PIN_5
#define LD2_GPIO_Port GPIOA
#elif CURRENT_PLATFORM == BOARD_DISCOVERY_L476
#define B1_ActiveState GPIO_PIN_SET
#define B1_Pin GPIO_PIN_0
#define B1_GPIO_Port GPIOA
#define USART_TX_Pin GPIO_PIN_5
#define USART_TX_GPIO_Port GPIOD
#define USART_RX_Pin GPIO_PIN_6
#define USART_RX_GPIO_Port GPIOD
#define LD2_Pin GPIO_PIN_2
#define LD2_GPIO_Port GPIOB
#elif
#error "Uncpecified CURRENT_PLATFORM"
#endif

// Common
#define TMS_Pin GPIO_PIN_13
#define TMS_GPIO_Port GPIOA
#define TCK_Pin GPIO_PIN_14
#define TCK_GPIO_Port GPIOA
#define SWO_Pin GPIO_PIN_3
#define SWO_GPIO_Port GPIOB

//------------------------------------------------------------------------------

void Error_Handler(void);

void SystemClock_Config(void);

/// @brief Erases the External or Internal Flash pages covering the requested address range.
/// @param start_addr Start address of the Flash range to erase.
/// @param size Size of the Flash range in bytes.
/// @return true if all required pages are erased successfully, otherwise false.
bool nvm_erase(uint32_t start_addr, uint32_t size);

/// @brief Programs an array of 64-bit doublewords into External or Internal Flash memory.
/// @param start_addr Start address of the Flash range to program. Must be aligned to 8 bytes.
/// @param data Array containing the doublewords to program.
/// @param dwords Number of doublewords in the data array.
/// @return true if all doublewords are programmed successfully, otherwise false.
bool nvm_program(uint32_t start_addr, uint64_t data[], uint32_t dwords);

/// @brief Switch between memory mapped and indirect mode
/// @return trye if configured succesfully
bool nvm_dfu_mode(bool dfu_en);

//------------------------------------------------------------------------------

#endif /* HAL_H_ */
