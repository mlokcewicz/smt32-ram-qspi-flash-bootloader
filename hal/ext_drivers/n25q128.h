//------------------------------------------------------------------------------

/// @file n25q128.h
/// @note Copyright (C) Michał Łokcewicz. All rights reserved.

//------------------------------------------------------------------------------

#ifndef N25Q128_H_
#define N25Q128_H_

#ifdef __cplusplus
extern "C" {
#endif

//------------------------------------------------------------------------------

#define N25Q128_CAPACITY_BYTES_EXPONENT 24
#define N25Q128_CS_HIGH_TIME_CYCLES 1
#define N25Q128_CLOCK_MODE 0

#define N25Q128_JEDEC_ID 0x18BA20

#define N25Q128_CMD_READ_ID 0x9F
#define N25Q128_CMD_FAST_READ_4_LINES 0xEB

#define N25Q128_CMD_FAST_READ_4_LINES_DUMMY_CYCLES 10

//------------------------------------------------------------------------------

#ifdef __cplusplus
}
#endif

#endif /* N25Q128_H_ */

//------------------------------------------------------------------------------
