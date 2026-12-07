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
 * @file smartnfc2.h
 * @brief This file contains API for Smart NFC 2 Click Driver.
 */

#ifndef SMARTNFC2_H
#define SMARTNFC2_H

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
#include "drv_uart.h"

/*!
 * @addtogroup smartnfc2 Smart NFC 2 Click Driver
 * @brief API for configuring and manipulating Smart NFC 2 Click driver.
 * @{
 */

/**
 * @defgroup smartnfc2_cmd Smart NFC 2 Device Settings
 * @brief Settings for registers of Smart NFC 2 Click driver.
 */

/**
 * @addtogroup smartnfc2_cmd
 * @{
 */

/**
 * @brief Smart NFC 2 frame STX byte.
 * @details Specified frame STX byte of Smart NFC 2 Click driver.
 */
#define SMARTNFC2_FRAME_STX                      0xF5

/**
 * @brief Smart NFC 2 generic commands.
 * @details Specified setting for generic commands of Smart NFC 2 Click driver.
 */
#define SMARTNFC2_CMD_ACK                        0x00
#define SMARTNFC2_CMD_DUMMY                      0x01
#define SMARTNFC2_CMD_GET_TAG_COUNT              0x02
#define SMARTNFC2_CMD_GET_TAG_UID                0x03
#define SMARTNFC2_CMD_ACTIVATE_TAG               0x04
#define SMARTNFC2_CMD_HALT                       0x05
#define SMARTNFC2_CMD_SET_POLLING                0x06
#define SMARTNFC2_CMD_SET_KEY                    0x07
#define SMARTNFC2_CMD_SAVE_KEYS                  0x08
#define SMARTNFC2_CMD_REBOOT                     0x0A
#define SMARTNFC2_CMD_GET_VERSION                0x0B
#define SMARTNFC2_CMD_SLEEP                      0x0D
#define SMARTNFC2_CMD_GPIO                       0x0E
#define SMARTNFC2_CMD_FACTORY_RESET              0x11
#define SMARTNFC2_CMD_PROTOCOL_CFG               0x13
#define SMARTNFC2_CMD_LED                        0x14
#define SMARTNFC2_CMD_POLLING_SETUP              0x16
#define SMARTNFC2_CMD_ERROR                      0xFF

/**
 * @brief Smart NFC 2 response timeout settings.
 * @details Specified response timeout settings of Smart NFC 2 Click driver.
 */
#define SMARTNFC2_RSP_TIMEOUT_1000MS             1000
#define SMARTNFC2_RSP_NUM_TRIES                  3

/**
 * @brief Smart NFC 2 driver buffer size.
 * @details Specified size of driver ring buffer.
 * @note Increase buffer size if needed.
 */
#define SMARTNFC2_TX_DRV_BUFFER_SIZE             200
#define SMARTNFC2_RX_DRV_BUFFER_SIZE             500
#define SMARTNFC2_PAYLOAD_BUFFER_SIZE            500

/*! @} */ // smartnfc2_cmd

/**
 * @defgroup smartnfc2_map Smart NFC 2 MikroBUS Map
 * @brief MikroBUS pin mapping of Smart NFC 2 Click driver.
 */

/**
 * @addtogroup smartnfc2_map
 * @{
 */

/**
 * @brief MikroBUS pin mapping.
 * @details Mapping pins of Smart NFC 2 Click to the selected MikroBUS.
 */
#define SMARTNFC2_MAP_MIKROBUS( cfg, mikrobus ) \
    cfg.tx_pin = MIKROBUS( mikrobus, MIKROBUS_TX ); \
    cfg.rx_pin = MIKROBUS( mikrobus, MIKROBUS_RX ); \
    cfg.io0 = MIKROBUS( mikrobus, MIKROBUS_AN ); \
    cfg.rst = MIKROBUS( mikrobus, MIKROBUS_RST ); \
    cfg.io1 = MIKROBUS( mikrobus, MIKROBUS_PWM ); \
    cfg.io2 = MIKROBUS( mikrobus, MIKROBUS_INT );

/*! @} */ // smartnfc2_map
/*! @} */ // smartnfc2

/**
 * @brief Smart NFC 2 Click command frame structure object.
 * @details Command frame structure object definition of Smart NFC 2 Click driver.
 */
typedef struct
{
    uint8_t cmd;                                        /**< Command code. */
    uint8_t payload[ SMARTNFC2_PAYLOAD_BUFFER_SIZE ];   /**< Payload buffer. */
    uint16_t payload_len;                               /**< Payload length. */
    
} smartnfc2_frame_t;

/**
 * @brief Smart NFC 2 Click context object.
 * @details Context object definition of Smart NFC 2 Click driver.
 */
typedef struct
{
    // Output pins
    digital_out_t rst;              /**< Reset pin (active low). */

    // Input pins
    digital_in_t io0;               /**< GPIO0 pin. */
    digital_in_t io1;               /**< GPIO1 pin. */
    digital_in_t io2;               /**< GPIO2 pin. */

    // Modules
    uart_t uart;                    /**< UART driver object. */

    // Buffers
    uint8_t uart_rx_buffer[ SMARTNFC2_RX_DRV_BUFFER_SIZE ]; /**< RX Buffer size. */
    uint8_t uart_tx_buffer[ SMARTNFC2_TX_DRV_BUFFER_SIZE ]; /**< TX Buffer size. */

    smartnfc2_frame_t cmd_frame;    /**< Command frame structure. */
    smartnfc2_frame_t rsp_frame;    /**< Response frame structure. */

} smartnfc2_t;

/**
 * @brief Smart NFC 2 Click configuration object.
 * @details Configuration object definition of Smart NFC 2 Click driver.
 */
typedef struct
{
    // Communication gpio pins
    pin_name_t rx_pin;              /**< RX pin. */
    pin_name_t tx_pin;              /**< TX pin. */

    // Additional gpio pins
    pin_name_t rst;                 /**< Reset pin (active low). */
    pin_name_t io0;                 /**< GPIO0 pin. */
    pin_name_t io1;                 /**< GPIO1 pin. */
    pin_name_t io2;                 /**< GPIO2 pin. */

    // Static variable
    uint32_t         baud_rate;     /**< Clock speed. */
    bool             uart_blocking; /**< Wait for interrupt or not. */
    uart_data_bits_t data_bit;      /**< Data bits. */
    uart_parity_t    parity_bit;    /**< Parity bit. */
    uart_stop_bits_t stop_bit;      /**< Stop bits. */

} smartnfc2_cfg_t;

/**
 * @brief Smart NFC 2 Click return value data.
 * @details Predefined enum values for driver return values.
 */
typedef enum
{
    SMARTNFC2_OK = 0,
    SMARTNFC2_ERROR = -1,
    SMARTNFC2_ERROR_TIMEOUT = -2

} smartnfc2_return_value_t;

/*!
 * @addtogroup smartnfc2 Smart NFC 2 Click Driver
 * @brief API for configuring and manipulating Smart NFC 2 Click driver.
 * @{
 */

/**
 * @brief Smart NFC 2 configuration object setup function.
 * @details This function initializes Click configuration structure to initial
 * values.
 * @param[out] cfg : Click configuration structure.
 * See #smartnfc2_cfg_t object definition for detailed explanation.
 * @return Nothing.
 * @note The all used pins will be set to unconnected state.
 */
void smartnfc2_cfg_setup ( smartnfc2_cfg_t *cfg );

/**
 * @brief Smart NFC 2 initialization function.
 * @details This function initializes all necessary pins and peripherals used
 * for this Click board.
 * @param[out] ctx : Click context object.
 * See #smartnfc2_t object definition for detailed explanation.
 * @param[in] cfg : Click configuration structure.
 * See #smartnfc2_cfg_t object definition for detailed explanation.
 * @return @li @c  0 - Success,
 *         @li @c -1 - Error.
 * See #err_t definition for detailed explanation.
 * @note None.
 */
err_t smartnfc2_init ( smartnfc2_t *ctx, smartnfc2_cfg_t *cfg );

/**
 * @brief Smart NFC 2 data writing function.
 * @details This function writes a desired number of data bytes by using UART serial interface.
 * @param[in] ctx : Click context object.
 * See #smartnfc2_t object definition for detailed explanation.
 * @param[in] data_in : Data buffer for sending.
 * @param[in] len : Number of bytes for sending.
 * @return @li @c  >=0 - Success,
 *         @li @c   <0 - Error.
 * See #err_t definition for detailed explanation.
 * @note None.
 */
err_t smartnfc2_generic_write ( smartnfc2_t *ctx, uint8_t *data_in, uint16_t len );

/**
 * @brief Smart NFC 2 data reading function.
 * @details This function reads a desired number of data bytes by using UART serial interface.
 * @param[in] ctx : Click context object.
 * See #smartnfc2_t object definition for detailed explanation.
 * @param[out] data_out : Output read data.
 * @param[in] len : Number of bytes to be read.
 * @return @li @c  >0 - Number of data bytes read,
 *         @li @c <=0 - Error/Empty Ring buffer.
 * See #err_t definition for detailed explanation.
 * @note None.
 */
err_t smartnfc2_generic_read ( smartnfc2_t *ctx, uint8_t *data_out, uint16_t len );

/**
 * @brief Smart NFC 2 set RST pin function.
 * @details This function sets the RESET pin logic state.
 * @param[in] ctx : Click context object.
 * See #smartnfc2_t object definition for detailed explanation.
 * @param[in] state : Pin logic state.
 * @return None.
 * @note None.
 */
void smartnfc2_set_rst_pin ( smartnfc2_t *ctx, uint8_t state );

/**
 * @brief Smart NFC 2 reset device function.
 * @details This function resets the device by toggling the reset pin logic state.
 * @param[in] ctx : Click context object.
 * See #smartnfc2_t object definition for detailed explanation.
 * @return @li @c  0 - Correct frame received,
 *         @li @c -1 - Error.
 * See #err_t definition for detailed explanation.
 * @note None.
 */
err_t smartnfc2_reset_device ( smartnfc2_t *ctx );

/**
 * @brief Smart NFC 2 get IO0 pin function.
 * @details This function returns the IO0 pin logic state.
 * @param[in] ctx : Click context object.
 * See #smartnfc2_t object definition for detailed explanation.
 * @return Pin logic state.
 * @note None.
 */
uint8_t smartnfc2_get_io0_pin ( smartnfc2_t *ctx );

/**
 * @brief Smart NFC 2 get IO1 pin function.
 * @details This function returns the IO1 pin logic state.
 * @param[in] ctx : Click context object.
 * See #smartnfc2_t object definition for detailed explanation.
 * @return Pin logic state.
 * @note None.
 */
uint8_t smartnfc2_get_io1_pin ( smartnfc2_t *ctx );

/**
 * @brief Smart NFC 2 get IO2 pin function.
 * @details This function returns the IO2 pin logic state.
 * @param[in] ctx : Click context object.
 * See #smartnfc2_t object definition for detailed explanation.
 * @return Pin logic state.
 * @note None.
 */
uint8_t smartnfc2_get_io2_pin ( smartnfc2_t *ctx );

/**
 * @brief Smart NFC 2 send frame function.
 * @details This function sends a desired command frame from the Click context object.
 * @param[in] ctx : Click context object.
 * See #smartnfc2_t object definition for detailed explanation.
 * @return @li @c  0 - Frame is sent,
 *         @li @c -1 - Timeout error.
 * See #err_t definition for detailed explanation.
 * @note None.
 */
err_t smartnfc2_send_frame ( smartnfc2_t *ctx );

/**
 * @brief Smart NFC 2 read frame function.
 * @details This function reads response frame from the ring buffer and stores it in
 * the Click context object. It waits up to 1 second for a frame, and if there's no frame
 * received it returns an error.
 * @param[in] ctx : Click context object.
 * See #smartnfc2_t object definition for detailed explanation.
 * @return @li @c  0 - Correct frame received,
 *         @li @c -1 - Error.
 * See #err_t definition for detailed explanation.
 * @note None.
 */
err_t smartnfc2_read_frame ( smartnfc2_t *ctx );

/**
 * @brief Smart NFC 2 read ack frame function.
 * @details This function waits for the desired acknowledge frame to arrive and stores it
 * in the Click context object.
 * @param[in] ctx : Click context object.
 * See #smartnfc2_t object definition for detailed explanation.
 * @param[in] cmd : Expected frame command byte.
 * @return @li @c  0 - Correct frame received,
 *         @li @c -1 - Error.
 * See #err_t definition for detailed explanation.
 * @note None.
 */
err_t smartnfc2_read_ack_frame ( smartnfc2_t *ctx, uint8_t cmd );

/**
 * @brief Smart NFC 2 clear buffers function.
 * @details This function clears the ring buffers and the response frame object.
 * @param[in] ctx : Click context object.
 * See #smartnfc2_t object definition for detailed explanation.
 * @return None.
 * @note None.
 */
void smartnfc2_clear_buffers ( smartnfc2_t *ctx );

#ifdef __cplusplus
}
#endif
#endif // SMARTNFC2_H

/*! @} */ // smartnfc2

// ------------------------------------------------------------------------ END
