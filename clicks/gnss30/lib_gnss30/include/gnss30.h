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
 * @file gnss30.h
 * @brief This file contains API for GNSS 30 Click Driver.
 */

#ifndef GNSS30_H
#define GNSS30_H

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
 * @addtogroup gnss30 GNSS 30 Click Driver
 * @brief API for configuring and manipulating GNSS 30 Click driver.
 * @{
 */

/**
 * @defgroup gnss30_cmd GNSS 30 Device Settings
 * @brief Settings of GNSS 30 Click driver.
 */

/**
 * @addtogroup gnss30_cmd
 * @{
 */

/**
 * @brief GNSS 30 control command list.
 * @details Specified control command list of GNSS 30 Click driver.
 */
#define GNSS30_CMD_GET_VERSION                          "@VER"
#define GNSS30_CMD_STOP_POSITIONING                     "@GSTP"
#define GNSS30_CMD_SAT_GPS_GALILEO_SBAS                 "@GNS 0x85"
#define GNSS30_CMD_PPS_ENABLE                           "@GPPS 1"
#define GNSS30_CMD_HOT_START_TTFF                       "@GSR"

/**
 * @brief GNSS 30 response buffer commands.
 * @details Specified response buffer commands of GNSS 30 Click driver.
 */
#define GNSS30_RSP_START                                "$"
#define GNSS30_RSP_DELIMITER                            ","
#define GNSS30_RSP_END                                  "\r\n"
#define GNSS30_RSP_GGA                                  "GGA"
#define GNSS30_RSP_DONE                                 "Done"
#define GNSS30_RSP_ERR                                  "Err"

/**
 * @brief GNSS 30 GGA command elements.
 * @details Specified GGA command elements of GNSS 30 Click driver.
 */
#define GNSS30_GGA_ELEMENT_SIZE                         15
#define GNSS30_GGA_TIME                                 1
#define GNSS30_GGA_LATITUDE                             2
#define GNSS30_GGA_LATITUDE_SIDE                        3
#define GNSS30_GGA_LONGITUDE                            4
#define GNSS30_GGA_LONGITUDE_SIDE                       5
#define GNSS30_GGA_QUALITY_INDICATOR                    6
#define GNSS30_GGA_NUMBER_OF_SATELLITES                 7
#define GNSS30_GGA_H_DILUTION_OF_POS                    8
#define GNSS30_GGA_ALTITUDE                             9
#define GNSS30_GGA_ALTITUDE_UNIT                        10
#define GNSS30_GGA_GEOIDAL_SEPARATION                   11
#define GNSS30_GGA_GEOIDAL_SEPARATION_UNIT              12
#define GNSS30_GGA_TIME_SINCE_LAST_DGPS                 13
#define GNSS30_GGA_DGPS_REFERENCE_STATION_ID            14

/**
 * @brief GNSS 30 response buffer size.
 * @details Specified response buffer size of GNSS 30 Click driver.
 */
#define GNSS30_RSP_LINE_SIZE                            100

/**
 * @brief GNSS 30 command response timeout.
 * @details Specified command response timeout of GNSS 30 Click driver.
 */
#define GNSS30_CMD_TIMEOUT_MS                           5000

/**
 * @brief GNSS 30 driver buffer size.
 * @details Specified size of driver ring buffer.
 * @note Increase buffer size if needed.
 */
#define GNSS30_TX_DRV_BUFFER_SIZE                       100
#define GNSS30_RX_DRV_BUFFER_SIZE                       1000

/*! @} */ // gnss30_cmd

/**
 * @defgroup gnss30_map GNSS 30 MikroBUS Map
 * @brief MikroBUS pin mapping of GNSS 30 Click driver.
 */

/**
 * @addtogroup gnss30_map
 * @{
 */

/**
 * @brief MikroBUS pin mapping.
 * @details Mapping pins of GNSS 30 Click to the selected MikroBUS.
 */
#define GNSS30_MAP_MIKROBUS( cfg, mikrobus ) \
    cfg.tx_pin = MIKROBUS( mikrobus, MIKROBUS_TX ); \
    cfg.rx_pin = MIKROBUS( mikrobus, MIKROBUS_RX ); \
    cfg.rst    = MIKROBUS( mikrobus, MIKROBUS_RST ); \
    cfg.bt     = MIKROBUS( mikrobus, MIKROBUS_PWM ); \
    cfg.pps    = MIKROBUS( mikrobus, MIKROBUS_INT );

/*! @} */ // gnss30_map
/*! @} */ // gnss30

/**
 * @brief GNSS 30 Click context object.
 * @details Context object definition of GNSS 30 Click driver.
 */
typedef struct
{
    // Output pins
    digital_out_t rst;                          /**< Reset pin(active low). */
    digital_out_t bt;                           /**< Boot mode pin(active high). */

    // Input pins
    digital_in_t pps;                           /**< Pulse per second pin. */

    // Modules
    uart_t uart;                                /**< UART driver object. */

    // Buffers
    uint8_t uart_rx_buffer[ GNSS30_RX_DRV_BUFFER_SIZE ];  /**< RX Buffer size. */
    uint8_t uart_tx_buffer[ GNSS30_TX_DRV_BUFFER_SIZE ];  /**< TX Buffer size. */

} gnss30_t;

/**
 * @brief GNSS 30 Click configuration object.
 * @details Configuration object definition of GNSS 30 Click driver.
 */
typedef struct
{
    // Communication gpio pins
    pin_name_t rx_pin;                          /**< RX pin. */
    pin_name_t tx_pin;                          /**< TX pin. */

    // Additional gpio pins
    pin_name_t rst;                             /**< Reset pin descriptor. */
    pin_name_t bt;                              /**< Boot mode pin descriptor. */
    pin_name_t pps;                             /**< Pulse per second pin descriptor. */

    // Static variable
    uint32_t         baud_rate;                 /**< Clock speed. */
    bool             uart_blocking;             /**< Wait for interrupt or not. */
    uart_data_bits_t data_bit;                  /**< Data bits. */
    uart_parity_t    parity_bit;                /**< Parity bit. */
    uart_stop_bits_t stop_bit;                  /**< Stop bits. */

} gnss30_cfg_t;

/**
 * @brief GNSS 30 Click return value data.
 * @details Predefined enum values for driver return values.
 */
typedef enum
{
    GNSS30_OK = 0,
    GNSS30_ERROR = -1

} gnss30_return_value_t;

/*!
 * @addtogroup gnss30 GNSS 30 Click Driver
 * @brief API for configuring and manipulating GNSS 30 Click driver.
 * @{
 */

/**
 * @brief GNSS 30 configuration object setup function.
 * @details This function initializes Click configuration structure to initial
 * values.
 * @param[out] cfg : Click configuration structure.
 * See #gnss30_cfg_t object definition for detailed explanation.
 * @return Nothing.
 * @note The all used pins will be set to unconnected state.
 */
void gnss30_cfg_setup ( gnss30_cfg_t *cfg );

/**
 * @brief GNSS 30 initialization function.
 * @details This function initializes all necessary pins and peripherals used
 * for this Click board.
 * @param[out] ctx : Click context object.
 * See #gnss30_t object definition for detailed explanation.
 * @param[in] cfg : Click configuration structure.
 * See #gnss30_cfg_t object definition for detailed explanation.
 * @return @li @c  0 - Success,
 *         @li @c -1 - Error.
 * See #err_t definition for detailed explanation.
 * @note None.
 */
err_t gnss30_init ( gnss30_t *ctx, gnss30_cfg_t *cfg );

/**
 * @brief GNSS 30 default configuration function.
 * @details This function executes a default configuration of GNSS 30
 * Click board.
 * @param[in] ctx : Click context object.
 * See #gnss30_t object definition for detailed explanation.
 * @return @li @c  0 - Success,
 *         @li @c -1 - Error.
 * See #err_t definition for detailed explanation.
 * @note This function can consist any necessary configuration or setting to put
 * device into operating mode.
 */
err_t gnss30_default_cfg ( gnss30_t *ctx );

/**
 * @brief GNSS 30 data writing function.
 * @details This function writes a desired number of data bytes by using UART serial interface.
 * @param[in] ctx : Click context object.
 * See #gnss30_t object definition for detailed explanation.
 * @param[in] data_in : Data buffer for sending.
 * @param[in] len : Number of bytes for sending.
 * @return @li @c  >=0 - Success,
 *         @li @c   <0 - Error.
 * See #err_t definition for detailed explanation.
 * @note None.
 */
err_t gnss30_generic_write ( gnss30_t *ctx, uint8_t *data_in, uint16_t len );

/**
 * @brief GNSS 30 data reading function.
 * @details This function reads a desired number of data bytes by using UART serial interface.
 * @param[in] ctx : Click context object.
 * See #gnss30_t object definition for detailed explanation.
 * @param[out] data_out : Output read data.
 * @param[in] len : Number of bytes to be read.
 * @return @li @c  >0 - Number of data bytes read,
 *         @li @c <=0 - Error/Empty Ring buffer.
 * See #err_t definition for detailed explanation.
 * @note None.
 */
err_t gnss30_generic_read ( gnss30_t *ctx, uint8_t *data_out, uint16_t len );

/**
 * @brief GNSS 30 send command function.
 * @details This function sends a desired command to the device and waits for
 * the command reply message.
 * @param[in] ctx : Click context object.
 * See #gnss30_t object definition for detailed explanation.
 * @param[in] cmd : Command string without the CR LF ending.
 * @return @li @c  0 - Success,
 *         @li @c -1 - Error.
 * See #err_t definition for detailed explanation.
 * @note None.
 */
err_t gnss30_send_cmd ( gnss30_t *ctx, uint8_t *cmd );

/**
 * @brief GNSS 30 set RST pin function.
 * @details This function sets the RST pin to desired logic state.
 * @param[in] ctx : Click context object.
 * See #gnss30_t object definition for detailed explanation.
 * @param[in] state : Pin logic state.
 * @return Nothing.
 * @note None.
 */
void gnss30_set_rst_pin ( gnss30_t *ctx, uint8_t state );

/**
 * @brief GNSS 30 set BT pin function.
 * @details This function sets the BT pin to desired logic state.
 * @param[in] ctx : Click context object.
 * See #gnss30_t object definition for detailed explanation.
 * @param[in] state : Pin logic state.
 * @return Nothing.
 * @note None.
 */
void gnss30_set_bt_pin ( gnss30_t *ctx, uint8_t state );

/**
 * @brief GNSS 30 get PPS pin function.
 * @details This function returns the PPS pin logic state.
 * @param[in] ctx : Click context object.
 * See #gnss30_t object definition for detailed explanation.
 * @return PPS pin logic state.
 * @note None.
 */
uint8_t gnss30_get_pps_pin ( gnss30_t *ctx );

/**
 * @brief GNSS 30 reset device function.
 * @details This function resets the device by toggling the RST pin.
 * @param[in] ctx : Click context object.
 * See #gnss30_t object definition for detailed explanation.
 * @return Nothing.
 * @note None.
 */
void gnss30_reset_device ( gnss30_t *ctx );

/**
 * @brief GNSS 30 parse GGA function.
 * @details This function parses the GGA data from the read response buffer.
 * @param[in] rsp_buf : Response buffer.
 * @param[in] gga_element : GGA element position [1-14].
 * @param[out] element_data : Element data parsed.
 * @return @li @c  0 - Success,
 *         @li @c -1 - Error.
 * See #err_t definition for detailed explanation.
 * @note None.
 */
err_t gnss30_parse_gga ( uint8_t *rsp_buf, uint8_t gga_element, uint8_t *element_data );

#ifdef __cplusplus
}
#endif
#endif // GNSS30_H

/*! @} */ // gnss30

// ------------------------------------------------------------------------ END
