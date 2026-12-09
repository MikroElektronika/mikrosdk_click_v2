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
 * @file proteusiii.h
 * @brief This file contains API for Proteus-III Click Driver.
 */

#ifndef PROTEUSIII_H
#define PROTEUSIII_H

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
#include "drv_spi_master.h"
#include "spi_specifics.h"

/*!
 * @addtogroup proteusiii Proteus-III Click Driver
 * @brief API for configuring and manipulating Proteus-III Click driver.
 * @{
 */

/**
 * @defgroup proteusiii_cmd Proteus-III Device Settings
 * @brief Commands and settings of Proteus-III Click driver.
 */

/**
 * @addtogroup proteusiii_cmd
 * @{
 */

/**
 * @brief Proteus-III start byte.
 * @details Specified start byte of Proteus-III Click driver.
 */
#define PROTEUSIII_START_BYTE                           0x02

/**
 * @brief Proteus-III commands type settings.
 * @details Specified commands type settings of Proteus-III Click driver.
 */
#define PROTEUSIII_CMD_TYPE_REQ                         0x00
#define PROTEUSIII_CMD_TYPE_CNF                         0x40
#define PROTEUSIII_CMD_TYPE_IND                         0x80
#define PROTEUSIII_CMD_TYPE_RSP                         0xC0
#define PROTEUSIII_CMD_TYPE_MASK                        0xC0

/**
 * @brief Proteus-III commands request settings.
 * @details Specified commands request settings of Proteus-III Click driver.
 */
#define PROTEUSIII_CMD_REQ_RESET                        0x00
#define PROTEUSIII_CMD_REQ_GET_STATE                    0x01
#define PROTEUSIII_CMD_REQ_SLEEP                        0x02
#define PROTEUSIII_CMD_REQ_DATA                         0x04
#define PROTEUSIII_CMD_REQ_CONNECT                      0x06
#define PROTEUSIII_CMD_REQ_DISCONNECT                   0x07
#define PROTEUSIII_CMD_REQ_SCAN_START                   0x09
#define PROTEUSIII_CMD_REQ_SCAN_STOP                    0x0A
#define PROTEUSIII_CMD_REQ_GET_DEVICES                  0x0B
#define PROTEUSIII_CMD_REQ_SET_BEACON                   0x0C
#define PROTEUSIII_CMD_REQ_PASSKEY                      0x0D
#define PROTEUSIII_CMD_REQ_DELETE_BONDS                 0x0E
#define PROTEUSIII_CMD_REQ_GET_BONDS                    0x0F
#define PROTEUSIII_CMD_REQ_GET                          0x10
#define PROTEUSIII_CMD_REQ_SET                          0x11
#define PROTEUSIII_CMD_REQ_PHY_UPDATE                   0x1A
#define PROTEUSIII_CMD_REQ_FACTORY_RESET                0x1C
#define PROTEUSIII_CMD_REQ_DTM_START                    0x1D
#define PROTEUSIII_CMD_REQ_DTM                          0x1E
#define PROTEUSIII_CMD_REQ_BOOTLOADER                   0x1F
#define PROTEUSIII_CMD_REQ_NUMERIC_COMP                 0x24
#define PROTEUSIII_CMD_REQ_GPIO_LOCAL_WRITE_CFG         0x25
#define PROTEUSIII_CMD_REQ_GPIO_LOCAL_WRITE             0x26
#define PROTEUSIII_CMD_REQ_GPIO_LOCAL_READ              0x27
#define PROTEUSIII_CMD_REQ_GPIO_REMOTE_WRITE_CFG        0x28
#define PROTEUSIII_CMD_REQ_GPIO_REMOTE_WRITE            0x29
#define PROTEUSIII_CMD_REQ_GPIO_REMOTE_READ             0x2A
#define PROTEUSIII_CMD_REQ_GPIO_LOCAL_READ_CFG          0x2B
#define PROTEUSIII_CMD_REQ_GPIO_REMOTE_READ_CFG         0x2C
#define PROTEUSIII_CMD_REQ_ALLOW_UNBONDED_CONN          0x2D

/**
 * @brief Proteus-III commands confirmation settings.
 * @details Specified commands confirmation settings of Proteus-III Click driver.
 */
#define PROTEUSIII_CMD_CNF_RESET                        0x40
#define PROTEUSIII_CMD_CNF_GET_STATE                    0x41
#define PROTEUSIII_CMD_CNF_SLEEP                        0x42
#define PROTEUSIII_CMD_CNF_DATA                         0x44
#define PROTEUSIII_CMD_CNF_CONNECT                      0x46
#define PROTEUSIII_CMD_CNF_DISCONNECT                   0x47
#define PROTEUSIII_CMD_CNF_SCAN_START                   0x49
#define PROTEUSIII_CMD_CNF_SCAN_STOP                    0x4A
#define PROTEUSIII_CMD_CNF_GET_DEVICES                  0x4B
#define PROTEUSIII_CMD_CNF_SET_BEACON                   0x4C
#define PROTEUSIII_CMD_CNF_PASSKEY                      0x4D
#define PROTEUSIII_CMD_CNF_DELETE_BONDS                 0x4E
#define PROTEUSIII_CMD_CNF_GET_BONDS                    0x4F
#define PROTEUSIII_CMD_CNF_GET                          0x50
#define PROTEUSIII_CMD_CNF_SET                          0x51
#define PROTEUSIII_CMD_CNF_PHY_UPDATE                   0x5A
#define PROTEUSIII_CMD_CNF_FACTORY_RESET                0x5C
#define PROTEUSIII_CMD_CNF_DTM_START                    0x5D
#define PROTEUSIII_CMD_CNF_DTM                          0x5E
#define PROTEUSIII_CMD_CNF_BOOTLOADER                   0x5F
#define PROTEUSIII_CMD_CNF_NUMERIC_COMP                 0x64
#define PROTEUSIII_CMD_CNF_GPIO_LOCAL_WRITE_CFG         0x65
#define PROTEUSIII_CMD_CNF_GPIO_LOCAL_WRITE             0x66
#define PROTEUSIII_CMD_CNF_GPIO_LOCAL_READ              0x67
#define PROTEUSIII_CMD_CNF_GPIO_REMOTE_WRITE_CFG        0x68
#define PROTEUSIII_CMD_CNF_GPIO_REMOTE_WRITE            0x69
#define PROTEUSIII_CMD_CNF_GPIO_REMOTE_READ             0x6A
#define PROTEUSIII_CMD_CNF_GPIO_LOCAL_READ_CFG          0x6B
#define PROTEUSIII_CMD_CNF_GPIO_REMOTE_READ_CFG         0x6C
#define PROTEUSIII_CMD_CNF_ALLOW_UNBONDED_CONN          0x6D

/**
 * @brief Proteus-III commands indication settings.
 * @details Specified commands indication settings of Proteus-III Click driver.
 */
#define PROTEUSIII_CMD_IND_SLEEP                        0x82
#define PROTEUSIII_CMD_IND_DATA                         0x84
#define PROTEUSIII_CMD_IND_CONNECT                      0x86
#define PROTEUSIII_CMD_IND_DISCONNECT                   0x87
#define PROTEUSIII_CMD_IND_SECURITY                     0x88
#define PROTEUSIII_CMD_IND_RSSI                         0x8B
#define PROTEUSIII_CMD_IND_BEACON                       0x8C
#define PROTEUSIII_CMD_IND_PASSKEY                      0x8D
#define PROTEUSIII_CMD_IND_PHY_UPDATE                   0x9A
#define PROTEUSIII_CMD_IND_DISPLAY_PASSKEY              0xA4
#define PROTEUSIII_CMD_IND_GPIO_LOCAL_WRITE             0xA6
#define PROTEUSIII_CMD_IND_GPIO_REMOTE_WRITE_CFG        0xA8
#define PROTEUSIII_CMD_IND_GPIO_REMOTE_WRITE            0xA9

/**
 * @brief Proteus-III commands response settings.
 * @details Specified commands response settings of Proteus-III Click driver.
 */
#define PROTEUSIII_CMD_RSP_TX_COMPLETE                  0xC4
#define PROTEUSIII_CMD_RSP_CHANNEL_OPEN                 0xC6
#define PROTEUSIII_CMD_RSP_BEACON                       0xCC

/**
 * @brief Proteus-III user settings index list.
 * @details Specified user settings index list of Proteus-III Click driver.
 */
#define PROTEUSIII_SET_IDX_FS_FW_VERSION                0x01
#define PROTEUSIII_SET_IDX_RF_DEVICE_NAME               0x02
#define PROTEUSIII_SET_IDX_FS_MAC                       0x03
#define PROTEUSIII_SET_IDX_FS_BTMAC                     0x04
#define PROTEUSIII_SET_IDX_RF_ADV_TIMEOUT               0x07
#define PROTEUSIII_SET_IDX_RF_CONN_TIMING               0x08
#define PROTEUSIII_SET_IDX_RF_SCAN_TIMING               0x09
#define PROTEUSIII_SET_IDX_RF_SCAN_FACTOR               0x0A
#define PROTEUSIII_SET_IDX_RF_SEC_FLAGS                 0x0C
#define PROTEUSIII_SET_IDX_RF_SCAN_FLAGS                0x0D
#define PROTEUSIII_SET_IDX_RF_BEACON_FLAGS              0x0E
#define PROTEUSIII_SET_IDX_FS_DEVICE_INFO               0x0F
#define PROTEUSIII_SET_IDX_FS_SERIAL_NUMBER             0x10
#define PROTEUSIII_SET_IDX_RF_TX_POWER                  0x11
#define PROTEUSIII_SET_IDX_RF_STATIC_PASSKEY            0x12
#define PROTEUSIII_SET_IDX_DIS_FLAGS                    0x13
#define PROTEUSIII_SET_IDX_DIS_MANUF_NAME               0x14
#define PROTEUSIII_SET_IDX_DIS_MODEL_NUMBER             0x15
#define PROTEUSIII_SET_IDX_DIS_SERIAL_NUMBER            0x16
#define PROTEUSIII_SET_IDX_DIS_HW_VERSION               0x17
#define PROTEUSIII_SET_IDX_DIS_SW_VERSION               0x18
#define PROTEUSIII_SET_IDX_RF_APPEARANCE                0x19
#define PROTEUSIII_SET_IDX_RF_SPP_BASE_UUID             0x1A
#define PROTEUSIII_SET_IDX_CFG_FLAGS                    0x1C
#define PROTEUSIII_SET_IDX_RF_ADV_FLAGS                 0x1D
#define PROTEUSIII_SET_IDX_SPI_CONFIG_INDEX             0x1E
#define PROTEUSIII_SET_IDX_RF_SPP_SERVICE_UUID          0x20
#define PROTEUSIII_SET_IDX_RF_SPP_RX_UUID               0x21
#define PROTEUSIII_SET_IDX_RF_SPP_TX_UUID               0x22
#define PROTEUSIII_SET_IDX_RF_COMPANY_ID                0x23

/**
 * @brief Proteus-III CNF_GET status settings.
 * @details Specified CNF_GET status settings of Proteus-III Click driver.
 */
#define PROTEUSIII_CNF_GET_STATUS_OK                    0x00
#define PROTEUSIII_CNF_GET_STATUS_FAILED                0x01
#define PROTEUSIII_CNF_GET_STATUS_NOT_PERMITTED         0xFF

/**
 * @brief Proteus-III CNF_DATA status settings.
 * @details Specified CNF_DATA status settings of Proteus-III Click driver.
 */
#define PROTEUSIII_CNF_DATA_STATUS_OK                   0x00
#define PROTEUSIII_CNF_DATA_STATUS_FAILED               0x01
#define PROTEUSIII_CNF_DATA_STATUS_NOT_PERMITTED        0xFF

/**
 * @brief Proteus-III IND_DISCONNECT reason settings.
 * @details Specified IND_DISCONNECT reason settings of Proteus-III Click driver.
 */
#define PROTEUSIII_IND_DISC_REASON_TIMEOUT              0x08
#define PROTEUSIII_IND_DISC_REASON_USER_TERM            0x13
#define PROTEUSIII_IND_DISC_REASON_HOST_TERM            0x16
#define PROTEUSIII_IND_DISC_REASON_CONN_INTERVAL        0x3B
#define PROTEUSIII_IND_DISC_REASON_MIC_FAILURE          0x3D
#define PROTEUSIII_IND_DISC_REASON_SETUP_FAILED         0x3E

/**
 * @brief Proteus-III IND_SECURITY status settings.
 * @details Specified IND_SECURITY status settings of Proteus-III Click driver.
 */
#define PROTEUSIII_IND_SEC_STATUS_RE_BONDED             0x00
#define PROTEUSIII_IND_SEC_STATUS_BONDED                0x01
#define PROTEUSIII_IND_SEC_STATUS_PAIRED                0x02

/**
 * @brief Proteus-III response timeout settings.
 * @details Specified response timeout settings of Proteus-III Click driver.
 */
#define PROTEUSIII_RSP_TIMEOUT_1000MS                   1000
#define PROTEUSIII_WAIT_TIME_1S                         1

/**
 * @brief Proteus-III packet buffer size.
 * @details Payload storage for Proteus-III Click, including a spare string terminator.
 * @note Normal command mode only; high throughput mode is not supported.
 */
#define PROTEUSIII_PAYLOAD_BUFFER_SIZE                  256

/**
 * @brief Proteus-III PHY settings.
 * @details Bluetooth LE PHY values used by Proteus-III Click.
 */
#define PROTEUSIII_PHY_1MBIT                            0x01
#define PROTEUSIII_PHY_2MBIT                            0x02
#define PROTEUSIII_PHY_CODED                            0x04

/**
 * @brief Data sample selection.
 * @details This macro sets data samples for SPI modules.
 * @note Available only on Microchip PIC family devices.
 * This macro will set data sampling for all SPI modules on MCU. 
 * Can be overwritten with @b proteusiii_init which will set
 * @b SET_SPI_DATA_SAMPLE_MIDDLE by default on the mapped mikrobus.
 */
#define PROTEUSIII_SET_DATA_SAMPLE_EDGE                 SET_SPI_DATA_SAMPLE_EDGE
#define PROTEUSIII_SET_DATA_SAMPLE_MIDDLE               SET_SPI_DATA_SAMPLE_MIDDLE

/*! @} */ // proteusiii_cmd

/**
 * @defgroup proteusiii_map Proteus-III MikroBUS Map
 * @brief MikroBUS pin mapping of Proteus-III Click driver.
 */

/**
 * @addtogroup proteusiii_map
 * @{
 */

/**
 * @brief MikroBUS pin mapping.
 * @details Mapping pins of Proteus-III Click to the selected MikroBUS.
 * @note Set JP1 PIN17 SEL to INT (positions 1-2). PWM is not used.
 */
#define PROTEUSIII_MAP_MIKROBUS( cfg, mikrobus ) \
    cfg.miso = MIKROBUS( mikrobus, MIKROBUS_MISO ); \
    cfg.mosi = MIKROBUS( mikrobus, MIKROBUS_MOSI ); \
    cfg.sck  = MIKROBUS( mikrobus, MIKROBUS_SCK ); \
    cfg.cs   = MIKROBUS( mikrobus, MIKROBUS_CS ); \
    cfg.boot = MIKROBUS( mikrobus, MIKROBUS_AN ); \
    cfg.rst  = MIKROBUS( mikrobus, MIKROBUS_RST ); \
    cfg.int_pin = MIKROBUS( mikrobus, MIKROBUS_INT )

/*! @} */ // proteusiii_map
/*! @} */ // proteusiii

/**
 * @brief Proteus-III Click command packet structure object.
 * @details Command packet structure object definition of Proteus-III Click driver.
 */
typedef struct
{
    uint8_t cmd;                                        /**< Command code. */
    uint8_t payload[ PROTEUSIII_PAYLOAD_BUFFER_SIZE ];  /**< Payload buffer. */
    uint8_t payload_len;                                /**< Payload length (0-255 bytes). */

} proteusiii_packet_t;

/**
 * @brief Proteus-III Click context object.
 * @details Context object definition of Proteus-III Click driver.
 */
typedef struct
{
    // Output pins
    digital_out_t boot;             /**< Bootloader select pin (active low). */
    digital_out_t rst;              /**< Reset pin (active low). */
    digital_out_t wup;              /**< Shared INT pin, output only during wake-up. */

    // Input pins
    digital_in_t int_pin;           /**< Module SPI interrupt (active high). */

    // Modules
    spi_master_t spi;               /**< SPI driver object. */
    pin_name_t chip_select;         /**< Chip select pin descriptor. */
    pin_name_t interrupt_pin;       /**< Shared pin descriptor for direction changes. */

    // Buffers
    proteusiii_packet_t cmd_pkt;    /**< Command packet structure. */
    proteusiii_packet_t evt_pkt;    /**< Confirmation/Indication/Response event packet. */
    uint8_t evt_pending;            /**< Event captured during a command write. */

} proteusiii_t;

/**
 * @brief Proteus-III Click configuration object.
 * @details Configuration object definition of Proteus-III Click driver.
 */
typedef struct
{
    // Communication gpio pins
    pin_name_t miso;                /**< Master input - slave output pin. */
    pin_name_t mosi;                /**< Master output - slave input pin. */
    pin_name_t sck;                 /**< SPI clock pin. */
    pin_name_t cs;                  /**< Chip select pin (active low). */

    // Additional gpio pins
    pin_name_t boot;                /**< Bootloader select pin (active low). */
    pin_name_t rst;                 /**< Reset pin (active low). */
    pin_name_t int_pin;             /**< Shared SPI interrupt/wake-up pin. */

    // Static variable
    uint32_t spi_speed;                           /**< SPI serial speed. */
    spi_master_mode_t spi_mode;                   /**< SPI master mode. */
    spi_master_chip_select_polarity_t cs_polarity; /**< Chip select polarity. */

} proteusiii_cfg_t;

/**
 * @brief Proteus-III Click return value data.
 * @details Predefined enum values for driver return values.
 */
typedef enum
{
    PROTEUSIII_OK = 0,
    PROTEUSIII_ERROR = -1,
    PROTEUSIII_BUSY = -2

} proteusiii_return_value_t;

/*!
 * @addtogroup proteusiii Proteus-III Click Driver
 * @brief API for configuring and manipulating Proteus-III Click driver.
 * @{
 */

/**
 * @brief Proteus-III configuration object setup function.
 * @details This function initializes Click configuration structure to initial
 * values.
 * @param[out] cfg : Click configuration structure.
 * See #proteusiii_cfg_t object definition for detailed explanation.
 * @return Nothing.
 * @note The all used pins will be set to unconnected state.
 */
void proteusiii_cfg_setup ( proteusiii_cfg_t *cfg );

/**
 * @brief Proteus-III initialization function.
 * @details This function initializes all necessary pins and peripherals used
 * for this Click board.
 * @param[out] ctx : Click context object.
 * See #proteusiii_t object definition for detailed explanation.
 * @param[in] cfg : Click configuration structure.
 * See #proteusiii_cfg_t object definition for detailed explanation.
 * @return @li @c  0 - Success,
 *         @li @c -1 - Error.
 * See #err_t definition for detailed explanation.
 * @note Uses factory SPI mode 2 and active-high INT; keep JP1 on INT (1-2).
 * Call reset_device after initialization. The PWM pin must not drive module pin 17.
 */
err_t proteusiii_init ( proteusiii_t *ctx, proteusiii_cfg_t *cfg );

/**
 * @brief Proteus-III set RST pin function.
 * @details This function sets the reset pin logic state.
 * @param[in] ctx : Click context object.
 * See #proteusiii_t object definition for detailed explanation.
 * @param[in] state : Pin logic state.
 * @return None.
 * @note Keep CS inactive when changing RST; it also controls the ClickID mux.
 */
void proteusiii_set_rst_pin ( proteusiii_t *ctx, uint8_t state );

/**
 * @brief Proteus-III set BOOT pin function.
 * @details This function sets the bootloader pin logic state.
 * @param[in] ctx : Click context object.
 * See #proteusiii_t object definition for detailed explanation.
 * @param[in] state : Pin logic state.
 * @return Nothing.
 * @note Keep BOOT high for normal operation; it is sampled at reset.
 */
void proteusiii_set_boot_pin ( proteusiii_t *ctx, uint8_t state );

/**
 * @brief Proteus-III get INT pin function.
 * @details This function reads the module interrupt pin logic state.
 * @param[in] ctx : Click context object.
 * See #proteusiii_t object definition for detailed explanation.
 * @return @li @c 0 - Pin low,
 *         @li @c 1 - Pin high.
 * @note Active high at the factory SPI setting; use JP1 positions 1-2.
 */
uint8_t proteusiii_get_int_pin ( proteusiii_t *ctx );

/**
 * @brief Proteus-III reset device function.
 * @details This function resets the device by toggling the reset pin logic state.
 * @param[in] ctx : Click context object.
 * See #proteusiii_t object definition for detailed explanation.
 * @return @li @c  0 - Correct packet received,
 *         @li @c -1 - Error.
 * @note RST also controls the ClickID mux. Readiness is confirmed by GET_STATE_CNF.
 */
err_t proteusiii_reset_device ( proteusiii_t *ctx );

/**
 * @brief Proteus-III wake-up function.
 * @details This function wakes a sleeping module using the shared interrupt/wake-up pin.
 * @param[in] ctx : Click context object.
 * See #proteusiii_t object definition for detailed explanation.
 * @return @li @c 0 - Success,
 *         @li @c -1 - Error.
 * See #err_t definition for detailed explanation.
 * @note Call only after the module has entered sleep. The active-high wake pulse
 * lasts 10 ms; the pin is then released to input before waiting for GET_STATE_CNF.
 */
err_t proteusiii_wake_up ( proteusiii_t *ctx );

/**
 * @brief Proteus-III send command function.
 * @details This function sends a desired command packet from the Click context object.
 * @param[in] ctx : Click context object.
 * See #proteusiii_t object definition for detailed explanation.
 * @return @li @c 0 - Success,
 *         @li @c -1 - SPI or packet error,
 *         @li @c -2 - An unread event is pending; no command was sent.
 * See #err_t definition for detailed explanation.
 * @note An event arriving during the SPI write is retained for read_event.
 * Read it before the next command. Wait for each command confirmation before
 * issuing another request; success here only confirms the transport operation.
 * A transfer error does not prove that the module rejected the command.
 */
err_t proteusiii_send_cmd ( proteusiii_t *ctx );

/**
 * @brief Proteus-III read event function.
 * @details This function reads an event packet and stores it in the Click context object.
 * It waits up to 1 second for the module interrupt when no event is already buffered.
 * @param[in] ctx : Click context object.
 * See #proteusiii_t object definition for detailed explanation.
 * @return @li @c 0 - Success,
 *         @li @c -1 - Error.
 * See #err_t definition for detailed explanation.
 * @note Uses active-high SPI_INT. Standard mode payloads up to 255 bytes are
 * supported; high throughput mode must remain disabled.
 */
err_t proteusiii_read_event ( proteusiii_t *ctx );

/**
 * @brief Proteus-III wait for event function.
 * @details This function waits for the desired event packet and stores it in the Click context object.
 * @param[in] ctx : Click context object.
 * See #proteusiii_t object definition for detailed explanation.
 * @param[in] cmd : Expected packet command byte.
 * @param[in] max_time_s : Polling timeout in seconds, excluding SPI transfer time.
 * @return @li @c 0 - Success,
 *         @li @c -1 - Error.
 * See #err_t definition for detailed explanation.
 * @note Unrelated events are consumed and discarded. Use read_event instead
 * when the application must process all asynchronous events.
 */
err_t proteusiii_wait_for_event ( proteusiii_t *ctx, uint8_t cmd, uint8_t max_time_s );

/**
 * @brief Proteus-III clear buffers function.
 * @details This function clears the locally buffered event and the event packet object.
 * @param[in] ctx : Click context object.
 * See #proteusiii_t object definition for detailed explanation.
 * @return Nothing.
 * @note Does not flush packets waiting in the module or change the command packet.
 */
void proteusiii_clear_buffers ( proteusiii_t *ctx );

/**
 * @brief Proteus-III set user settings function.
 * @details This function writes data to a desired user settings index.
 * @param[in] ctx : Click context object.
 * See #proteusiii_t object definition for detailed explanation.
 * @param[in] set_idx : User settings index.
 * @param[in] data_in : Data buffer to be written.
 * @param[in] len : Number of data bytes.
 * @return @li @c 0 - Success,
 *         @li @c -1 - SPI, packet, timeout, or module error,
 *         @li @c -2 - An unread event is pending; no command was sent.
 * See #err_t definition for detailed explanation.
 * @note Compare the current value before writing to avoid unnecessary flash wear.
 * Settings are persistent; some restart the module immediately. Do not change
 * SPI_ConfigIndex to an active-low interrupt configuration with this driver.
 * The setting data must fit in 254 bytes, leaving one byte for its index.
 */
err_t proteusiii_set_user_setting ( proteusiii_t *ctx, uint8_t set_idx, uint8_t *data_in, uint8_t len );

/**
 * @brief Proteus-III get user settings function.
 * @details This function reads data from the desired user settings index and stores it
 * in the Click context event packet object.
 * @param[in] ctx : Click context object.
 * See #proteusiii_t object definition for detailed explanation.
 * @param[in] set_idx : User settings index.
 * @return @li @c 0 - Success,
 *         @li @c -1 - SPI, packet, timeout, or module error,
 *         @li @c -2 - An unread event is pending; no command was sent.
 * See #err_t definition for detailed explanation.
 * @note None.
 */
err_t proteusiii_get_user_setting ( proteusiii_t *ctx, uint8_t set_idx );

#ifdef __cplusplus
}
#endif
#endif // PROTEUSIII_H

/*! @} */ // proteusiii

// ------------------------------------------------------------------------ END
