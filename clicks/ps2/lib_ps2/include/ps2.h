/****************************************************************************
** Copyright (C) 2026 MikroElektronika d.o.o.
** Contact: https://www.mikroe.com/contact
**
** Permission is hereby granted, free of charge, to any person obtaining a copy
** of this software and associated documentation files (the "Software"), to deal
** in the Software without restriction, including without limitation the rights
** to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
** copies of the Software, and to permit persons to whom the Software is
** furnished to do so, subject to the following conditions:
** The above copyright notice and this permission notice shall be
** included in all copies or substantial portions of the Software.
**
** THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND,
** EXPRESS OR IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES
** OF MERCHANTABILITY, FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT.
** IN NO EVENT SHALL THE AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM,
** DAMAGES OR OTHER LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT
** OR OTHERWISE, ARISING FROM, OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE
**  USE OR OTHER DEALINGS IN THE SOFTWARE.
****************************************************************************/

/*!
 * @file ps2.h
 * @brief This file contains API for PS 2 Click Driver.
 */

#ifndef PS2_H
#define PS2_H

#ifdef __cplusplus
extern "C"{
#endif

/**
 * Any initialization code needed for MCU to function properly.
 * Do not remove this line or clock might not be set correctly.
 */
#ifdef PREINIT_SUPPORTED
#include "preinit.h"
#endif

#ifdef MikroCCoreVersion
    #if MikroCCoreVersion >= 1
        #include "delays.h"
    #endif
#endif

#include "drv_digital_out.h"
#include "drv_digital_in.h"

/*!
 * @addtogroup ps2 PS 2 Click Driver
 * @brief API for configuring and manipulating PS 2 Click driver.
 * @{
 */

/**
 * @defgroup ps2_set PS 2 Settings
 * @brief Settings of PS 2 Click driver.
 */

/**
 * @addtogroup ps2_set
 * @{
 */

/**
 * @brief PS 2 device command and reply setting.
 * @details Specified settings for the commands that read the device ID and enable keyboard scanning or mouse
 * data reporting, and for the reply byte that the device sends after a command.
 */
#define PS2_CMD_READ_ID                 0xF2U
#define PS2_CMD_ENABLE                  0xF4U
#define PS2_REPLY_ACK                   0xFAU
#define PS2_REPLY_RESEND                0xFEU

/**
 * @brief PS 2 device ID setting.
 * @details Specified settings for the ID of a standard mouse and for the first ID byte of a keyboard.
 */
#define PS2_ID_MOUSE                    0x00U
#define PS2_ID_KEYBOARD                 0xABU

/*! @} */ // ps2_set

/**
 * @defgroup ps2_map PS 2 MikroBUS Map
 * @brief MikroBUS pin mapping of PS 2 Click driver.
 */

/**
 * @addtogroup ps2_map
 * @{
 */

/**
 * @brief MikroBUS pin mapping.
 * @details Mapping pins of PS 2 Click to the selected MikroBUS.
 */
#define PS2_MAP_MIKROBUS( cfg, mikrobus ) \
    ( cfg ).dat = MIKROBUS( mikrobus, MIKROBUS_RST ); \
    ( cfg ).clk = MIKROBUS( mikrobus, MIKROBUS_CS )

/*! @} */ // ps2_map
/*! @} */ // ps2

/**
 * @brief PS 2 Click line object.
 * @details Object definition of an open-drain PS/2 line of PS 2 Click driver. The pin is set as a low
 * output to pull the line low, or as an input to release it to the pull-up resistor.
 */
typedef struct
{
    pin_name_t pin;         /**< Pin name. */
    digital_in_t pin_in;    /**< Pin input object. */
    digital_out_t pin_out;  /**< Pin output object. */

} ps2_line_t;

/**
 * @brief PS 2 Click context object.
 * @details Context object definition of PS 2 Click driver.
 */
typedef struct
{
    ps2_line_t dat;         /**< PS/2 data line object. */
    ps2_line_t clk;         /**< PS/2 clock line object. */

} ps2_t;

/**
 * @brief PS 2 Click configuration object.
 * @details Configuration object definition of PS 2 Click driver.
 */
typedef struct
{
    pin_name_t dat;         /**< PS/2 data pin (mikroBUS RST). */
    pin_name_t clk;         /**< PS/2 clock pin (mikroBUS CS). */

} ps2_cfg_t;

/**
 * @brief PS 2 Click return value data.
 * @details Predefined enum values for driver return values.
 */
typedef enum
{
    PS2_OK = 0,
    PS2_ERROR = -1,
    PS2_ERROR_TIMEOUT = -2, /**< A required bus transition timed out. */
    PS2_ERROR_FRAME = -3,   /**< Invalid start, parity, stop or acknowledge bit. */
    PS2_NO_DATA = -4        /**< Bus stayed idle throughout the receive window. */

} ps2_return_value_t;

/*!
 * @addtogroup ps2 PS 2 Click Driver
 * @brief API for configuring and manipulating PS 2 Click driver.
 * @{
 */

/**
 * @brief PS 2 configuration object setup function.
 * @details This function initializes Click configuration structure to initial
 * values.
 * @param[out] cfg : Click configuration structure.
 * See #ps2_cfg_t object definition for detailed explanation.
 * @return Nothing.
 * @note All used pins are initially set to the unconnected state.
 */
void ps2_cfg_setup ( ps2_cfg_t *cfg );

/**
 * @brief PS 2 initialization function.
 * @details This function initializes all necessary pins and peripherals used
 * for this Click board.
 * @param[out] ctx : Click context object.
 * See #ps2_t object definition for detailed explanation.
 * @param[in] cfg : Click configuration structure.
 * See #ps2_cfg_t object definition for detailed explanation.
 * @return @li @c  0 - Success,
 *         @li @c -1 - Error.
 * See #err_t definition for detailed explanation.
 * @note On success, CLK is held low so the device can buffer bytes until a transfer starts.
 */
err_t ps2_init ( ps2_t *ctx, ps2_cfg_t *cfg );

/**
 * @brief PS 2 default configuration function.
 * @details This function executes a default configuration of PS 2
 * Click board. It sends #PS2_CMD_ENABLE until the device replies with #PS2_REPLY_ACK, up to 10 times.
 * @param[in] ctx : Click context object.
 * See #ps2_t object definition for detailed explanation.
 * @return @li @c  0 - Success,
 *         @li @c -1 - Error.
 * See #err_t definition for detailed explanation.
 * @note Allow the attached keyboard or mouse to complete its power-on self-test first.
 */
err_t ps2_default_cfg ( ps2_t *ctx );

/**
 * @brief PS 2 generic write function.
 * @details This function sends one byte to the device, LSB first and with odd parity, and checks the
 * acknowledge bit of the device.
 * @param[in] ctx : Click context object.
 * See #ps2_t object definition for detailed explanation.
 * @param[in] data_in : Command or parameter byte.
 * @return @li @c  0 - Success,
 *         @li @c -2 - Timeout,
 *         @li @c -3 - Missing acknowledge bit.
 * See #err_t definition for detailed explanation.
 * @note Call #ps2_generic_read to receive any reply bytes required by the command.
 * The device generates the clock, and DAT must change within its low phase of at least 30 us. So a long
 * interrupt can corrupt a transfer.
 */
err_t ps2_generic_write ( ps2_t *ctx, uint8_t data_in );

/**
 * @brief PS 2 generic read function.
 * @details This function releases CLK, reads one byte from the device on the falling clock edges, and checks
 * its start, parity and stop bits.
 * @param[in] ctx : Click context object.
 * See #ps2_t object definition for detailed explanation.
 * @param[out] data_out : Received byte. Updated only on success.
 * @return @li @c  0 - Success,
 *         @li @c -2 - Timeout,
 *         @li @c -3 - Frame error,
 *         @li @c -4 - No data.
 * See #err_t definition for detailed explanation.
 * @note CLK is held low between reads so consecutive bytes can be read across calls.
 * Read promptly to avoid filling the buffer of the device.
 */
err_t ps2_generic_read ( ps2_t *ctx, uint8_t *data_out );

/**
 * @brief PS 2 read ID function.
 * @details This function sends #PS2_CMD_READ_ID until the device replies with #PS2_REPLY_ACK, up to 10 times,
 * and then reads the device ID, which tells a keyboard from a mouse.
 * @param[in] ctx : Click context object.
 * See #ps2_t object definition for detailed explanation.
 * @param[out] device_id : First ID byte. It is #PS2_ID_KEYBOARD for a keyboard or #PS2_ID_MOUSE for a standard mouse.
 * @return @li @c  0 - Success,
 *         @li @c -1 - Error,
 *         @li @c -2 - Timeout,
 *         @li @c -3 - Frame error,
 *         @li @c -4 - No ID.
 * See #err_t definition for detailed explanation.
 * @note Call this function before #ps2_default_cfg, because an enabled mouse can send movement data at any time.
 * Old AT keyboards acknowledge the command but do not send an ID.
 */
err_t ps2_read_id ( ps2_t *ctx, uint8_t *device_id );

#ifdef __cplusplus
}
#endif
#endif // PS2_H

/*! @} */ // ps2

// ------------------------------------------------------------------------ END
