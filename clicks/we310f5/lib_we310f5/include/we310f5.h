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
 * @file we310f5.h
 * @brief This file contains API for WE310F5 Click Driver.
 */

#ifndef WE310F5_H
#define WE310F5_H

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
 * @addtogroup we310f5 WE310F5 Click Driver
 * @brief API for configuring and manipulating WE310F5 Click driver.
 * @{
 */

/**
 * @defgroup we310f5_cmd WE310F5 Device Settings
 * @brief Settings of WE310F5 Click driver.
 */

/**
 * @addtogroup we310f5_cmd
 * @{
 */

/**
 * @brief WE310F5 control commands.
 * @details Specified setting for control commands of WE310F5 Click driver.
 */
#define WE310F5_CMD_AT                              "AT"
#define WE310F5_CMD_GET_EXT_VERSION                 "AT+YVEREXT"
#define WE310F5_CMD_FACTORY_RESET                   "AT&F"
#define WE310F5_CMD_SW_RESET                        "AT+YSR"
#define WE310F5_CMD_SET_WIFI_MODE                   "AT+WNI"
#define WE310F5_CMD_WIFI_CONNECT                    "AT+WNCN"
#define WE310F5_CMD_SOCKET_CREATE                   "AT+SC"
#define WE310F5_CMD_SOCKET_CONNECT_TCP              "AT+SCO"
#define WE310F5_CMD_SOCKET_SEND_DATA                "AT+SN"
#define WE310F5_CMD_SOCKET_READ_DATA                "AT+SR"
#define WE310F5_CMD_SOCKET_CLOSE                    "AT+SCL"
#define WE310F5_CMD_BLE_INIT                        "AT+BI"
#define WE310F5_CMD_BLE_READ_ADDRESS                "AT+BOAD"
#define WE310F5_CMD_BLE_NAME                        "AT+BNAME"
#define WE310F5_CMD_BLE_TIO_MODE                    "AT+BTIO"
#define WE310F5_CMD_BLE_SET_ADVERTISING             "AT+BADVE"
#define WE310F5_CMD_BLE_DISCONNECT                  "AT+BDISCONNECT"
#define WE310F5_CMD_SWITCH_TO_AT_MODE               "+++"

/**
 * @brief WE310F5 device response for AT commands.
 * @details Device response after commands.
 */
#define WE310F5_RSP_OK                              "OK"
#define WE310F5_RSP_ERROR                           "ERROR"
#define WE310F5_RSP_INVALID_PARAM                   "INVALID PARAM"
#define WE310F5_RSP_INVALID_COMMAND                 "INVALID COMMAND"

/**
 * @brief WE310F5 device response time for AT commands.
 * @details Device response time after commands.
 */
#define WE310F5_MAX_RSP_TIME_DEFAULT                5000ul
#define WE310F5_MAX_RSP_TIME_READY                  10000ul
#define WE310F5_MAX_RSP_TIME_FACTORY_RESET          90000ul
#define WE310F5_MAX_RSP_TIME_WIFI_CONNECT           30000ul
#define WE310F5_MAX_RSP_TIME_BLE_CONNECT            180000ul

/**
 * @brief WE310F5 device unsolicited response code (URC) settings.
 * @details Device unsolicited response code (URC) settings.
 */
#define WE310F5_URC_READY                           "Serial2Wireless APP"
#define WE310F5_URC_CREATE_SOCKET                   "+SC:"
#define WE310F5_URC_RECEIVED_SOCKET_DATA            "+SR:"
#define WE310F5_URC_BLE_CONNECTED                   "+BCONNECT:"
#define WE310F5_URC_BLE_DISCONNECTED                "+BDISCONNECT:"
#define WE310F5_URC_BTIO_CONNECTED                  "+BTIO:CONNECT"
#define WE310F5_URC_BTIO_DISCONNECTED               "+BTIO:DISCONNECT"

/**
 * @brief WE310F5 driver buffer size.
 * @details Specified size of driver ring buffer.
 * @note Increase buffer size if needed.
 */
#define WE310F5_TX_DRV_BUFFER_SIZE                  256
#define WE310F5_RX_DRV_BUFFER_SIZE                  256

/*! @} */ // we310f5_cmd

/**
 * @defgroup we310f5_map WE310F5 MikroBUS Map
 * @brief MikroBUS pin mapping of WE310F5 Click driver.
 */

/**
 * @addtogroup we310f5_map
 * @{
 */

/**
 * @brief MikroBUS pin mapping.
 * @details Mapping pins of WE310F5 Click to the selected MikroBUS.
 */
#define WE310F5_MAP_MIKROBUS( cfg, mikrobus ) \
    cfg.tx_pin = MIKROBUS( mikrobus, MIKROBUS_TX ); \
    cfg.rx_pin = MIKROBUS( mikrobus, MIKROBUS_RX ); \
    cfg.wup = MIKROBUS( mikrobus, MIKROBUS_AN ); \
    cfg.rst = MIKROBUS( mikrobus, MIKROBUS_RST ); \
    cfg.cts = MIKROBUS( mikrobus, MIKROBUS_CS ); \
    cfg.rts = MIKROBUS( mikrobus, MIKROBUS_INT );

/*! @} */ // we310f5_map
/*! @} */ // we310f5

/**
 * @brief WE310F5 Click context object.
 * @details Context object definition of WE310F5 Click driver.
 */
typedef struct
{
    // Output pins
    digital_out_t wup;              /**< Wake-up pin (optional). */
    digital_out_t rst;              /**< Reset pin (active low). */
    digital_out_t cts;              /**< UART clear to send pin. */

    // Input pins
    digital_in_t rts;               /**< UART ready to send pin. */

    // Modules
    uart_t uart;                    /**< UART driver object. */

    // Buffers
    uint8_t uart_rx_buffer[ WE310F5_RX_DRV_BUFFER_SIZE ];   /**< RX Buffer size. */
    uint8_t uart_tx_buffer[ WE310F5_TX_DRV_BUFFER_SIZE ];   /**< TX Buffer size. */
    uint8_t cmd_buffer[ WE310F5_TX_DRV_BUFFER_SIZE ];       /**< Command buffer. */

} we310f5_t;

/**
 * @brief WE310F5 Click configuration object.
 * @details Configuration object definition of WE310F5 Click driver.
 */
typedef struct
{
    // Communication gpio pins
    pin_name_t rx_pin;              /**< RX pin. */
    pin_name_t tx_pin;              /**< TX pin. */

    // Additional gpio pins
    pin_name_t wup;                 /**< Wake-up pin (optional). */
    pin_name_t rst;                 /**< Reset pin (active low). */
    pin_name_t cts;                 /**< UART clear to send pin. */
    pin_name_t rts;                 /**< UART ready to send pin. */

    // Static variable
    uint32_t         baud_rate;     /**< Clock speed. */
    bool             uart_blocking; /**< Wait for interrupt or not. */
    uart_data_bits_t data_bit;      /**< Data bits. */
    uart_parity_t    parity_bit;    /**< Parity bit. */
    uart_stop_bits_t stop_bit;      /**< Stop bits. */

} we310f5_cfg_t;

/**
 * @brief WE310F5 Click return value data.
 * @details Predefined enum values for driver return values.
 */
typedef enum
{
    WE310F5_OK = 0,
    WE310F5_ERROR = -1,
    WE310F5_ERROR_TIMEOUT = -2,
    WE310F5_ERROR_CMD = -3

} we310f5_return_value_t;

/*!
 * @addtogroup we310f5 WE310F5 Click Driver
 * @brief API for configuring and manipulating WE310F5 Click driver.
 * @{
 */

/**
 * @brief WE310F5 configuration object setup function.
 * @details This function initializes Click configuration structure to initial
 * values.
 * @param[out] cfg : Click configuration structure.
 * See #we310f5_cfg_t object definition for detailed explanation.
 * @return Nothing.
 * @note The all used pins will be set to unconnected state.
 */
void we310f5_cfg_setup ( we310f5_cfg_t *cfg );

/**
 * @brief WE310F5 initialization function.
 * @details This function initializes all necessary pins and peripherals used
 * for this Click board.
 * @param[out] ctx : Click context object.
 * See #we310f5_t object definition for detailed explanation.
 * @param[in] cfg : Click configuration structure.
 * See #we310f5_cfg_t object definition for detailed explanation.
 * @return @li @c  0 - Success,
 *         @li @c -1 - Error.
 * See #err_t definition for detailed explanation.
 * @note None.
 */
err_t we310f5_init ( we310f5_t *ctx, we310f5_cfg_t *cfg );

/**
 * @brief WE310F5 data writing function.
 * @details This function writes a desired number of data bytes by using UART serial interface.
 * @param[in] ctx : Click context object.
 * See #we310f5_t object definition for detailed explanation.
 * @param[in] data_in : Data buffer for sending.
 * @param[in] len : Number of bytes for sending.
 * @return @li @c  >=0 - Success,
 *         @li @c   <0 - Error.
 * See #err_t definition for detailed explanation.
 * @note None.
 */
err_t we310f5_generic_write ( we310f5_t *ctx, uint8_t *data_in, uint16_t len );

/**
 * @brief WE310F5 data reading function.
 * @details This function reads a desired number of data bytes by using UART serial interface.
 * @param[in] ctx : Click context object.
 * See #we310f5_t object definition for detailed explanation.
 * @param[out] data_out : Output read data.
 * @param[in] len : Number of bytes to be read.
 * @return @li @c  >0 - Number of data bytes read,
 *         @li @c <=0 - Error/Empty Ring buffer.
 * See #err_t definition for detailed explanation.
 * @note None.
 */
err_t we310f5_generic_read ( we310f5_t *ctx, uint8_t *data_out, uint16_t len );

/**
 * @brief WE310F5 set WUP pin function.
 * @details This function sets the wake-up (WUP) pin logic state.
 * @param[in] ctx : Click context object.
 * See #we310f5_t object definition for detailed explanation.
 * @param[in] state : Pin logic state.
 * @return None.
 * @note None.
 */
void we310f5_set_wup_pin ( we310f5_t *ctx, uint8_t state );

/**
 * @brief WE310F5 set RST pin function.
 * @details This function sets the RESET pin logic state.
 * @param[in] ctx : Click context object.
 * See #we310f5_t object definition for detailed explanation.
 * @param[in] state : Pin logic state.
 * @return None.
 * @note None.
 */
void we310f5_set_rst_pin ( we310f5_t *ctx, uint8_t state );

/**
 * @brief WE310F5 set CTS pin function.
 * @details This function sets the clear to send (CTS) pin logic state.
 * @param[in] ctx : Click context object.
 * See #we310f5_t object definition for detailed explanation.
 * @param[in] state : Pin logic state.
 * @return None.
 * @note None.
 */
void we310f5_set_cts_pin ( we310f5_t *ctx, uint8_t state );

/**
 * @brief WE310F5 get RTS pin function.
 * @details This function returns the ready to send (RTS) pin logic state.
 * @param[in] ctx : Click context object.
 * See #we310f5_t object definition for detailed explanation.
 * @return Pin logic state.
 * @note None.
 */
uint8_t we310f5_get_rts_pin ( we310f5_t *ctx );

/**
 * @brief WE310F5 reset device function.
 * @details This function resets the device by toggling the RST pin state.
 * @param[in] ctx : Click context object.
 * See #we310f5_t object definition for detailed explanation.
 * @return None.
 * @note None.
 */
void we310f5_reset_device ( we310f5_t *ctx );

/**
 * @brief WE310F5 cmd run function.
 * @details This function sends a specified command to the Click module.
 * @param[in] ctx : Click context object.
 * See #we310f5_t object definition for detailed explanation.
 * @param[in] cmd : Command string.
 * @return None.
 * @note None.
 */
void we310f5_cmd_run ( we310f5_t *ctx, uint8_t *cmd );

/**
 * @brief WE310F5 cmd set function.
 * @details This function sets a value to a specified command of the Click module.
 * @param[in] ctx : Click context object.
 * See #we310f5_t object definition for detailed explanation.
 * @param[in] cmd : Command string.
 * @param[in] value : Value string.
 * @return None.
 * @note None.
 */
void we310f5_cmd_set ( we310f5_t *ctx, uint8_t *cmd, uint8_t *value );

/**
 * @brief WE310F5 cmd get function.
 * @details This function is used to get the value of a given command from the Click module.
 * @param[in] ctx : Click context object.
 * See #we310f5_t object definition for detailed explanation.
 * @param[in] cmd : Command string.
 * @return None.
 * @note None.
 */
void we310f5_cmd_get ( we310f5_t *ctx, uint8_t *cmd );

#ifdef __cplusplus
}
#endif
#endif // WE310F5_H

/*! @} */ // we310f5

// ------------------------------------------------------------------------ END
