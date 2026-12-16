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
 * @file radar4.h
 * @brief This file contains API for Radar 4 Click Driver.
 */

#ifndef RADAR4_H
#define RADAR4_H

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
#include "drv_i2c_master.h"
#include "drv_spi_master.h"
#include "spi_specifics.h"

/*!
 * @addtogroup radar4 Radar 4 Click Driver
 * @brief API for configuring and manipulating Radar 4 Click driver.
 * @{
 */

/**
 * @defgroup radar4_reg Radar 4 Registers List
 * @brief List of registers of Radar 4 Click driver.
 */

/**
 * @addtogroup radar4_reg
 * @{
 */

/**
 * @brief Radar 4 Click register addresses.
 * @details Radar 4 Click uses 7-bit register addresses and 24-bit register data.
 */
#define RADAR4_REG_MAIN                         0x00
#define RADAR4_REG_ADC0                         0x01
#define RADAR4_REG_CHIP_ID                      0x02
#define RADAR4_REG_STAT1                        0x03
#define RADAR4_REG_PACR1                        0x04
#define RADAR4_REG_PACR2                        0x05
#define RADAR4_REG_SFCTL                        0x06
#define RADAR4_REG_SADC_CTRL                    0x07
#define RADAR4_REG_CSI_0                        0x08
#define RADAR4_REG_CSI_1                        0x09
#define RADAR4_REG_CSI_2                        0x0A
#define RADAR4_REG_CSCI                         0x0B
#define RADAR4_REG_CSDS_0                       0x0C
#define RADAR4_REG_CSDS_1                       0x0D
#define RADAR4_REG_CSDS_2                       0x0E
#define RADAR4_REG_CSCDS                        0x0F
#define RADAR4_REG_CSU1_0                       0x10
#define RADAR4_REG_CSU1_1                       0x11
#define RADAR4_REG_CSU1_2                       0x12
#define RADAR4_REG_CSD1_0                       0x13
#define RADAR4_REG_CSD1_1                       0x14
#define RADAR4_REG_CSD1_2                       0x15
#define RADAR4_REG_CSC1                         0x16
#define RADAR4_REG_CSU2_0                       0x17
#define RADAR4_REG_CSU2_1                       0x18
#define RADAR4_REG_CSU2_2                       0x19
#define RADAR4_REG_CSD2_0                       0x1A
#define RADAR4_REG_CSD2_1                       0x1B
#define RADAR4_REG_CSD2_2                       0x1C
#define RADAR4_REG_CSC2                         0x1D
#define RADAR4_REG_CSU3_0                       0x1E
#define RADAR4_REG_CSU3_1                       0x1F
#define RADAR4_REG_CSU3_2                       0x20
#define RADAR4_REG_CSD3_0                       0x21
#define RADAR4_REG_CSD3_1                       0x22
#define RADAR4_REG_CSD3_2                       0x23
#define RADAR4_REG_CSC3                         0x24
#define RADAR4_REG_CSU4_0                       0x25
#define RADAR4_REG_CSU4_1                       0x26
#define RADAR4_REG_CSU4_2                       0x27
#define RADAR4_REG_CSD4_0                       0x28
#define RADAR4_REG_CSD4_1                       0x29
#define RADAR4_REG_CSD4_2                       0x2A
#define RADAR4_REG_CSC4                         0x2B
#define RADAR4_REG_CCR0                         0x2C
#define RADAR4_REG_CCR1                         0x2D
#define RADAR4_REG_CCR2                         0x2E
#define RADAR4_REG_CCR3                         0x2F
#define RADAR4_REG_PLL1_0                       0x30
#define RADAR4_REG_PLL1_1                       0x31
#define RADAR4_REG_PLL1_2                       0x32
#define RADAR4_REG_PLL1_3                       0x33
#define RADAR4_REG_PLL1_4                       0x34
#define RADAR4_REG_PLL1_5                       0x35
#define RADAR4_REG_PLL1_6                       0x36
#define RADAR4_REG_PLL1_7                       0x37
#define RADAR4_REG_PLL2_0                       0x38
#define RADAR4_REG_PLL2_1                       0x39
#define RADAR4_REG_PLL2_2                       0x3A
#define RADAR4_REG_PLL2_3                       0x3B
#define RADAR4_REG_PLL2_4                       0x3C
#define RADAR4_REG_PLL2_5                       0x3D
#define RADAR4_REG_PLL2_6                       0x3E
#define RADAR4_REG_PLL2_7                       0x3F
#define RADAR4_REG_PLL3_0                       0x40
#define RADAR4_REG_PLL3_1                       0x41
#define RADAR4_REG_PLL3_2                       0x42
#define RADAR4_REG_PLL3_3                       0x43
#define RADAR4_REG_PLL3_4                       0x44
#define RADAR4_REG_PLL3_5                       0x45
#define RADAR4_REG_PLL3_6                       0x46
#define RADAR4_REG_PLL3_7                       0x47
#define RADAR4_REG_PLL4_0                       0x48
#define RADAR4_REG_PLL4_1                       0x49
#define RADAR4_REG_PLL4_2                       0x4A
#define RADAR4_REG_PLL4_3                       0x4B
#define RADAR4_REG_PLL4_4                       0x4C
#define RADAR4_REG_PLL4_5                       0x4D
#define RADAR4_REG_PLL4_6                       0x4E
#define RADAR4_REG_PLL4_7                       0x4F
#define RADAR4_REG_RFT0                         0x55
#define RADAR4_REG_RFT1                         0x56
#define RADAR4_REG_PLL_DFT0                     0x59
#define RADAR4_REG_STAT0                        0x5D
#define RADAR4_REG_SADC_RESULT                  0x5E
#define RADAR4_REG_FSTAT                        0x5F
#define RADAR4_REG_FIFO                         0x60

/*! @} */ // radar4_reg

/**
 * @defgroup radar4_set Radar 4 Registers Settings
 * @brief Settings for registers of Radar 4 Click driver.
 */

/**
 * @addtogroup radar4_set
 * @{
 */

/**
 * @brief Radar 4 Click SPI interface settings.
 * @details These macros define the SPI frame size, write command flag,
 * and register address and data fields.
 */
#define RADAR4_SPI_FRAME_SIZE                   4
#define RADAR4_SPI_WRITE                        0x01
#define RADAR4_REG_DATA_MASK                    0x00FFFFFFul
#define RADAR4_REG_ADDRESS_MASK                 0x7F
#define RADAR4_REG_ADDRESS_POS                  25

/**
 * @brief Radar 4 Click FIFO burst settings.
 * @details These macros define the FIFO burst command, transfer sizes, sample
 * packing, and nibble mask.
 */
#define RADAR4_FIFO_BURST_READ_CMD              0xFFC00000ul
#define RADAR4_FIFO_BURST_HEADER_SIZE           4
#define RADAR4_FIFO_WORD_SIZE                   3
#define RADAR4_FIFO_SAMPLES_PER_WORD            2
#define RADAR4_FIFO_NIBBLE_MASK                 0x0F

/**
 * @brief Radar 4 Click global status flags.
 * @details These macros define status flags returned during SPI transfers and
 * the mask used to identify transfer errors.
 * @note The MISO high-speed flag reports the active read timing and is not an
 * error condition.
 */
#define RADAR4_GSR0_FOU_ERROR                   0x01
#define RADAR4_GSR0_MISO_HS_READ                0x02
#define RADAR4_GSR0_SPI_BURST_ERROR             0x04
#define RADAR4_GSR0_CLOCK_ERROR                 0x08
#define RADAR4_GSR0_ERROR_MASK                  ( RADAR4_GSR0_FOU_ERROR | \
                                                  RADAR4_GSR0_SPI_BURST_ERROR | \
                                                  RADAR4_GSR0_CLOCK_ERROR )

/**
 * @brief Radar 4 Click SPI read timing settings.
 * @details These macros define normal and high-speed MISO read timing modes.
 */
#define RADAR4_SFCTL_NORMAL_SPI                 0x000000ul
#define RADAR4_SFCTL_MISO_HS_READ               0x010000ul

/**
 * @brief Radar 4 Click MAIN register commands.
 * @details These macros define frame-start, software-reset, state-machine
 * reset, and FIFO-reset commands.
 */
#define RADAR4_MAIN_FRAME_START                 0x000001ul
#define RADAR4_MAIN_SW_RESET                    0x000002ul
#define RADAR4_MAIN_FSM_RESET                   0x000004ul
#define RADAR4_MAIN_FIFO_RESET                  0x000008ul

/**
 * @brief Radar 4 Click chip identification settings.
 * @details These macros define identifier masks, bit position, and expected
 * digital and RF identifier values.
 */
#define RADAR4_CHIP_ID_RF_MASK                  0x0000FFul
#define RADAR4_CHIP_ID_DIGITAL_MASK             0xFFFF00ul
#define RADAR4_CHIP_ID_DIGITAL_POS              8
#define RADAR4_CHIP_ID_DIGITAL_EXPECTED         3
#define RADAR4_CHIP_ID_RF_EXPECTED              3

/**
 * @brief Radar 4 Click EEPROM settings.
 * @details These macros define all jumper-selectable I2C addresses, memory
 * organization, write-cycle timing, and write-protect states of the on-board
 * EEPROM.
 */
#define RADAR4_EEPROM_I2C_ADDRESS_0             0x50
#define RADAR4_EEPROM_I2C_ADDRESS_1             0x51
#define RADAR4_EEPROM_I2C_ADDRESS_2             0x52
#define RADAR4_EEPROM_I2C_ADDRESS_3             0x53
#define RADAR4_EEPROM_I2C_ADDRESS_4             0x54
#define RADAR4_EEPROM_I2C_ADDRESS_5             0x55
#define RADAR4_EEPROM_I2C_ADDRESS_6             0x56
#define RADAR4_EEPROM_I2C_ADDRESS_7             0x57
#define RADAR4_EEPROM_I2C_ADDRESS_DEFAULT       RADAR4_EEPROM_I2C_ADDRESS_0
#define RADAR4_EEPROM_MEMORY_SIZE               65536ul
#define RADAR4_EEPROM_PAGE_SIZE                 128
#define RADAR4_EEPROM_WORD_ADDRESS_SIZE         2
#define RADAR4_EEPROM_WRITE_CYCLE_MS            5
#define RADAR4_EEPROM_WRITE_PROTECT_DISABLED    0
#define RADAR4_EEPROM_WRITE_PROTECT_ENABLED     1

/**
 * @brief Radar 4 Click low-frame-rate macro-motion profile settings.
 * @details These macros define the register table length, frequency sweep,
 * sampling rate, frame dimensions, and timing of the built-in Infineon profile.
 */
#define RADAR4_PRESENCE_CFG_SIZE                38
#define RADAR4_PRESENCE_START_FREQ_KHZ          61020100ul
#define RADAR4_PRESENCE_END_FREQ_KHZ            61479904ul
#define RADAR4_PRESENCE_BANDWIDTH_KHZ           459804ul
#define RADAR4_PRESENCE_SAMPLE_RATE_HZ          2352941ul
#define RADAR4_PRESENCE_SAMPLES_PER_CHIRP       128
#define RADAR4_PRESENCE_CHIRPS_PER_FRAME        16
#define RADAR4_PRESENCE_FRAME_SAMPLES           ( RADAR4_PRESENCE_SAMPLES_PER_CHIRP * \
                                                  RADAR4_PRESENCE_CHIRPS_PER_FRAME )
#define RADAR4_PRESENCE_FRAME_RATE_HZ           10ul
#define RADAR4_PRESENCE_FRAME_PERIOD_MS         100

/**
 * @brief Data sample selection.
 * @details This macro sets data samples for SPI modules.
 * @note Available only on Microchip PIC family devices.
 * This macro will set data sampling for all SPI modules on MCU. 
 * Can be overwritten with @b radar4_init which will set
 * @b SET_SPI_DATA_SAMPLE_MIDDLE by default on the mapped mikrobus.
 */
#define RADAR4_SET_DATA_SAMPLE_EDGE             SET_SPI_DATA_SAMPLE_EDGE
#define RADAR4_SET_DATA_SAMPLE_MIDDLE           SET_SPI_DATA_SAMPLE_MIDDLE

/*! @} */ // radar4_set

/**
 * @defgroup radar4_map Radar 4 MikroBUS Map
 * @brief MikroBUS pin mapping of Radar 4 Click driver.
 */

/**
 * @addtogroup radar4_map
 * @{
 */

/**
 * @brief MikroBUS pin mapping.
 * @details Mapping pins of Radar 4 Click to the selected MikroBUS.
 */
#define RADAR4_MAP_MIKROBUS( cfg, mikrobus )    \
    cfg.scl  = MIKROBUS( mikrobus, MIKROBUS_SCL ); \
    cfg.sda  = MIKROBUS( mikrobus, MIKROBUS_SDA ); \
    cfg.miso = MIKROBUS( mikrobus, MIKROBUS_MISO ); \
    cfg.mosi = MIKROBUS( mikrobus, MIKROBUS_MOSI ); \
    cfg.sck  = MIKROBUS( mikrobus, MIKROBUS_SCK ); \
    cfg.cs   = MIKROBUS( mikrobus, MIKROBUS_CS ); \
    cfg.rst  = MIKROBUS( mikrobus, MIKROBUS_RST ); \
    cfg.wp   = MIKROBUS( mikrobus, MIKROBUS_PWM ); \
    cfg.irq  = MIKROBUS( mikrobus, MIKROBUS_INT )

/*! @} */ // radar4_map

/**
 * @brief Radar 4 Click context object.
 * @details Context object definition of Radar 4 Click driver.
 */
typedef struct
{
    digital_out_t rst;                          /**< Radar hardware reset pin. */
    digital_out_t wp;                           /**< EEPROM write-protect pin. */
    digital_in_t  irq;                          /**< Radar interrupt pin. */

    i2c_master_t i2c;                           /**< EEPROM I2C driver object. */
    spi_master_t spi;                           /**< SPI driver object. */
    uint8_t      slave_address;                 /**< EEPROM I2C slave address. */
    pin_name_t   chip_select;                   /**< SPI chip select pin descriptor. */

} radar4_t;

/**
 * @brief Radar 4 Click configuration object.
 * @details Configuration object definition of Radar 4 Click driver.
 */
typedef struct
{
    pin_name_t scl;                             /**< Clock pin descriptor for I2C driver. */
    pin_name_t sda;                             /**< Bidirectional data pin descriptor for I2C driver. */

    pin_name_t miso;                            /**< Master input - slave output pin descriptor for SPI driver. */
    pin_name_t mosi;                            /**< Master output - slave input pin descriptor for SPI driver. */
    pin_name_t sck;                             /**< Clock pin descriptor for SPI driver. */
    pin_name_t cs;                              /**< Chip select pin descriptor for SPI driver. */

    pin_name_t rst;                             /**< Radar hardware reset pin descriptor. */
    pin_name_t wp;                              /**< EEPROM write-protect pin descriptor. */
    pin_name_t irq;                             /**< Radar interrupt pin descriptor. */

    uint32_t                          i2c_speed;    /**< I2C serial speed. */
    uint8_t                           i2c_address;  /**< EEPROM I2C slave address. */
    uint32_t                          spi_speed;    /**< SPI serial speed. */
    spi_master_mode_t                 spi_mode;     /**< SPI master mode. */
    spi_master_chip_select_polarity_t cs_polarity;  /**< Chip select pin polarity. */

} radar4_cfg_t;

/**
 * @brief Radar 4 Click return value data.
 * @details Predefined enum values for driver return values.
 */
typedef enum
{
    RADAR4_OK = 0,
    RADAR4_ERROR = -1

} radar4_return_value_t;

/*!
 * @addtogroup radar4 Radar 4 Click Driver
 * @brief API for configuring and manipulating Radar 4 Click driver.
 * @{
 */

/**
 * @brief Radar 4 configuration object setup function.
 * @details This function initializes the Click configuration structure to
 * default values.
 * @param[out] cfg : Click configuration structure.
 * See #radar4_cfg_t object definition for detailed explanation.
 * @return None.
 * @note All used pins are set to the unconnected state.
 */
void radar4_cfg_setup ( radar4_cfg_t *cfg );

/**
 * @brief Radar 4 initialization function.
 * @details This function initializes all necessary pins and peripherals used
 * for this Click board.
 * @param[out] ctx : Click context object.
 * See #radar4_t object definition for detailed explanation.
 * @param[in] cfg : Click configuration structure.
 * See #radar4_cfg_t object definition for detailed explanation.
 * @return @li @c  0 - Success,
 *         @li @c -1 - Error.
 * See #err_t definition for detailed explanation.
 * @note None.
 */
err_t radar4_init ( radar4_t *ctx, radar4_cfg_t *cfg );

/**
 * @brief Radar 4 default configuration function.
 * @details This function protects the EEPROM, resets and verifies Radar 4
 * Click, applies the built-in presence profile, and starts frame generation.
 * @param[in] ctx : Click context object.
 * See #radar4_t object definition for detailed explanation.
 * @return @li @c  0 - Success,
 *         @li @c -1 - Error.
 * See #err_t definition for detailed explanation.
 * @note This function follows Infineon's sensor-xensiv-bgt60trxx initialization
 * flow before loading the built-in low-frame-rate macro-motion profile.
 */
err_t radar4_default_cfg ( radar4_t *ctx );

/**
 * @brief Radar 4 presence configuration function.
 * @details This function loads the built-in Infineon low-frame-rate
 * macro-motion profile.
 * @param[in] ctx : Click context object.
 * See #radar4_t object definition for detailed explanation.
 * @return @li @c  0 - Success,
 *         @li @c -1 - Error.
 * See #err_t definition for detailed explanation.
 * @note The profile is taken from Infineon code example CE241611,
 * `source/radar_low_framerate_config.h`, array `register_list_macro_only`,
 * generated by XENSIV BGT60TRXX register configurator SDK
 * v3.3.0+207.a6ebda979.
 */
err_t radar4_presence_cfg ( radar4_t *ctx );

/**
 * @brief Radar 4 write register function.
 * @details This function writes 24-bit data to the selected register.
 * @param[in] ctx : Click context object.
 * See #radar4_t object definition for detailed explanation.
 * @param[in] reg : Register address.
 * @param[in] data_in : Data to be written.
 * @return @li @c  0 - Success,
 *         @li @c -1 - Error.
 * See #err_t definition for detailed explanation.
 * @note None.
 */
err_t radar4_write_reg ( radar4_t *ctx, uint8_t reg, uint32_t data_in );

/**
 * @brief Radar 4 write registers function.
 * @details This function writes 24-bit data to sequential registers.
 * @param[in] ctx : Click context object.
 * See #radar4_t object definition for detailed explanation.
 * @param[in] reg : Start register address.
 * @param[in] data_in : Pointer to the input register data.
 * @param[in] len : Number of registers to be written.
 * @return @li @c  0 - Success,
 *         @li @c -1 - Error.
 * See #err_t definition for detailed explanation.
 * @note None.
 */
err_t radar4_write_regs ( radar4_t *ctx, uint8_t reg, uint32_t *data_in, uint8_t len );

/**
 * @brief Radar 4 read register function.
 * @details This function reads 24-bit data from the selected register.
 * @param[in] ctx : Click context object.
 * See #radar4_t object definition for detailed explanation.
 * @param[in] reg : Register address.
 * @param[out] data_out : Pointer to the output data.
 * @return @li @c  0 - Success,
 *         @li @c -1 - Error.
 * See #err_t definition for detailed explanation.
 * @note None.
 */
err_t radar4_read_reg ( radar4_t *ctx, uint8_t reg, uint32_t *data_out );

/**
 * @brief Radar 4 read registers function.
 * @details This function reads 24-bit data from sequential registers.
 * @param[in] ctx : Click context object.
 * See #radar4_t object definition for detailed explanation.
 * @param[in] reg : Start register address.
 * @param[out] data_out : Pointer to the output register data.
 * @param[in] len : Number of registers to be read.
 * @return @li @c  0 - Success,
 *         @li @c -1 - Error.
 * See #err_t definition for detailed explanation.
 * @note None.
 */
err_t radar4_read_regs ( radar4_t *ctx, uint8_t reg, uint32_t *data_out, uint8_t len );

/**
 * @brief Radar 4 apply configuration function.
 * @details This function writes the selected register configuration to
 * Radar 4 Click.
 * @param[in] ctx : Click context object.
 * See #radar4_t object definition for detailed explanation.
 * @param[in] config : Pointer to the encoded register configuration.
 * @param[in] len : Number of configuration entries.
 * @return @li @c  0 - Success,
 *         @li @c -1 - Error.
 * See #err_t definition for detailed explanation.
 * @note Each entry contains the register address in bits 31:25 and 24-bit data
 * in bits 23:0. This function does not reset or start frame generation.
 */
err_t radar4_apply_config ( radar4_t *ctx, uint32_t *config, uint8_t len );

/**
 * @brief Radar 4 frame start function.
 * @details This function starts frame generation with the applied measurement
 * profile.
 * @param[in] ctx : Click context object.
 * See #radar4_t object definition for detailed explanation.
 * @return @li @c  0 - Success,
 *         @li @c -1 - Error.
 * See #err_t definition for detailed explanation.
 * @note None.
 */
err_t radar4_start_frame ( radar4_t *ctx );

/**
 * @brief Radar 4 FIFO reset function.
 * @details This function resets the FIFO and implicitly resets the radar state
 * machine.
 * @param[in] ctx : Click context object.
 * See #radar4_t object definition for detailed explanation.
 * @return @li @c  0 - Success,
 *         @li @c -1 - Error.
 * See #err_t definition for detailed explanation.
 * @note None.
 */
err_t radar4_reset_fifo ( radar4_t *ctx );

/**
 * @brief Radar 4 FIFO read function.
 * @details This function reads and unpacks 12-bit ADC samples from the FIFO.
 * @param[in] ctx : Click context object.
 * See #radar4_t object definition for detailed explanation.
 * @param[out] data_out : Pointer to the output sample data.
 * @param[in] num_samples : Even number of samples to be read.
 * @return @li @c  0 - Success,
 *         @li @c -1 - Error.
 * See #err_t definition for detailed explanation.
 * @note The output buffer must hold @p num_samples 16-bit values.
 */
err_t radar4_read_fifo ( radar4_t *ctx, uint16_t *data_out, uint16_t num_samples );

/**
 * @brief Radar 4 chip identification function.
 * @details This function reads the Radar 4 Click digital and RF identifiers.
 * @param[in] ctx : Click context object.
 * See #radar4_t object definition for detailed explanation.
 * @param[out] digital_id : Pointer to the digital identifier.
 * @param[out] rf_id : Pointer to the RF identifier.
 * @return @li @c  0 - Success,
 *         @li @c -1 - Error.
 * See #err_t definition for detailed explanation.
 * @note None.
 */
err_t radar4_read_chip_id ( radar4_t *ctx, uint16_t *digital_id, uint8_t *rf_id );

/**
 * @brief Radar 4 hardware reset function.
 * @details This function generates the reset sequence required by Radar 4 Click.
 * @param[in] ctx : Click context object.
 * See #radar4_t object definition for detailed explanation.
 * @return None.
 * @note None.
 */
void radar4_hardware_reset ( radar4_t *ctx );

/**
 * @brief Radar 4 EEPROM write-protect function.
 * @details This function enables or disables the EEPROM write-protect input.
 * @param[in] ctx : Click context object.
 * See #radar4_t object definition for detailed explanation.
 * @param[in] state : Write-protect state.
 * See @b RADAR4_EEPROM_WRITE_PROTECT_ENABLED and
 * @b RADAR4_EEPROM_WRITE_PROTECT_DISABLED macros.
 * @return None.
 * @note None.
 */
void radar4_set_write_protect ( radar4_t *ctx, uint8_t state );

/**
 * @brief Radar 4 Click EEPROM address selection function.
 * @details This function selects the I2C address used to communicate with the
 * on-board EEPROM.
 * @param[in] ctx : Click context object.
 * See #radar4_t object definition for detailed explanation.
 * @param[in] slave_address : EEPROM I2C slave address.
 * See @b RADAR4_EEPROM_I2C_ADDRESS_0 through
 * @b RADAR4_EEPROM_I2C_ADDRESS_7 macros.
 * @return @li @c  0 - Success,
 *         @li @c -1 - Error.
 * See #err_t definition for detailed explanation.
 * @note The selected address must match the JP2, JP3, and JP4 settings.
 */
err_t radar4_set_eeprom_address ( radar4_t *ctx, uint8_t slave_address );

/**
 * @brief Radar 4 Click EEPROM write function.
 * @details This function writes data to the on-board EEPROM and splits the
 * transfer at page boundaries when necessary.
 * @param[in] ctx : Click context object.
 * See #radar4_t object definition for detailed explanation.
 * @param[in] memory_address : Start EEPROM memory address.
 * @param[in] data_in : Pointer to the input data.
 * @param[in] len : Number of bytes to be written.
 * @return @li @c  0 - Success,
 *         @li @c -1 - Error.
 * See #err_t definition for detailed explanation.
 * @note Disable write protection before calling this function.
 */
err_t radar4_eeprom_write ( radar4_t *ctx, uint16_t memory_address, uint8_t *data_in, uint16_t len );

/**
 * @brief Radar 4 Click EEPROM read function.
 * @details This function reads data from the on-board EEPROM starting at the
 * selected memory address.
 * @param[in] ctx : Click context object.
 * See #radar4_t object definition for detailed explanation.
 * @param[in] memory_address : Start EEPROM memory address.
 * @param[out] data_out : Pointer to the output data.
 * @param[in] len : Number of bytes to be read.
 * @return @li @c  0 - Success,
 *         @li @c -1 - Error.
 * See #err_t definition for detailed explanation.
 * @note None.
 */
err_t radar4_eeprom_read ( radar4_t *ctx, uint16_t memory_address, uint8_t *data_out, uint16_t len );

/**
 * @brief Radar 4 interrupt pin function.
 * @details This function returns the radar interrupt pin logic level.
 * @param[in] ctx : Click context object.
 * See #radar4_t object definition for detailed explanation.
 * @return Interrupt pin logic level.
 * @note None.
 */
uint8_t radar4_get_irq ( radar4_t *ctx );

#ifdef __cplusplus
}
#endif
#endif // RADAR4_H

/*! @} */ // radar4

// ------------------------------------------------------------------------ END
