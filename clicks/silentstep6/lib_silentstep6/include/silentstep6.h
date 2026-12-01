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
 * @file silentstep6.h
 * @brief This file contains API for Silent Step 6 Click Driver.
 */

#ifndef SILENTSTEP6_H
#define SILENTSTEP6_H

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
 * @addtogroup silentstep6 Silent Step 6 Click Driver
 * @brief API for configuring and manipulating Silent Step 6 Click driver.
 * @{
 */

/**
 * @defgroup silentstep6_reg Silent Step 6 Registers List
 * @brief List of registers of Silent Step 6 Click driver.
 */

/**
 * @addtogroup silentstep6_reg
 * @{
 */

/**
 * @brief Silent Step 6 MCP4152 registers.
 * @details SPI addresses of the current-setting potentiometer. The TMC2211
 * uses configuration pins and has no SPI register interface.
 */
#define SILENTSTEP6_REG_WIPER                           0x00
#define SILENTSTEP6_REG_TCON                            0x04
#define SILENTSTEP6_REG_STATUS                          0x05

/**
 * @brief Silent Step 6 PCA9538A registers.
 * @details I2C addresses of the configuration pin expander registers.
 */
#define SILENTSTEP6_EXP_REG_INPUT                       0x00
#define SILENTSTEP6_EXP_REG_OUTPUT                      0x01
#define SILENTSTEP6_EXP_REG_POLARITY                    0x02
#define SILENTSTEP6_EXP_REG_CONFIG                      0x03

/*! @} */ // silentstep6_reg

/**
 * @defgroup silentstep6_set Silent Step 6 Registers Settings
 * @brief Settings for registers of Silent Step 6 Click driver.
 */

/**
 * @addtogroup silentstep6_set
 * @{
 */

/**
 * @brief Silent Step 6 MCP4152 command settings.
 * @details Command fields for a 16-bit SPI transfer. CMDERR is high for a
 * valid command; the nine-bit register value includes the full-scale wiper.
 */
#define SILENTSTEP6_SPI_CMD_WRITE                       0x00
#define SILENTSTEP6_SPI_CMD_READ                        0x0C
#define SILENTSTEP6_SPI_ADDRESS_SHIFT                   4
#define SILENTSTEP6_SPI_CMD_VALID                       0x02
#define SILENTSTEP6_SPI_DATA_MASK                       0x01FF
#define SILENTSTEP6_TCON_DEFAULT                        0x0F

/**
 * @brief Silent Step 6 PCA9538A pin masks.
 * @details P0-P3 and P5 select driver settings, P6 controls the active-low
 * bridge enable, and P7 controls active-low sleep. P4 is not connected.
 */
#define SILENTSTEP6_EXP_PIN_CFG0                        0x01
#define SILENTSTEP6_EXP_PIN_CFG1                        0x02
#define SILENTSTEP6_EXP_PIN_CFG2                        0x04
#define SILENTSTEP6_EXP_PIN_CFG3                        0x08
#define SILENTSTEP6_EXP_PIN_CFG5                        0x20
#define SILENTSTEP6_EXP_PIN_DRV_EN                      0x40
#define SILENTSTEP6_EXP_PIN_SLEEP                       0x80
#define SILENTSTEP6_EXP_CFG_MASK                        0x2F
#define SILENTSTEP6_DRV_EN_SHIFT                        6
#define SILENTSTEP6_SLEEP_SHIFT                         7

/**
 * @brief Silent Step 6 PCA9538A default settings.
 * @details Leave unused P4 as an input. Preload 1/8 microstepping, the lowest
 * current range, and StealthChop2 with the bridge disabled and the IC asleep.
 */
#define SILENTSTEP6_EXP_DEFAULT_CONFIG                  0x10
#define SILENTSTEP6_EXP_DEFAULT_OUTPUT                  0x60

/**
 * @brief Silent Step 6 microstep resolution settings.
 * @details CFG1:CFG0 select the number of STEP pulses per full motor step.
 * These values are pin encodings, not the number of pulses.
 */
#define SILENTSTEP6_MRES_8                              0
#define SILENTSTEP6_MRES_16                             1
#define SILENTSTEP6_MRES_32                             2
#define SILENTSTEP6_MRES_64                             3
#define SILENTSTEP6_MRES_MASK                           0x03

/**
 * @brief Silent Step 6 run current range settings.
 * @details CFG3:CFG2 select nominal peak ranges at a 12 kohm reference.
 * Actual RMS coil current also depends on the wiper and CFG4 jumper.
 * These values are range encodings, not current values in amperes.
 */
#define SILENTSTEP6_IRUN_1A                             0
#define SILENTSTEP6_IRUN_2A                             1
#define SILENTSTEP6_IRUN_3A                             2
#define SILENTSTEP6_IRUN_MASK                           0x0C
#define SILENTSTEP6_IRUN_SHIFT                          2

/**
 * @brief Silent Step 6 default run current setting.
 * @details The 1 A range and default wiper give approximately 0.25-0.33 A RMS,
 * depending on the CFG4 jumper. The range name is not the actual coil current.
 */
#define SILENTSTEP6_IRUN_DEFAULT                        SILENTSTEP6_IRUN_1A

/**
 * @brief Silent Step 6 chopper mode settings.
 * @details CFG5 selects SpreadCycle or quiet StealthChop2 operation.
 */
#define SILENTSTEP6_CHOPPER_SPREADCYCLE                 0
#define SILENTSTEP6_CHOPPER_STEALTHCHOP                 1
#define SILENTSTEP6_CHOPPER_SHIFT                       5

/**
 * @brief Silent Step 6 current-setting wiper limits.
 * @details The 50 kohm MCP4152 has 257 positions. Increasing the wiper value
 * increases the reference resistance and reduces motor current. The default
 * gives approximately 24.5 kohm including the fixed 12 kohm series resistor.
 */
#define SILENTSTEP6_WIPER_MAX                           256
#define SILENTSTEP6_WIPER_DEFAULT                       64

/**
 * @brief Silent Step 6 direction settings.
 * @details Direction pin states. Physical rotation depends on motor wiring.
 */
#define SILENTSTEP6_DIR_CW                              0
#define SILENTSTEP6_DIR_CCW                             1

/**
 * @brief Silent Step 6 pin logic states.
 * @details Logic levels used by the pin access functions.
 */
#define SILENTSTEP6_PIN_STATE_LOW                       0
#define SILENTSTEP6_PIN_STATE_HIGH                      1

/**
 * @brief Silent Step 6 motor speed settings.
 * @details Nominal STEP rates are 100, 200, 500, 1000, and 2000 pulses per second.
 * Each STEP period includes a high and a low delay. Software overhead lowers
 * these rates slightly. Rotation speed also depends on the microstep resolution
 * and the motor's full-step angle.
 */
#define SILENTSTEP6_SPEED_VERY_SLOW                     0
#define SILENTSTEP6_SPEED_SLOW                          1
#define SILENTSTEP6_SPEED_MEDIUM                        2
#define SILENTSTEP6_SPEED_FAST                          3
#define SILENTSTEP6_SPEED_VERY_FAST                     4

/**
 * @brief Silent Step 6 device address setting.
 * @details Seven-bit PCA9538A addresses selected by the A1 and A0 jumpers.
 */
#define SILENTSTEP6_DEVICE_ADDRESS_A1A0_00              0x70
#define SILENTSTEP6_DEVICE_ADDRESS_A1A0_01              0x71
#define SILENTSTEP6_DEVICE_ADDRESS_A1A0_10              0x72
#define SILENTSTEP6_DEVICE_ADDRESS_A1A0_11              0x73

/**
 * @brief Data sample selection.
 * @details This macro sets data samples for SPI modules.
 * @note Available only on Microchip PIC family devices.
 * This macro will set data sampling for all SPI modules on MCU. 
 * Can be overwritten with @b silentstep6_init which will set
 * @b SET_SPI_DATA_SAMPLE_MIDDLE by default on the mapped mikrobus.
 */
#define SILENTSTEP6_SET_DATA_SAMPLE_EDGE                SET_SPI_DATA_SAMPLE_EDGE
#define SILENTSTEP6_SET_DATA_SAMPLE_MIDDLE              SET_SPI_DATA_SAMPLE_MIDDLE

/*! @} */ // silentstep6_set

/**
 * @defgroup silentstep6_map Silent Step 6 MikroBUS Map
 * @brief MikroBUS pin mapping of Silent Step 6 Click driver.
 */

/**
 * @addtogroup silentstep6_map
 * @{
 */

/**
 * @brief MikroBUS pin mapping.
 * @details Mapping pins of Silent Step 6 Click to the selected MikroBUS.
 */
#define SILENTSTEP6_MAP_MIKROBUS( cfg, mikrobus ) \
    cfg.scl  = MIKROBUS( mikrobus, MIKROBUS_SCL ); \
    cfg.sda  = MIKROBUS( mikrobus, MIKROBUS_SDA ); \
    cfg.miso = MIKROBUS( mikrobus, MIKROBUS_MISO ); \
    cfg.mosi = MIKROBUS( mikrobus, MIKROBUS_MOSI ); \
    cfg.sck  = MIKROBUS( mikrobus, MIKROBUS_SCK ); \
    cfg.cs   = MIKROBUS( mikrobus, MIKROBUS_CS ); \
    cfg.dir  = MIKROBUS( mikrobus, MIKROBUS_AN ); \
    cfg.rst  = MIKROBUS( mikrobus, MIKROBUS_RST ); \
    cfg.step = MIKROBUS( mikrobus, MIKROBUS_PWM ); \
    cfg.int_pin = MIKROBUS( mikrobus, MIKROBUS_INT )

/*! @} */ // silentstep6_map
/*! @} */ // silentstep6

/**
 * @brief Silent Step 6 Click context object.
 * @details Context object definition of Silent Step 6 Click driver.
 */
typedef struct 
{
    digital_out_t dir;          /**< TMC2211 rotation direction. */
    digital_out_t rst;          /**< Active-low expander reset. */
    digital_out_t step;         /**< TMC2211 rising-edge step input. */

    digital_in_t int_pin;       /**< Active-low expander interrupt, not the motor error signal. */

    i2c_master_t i2c;           /**< I2C driver object. */
    spi_master_t spi;           /**< SPI driver object. */

    uint8_t      slave_address; /**< Device slave address (used for I2C driver). */
    pin_name_t   chip_select;   /**< Chip select pin descriptor (used for SPI driver). */

} silentstep6_t;

/**
 * @brief Silent Step 6 Click configuration object.
 * @details Configuration object definition of Silent Step 6 Click driver.
 */
typedef struct
{
    pin_name_t scl;             /**< Clock pin descriptor for I2C driver. */
    pin_name_t sda;             /**< Bidirectional data pin descriptor for I2C driver. */
    pin_name_t miso;            /**< Master input - slave output pin descriptor for SPI driver. */
    pin_name_t mosi;            /**< Master output - slave input pin descriptor for SPI driver. */
    pin_name_t sck;             /**< Clock pin descriptor for SPI driver. */
    pin_name_t cs;              /**< Chip select pin descriptor for SPI driver. */
    pin_name_t dir;             /**< Direction pin descriptor. */
    pin_name_t rst;             /**< Expander reset pin descriptor. */
    pin_name_t step;            /**< Step pin descriptor. */
    pin_name_t int_pin;         /**< Expander interrupt pin descriptor. */

    uint32_t   i2c_speed;       /**< I2C serial speed. */
    uint8_t    i2c_address;     /**< I2C slave address. */

    uint32_t                          spi_speed;    /**< SPI serial speed. */
    spi_master_mode_t                 spi_mode;     /**< SPI master mode. */
    spi_master_chip_select_polarity_t cs_polarity;  /**< Chip select pin polarity. */

} silentstep6_cfg_t;

/**
 * @brief Silent Step 6 Click return value data.
 * @details Predefined enum values for driver return values.
 */
typedef enum
{
    SILENTSTEP6_OK = 0,
    SILENTSTEP6_ERROR = -1

} silentstep6_return_value_t;

/*!
 * @addtogroup silentstep6 Silent Step 6 Click Driver
 * @brief API for configuring and manipulating Silent Step 6 Click driver.
 * @{
 */

/**
 * @brief Silent Step 6 configuration object setup function.
 * @details This function initializes Click configuration structure to initial
 * values.
 * @param[out] cfg : Click configuration structure.
 * See #silentstep6_cfg_t object definition for detailed explanation.
 * @return Nothing.
 * @note All used pins are set to the unconnected state. The default I2C
 * address is 0x73 (A1/A0 both high); SPI uses mode 0 at 1 MHz.
 */
void silentstep6_cfg_setup ( silentstep6_cfg_t *cfg );

/**
 * @brief Silent Step 6 initialization function.
 * @details This function initializes all necessary pins and peripherals used
 * for this Click board.
 * @param[out] ctx : Click context object.
 * See #silentstep6_t object definition for detailed explanation.
 * @param[in] cfg : Click configuration structure.
 * See #silentstep6_cfg_t object definition for detailed explanation.
 * @return @li @c  0 - Success,
 *         @li @c -1 - Error.
 * See #err_t definition for detailed explanation.
 * @note Match the I2C address to the board jumpers. Call
 * silentstep6_default_cfg after initialization and before driving the motor.
 */
err_t silentstep6_init ( silentstep6_t *ctx, silentstep6_cfg_t *cfg );

/**
 * @brief Silent Step 6 default configuration function.
 * @details This function configures the expander and current-setting potentiometer,
 * selects 1/8 microstepping and StealthChop2, and wakes the TMC2211 with its
 * bridge disabled.
 * @param[in] ctx : Click context object.
 * See #silentstep6_t object definition for detailed explanation.
 * @return @li @c  0 - Success,
 *         @li @c -1 - Error.
 * See #err_t definition for detailed explanation.
 * @note The default uses SILENTSTEP6_IRUN_DEFAULT and wiper value 64. Match the
 * current range, wiper, and board jumpers to the motor before enabling it.
 * RST must remain high for SPI access. P4 is unused and remains an input.
 */
err_t silentstep6_default_cfg ( silentstep6_t *ctx );

/**
 * @brief Silent Step 6 register writing function.
 * @details This function writes a volatile MCP4152 register using SPI.
 * @param[in] ctx : Click context object.
 * See #silentstep6_t object definition for detailed explanation.
 * @param[in] reg : Register address (WIPER or TCON).
 * @param[in] data_in : Wiper value (0-256) or terminal control byte (0-255).
 * @return @li @c  0 - Success,
 *         @li @c -1 - Error.
 * See #err_t definition for detailed explanation.
 * @note These are potentiometer registers, not TMC2211 registers. Disable the
 * motor before changing its reference current or terminal connections.
 */
err_t silentstep6_write_reg ( silentstep6_t *ctx, uint8_t reg, uint16_t data_in );

/**
 * @brief Silent Step 6 register reading function.
 * @details This function reads a nine-bit MCP4152 register using SPI.
 * @param[in] ctx : Click context object.
 * See #silentstep6_t object definition for detailed explanation.
 * @param[in] reg : Register address (WIPER, TCON, or STATUS).
 * @param[out] data_out : Register value, updated only on success.
 * @return @li @c  0 - Success,
 *         @li @c -1 - Error.
 * See #err_t definition for detailed explanation.
 * @note The command and response share one 16-clock transaction to preserve
 * the ninth data bit. RST must be high during SPI communication.
 */
err_t silentstep6_read_reg ( silentstep6_t *ctx, uint8_t reg, uint16_t *data_out );

/**
 * @brief Silent Step 6 expander register writing function.
 * @details This function writes one PCA9538A output, polarity, or configuration
 * register using I2C.
 * @param[in] ctx : Click context object.
 * See #silentstep6_t object definition for detailed explanation.
 * @param[in] reg : Expander register address.
 * @param[in] data_in : Register value to be written.
 * @return @li @c  0 - Success,
 *         @li @c -1 - Error.
 * See #err_t definition for detailed explanation.
 * @note This is a raw register operation. Preserve unrelated output bits and
 * keep the motor disabled while changing driver settings.
 */
err_t silentstep6_write_exp_reg ( silentstep6_t *ctx, uint8_t reg, uint8_t data_in );

/**
 * @brief Silent Step 6 expander register reading function.
 * @details This function reads one PCA9538A register using I2C.
 * @param[in] ctx : Click context object.
 * See #silentstep6_t object definition for detailed explanation.
 * @param[in] reg : Expander register address.
 * @param[out] data_out : Register value destination.
 * @return @li @c  0 - Success,
 *         @li @c -1 - Error.
 * See #err_t definition for detailed explanation.
 * @note Reading the input register acknowledges the expander interrupt.
 * The TMC2211 ERROR signal is not connected to this expander.
 */
err_t silentstep6_read_exp_reg ( silentstep6_t *ctx, uint8_t reg, uint8_t *data_out );

/**
 * @brief Silent Step 6 sleep pin reading function.
 * @details This function reads the programmed SLEEPN output state from the expander.
 * @param[in] ctx : Click context object.
 * See #silentstep6_t object definition for detailed explanation.
 * @param[out] state : Pin state (0 - sleep, 1 - awake).
 * @return @li @c  0 - Success,
 *         @li @c -1 - Error.
 * See #err_t definition for detailed explanation.
 * @note This reads the output latch, not a motor-ready indication.
 */
err_t silentstep6_get_sleep_pin ( silentstep6_t *ctx, uint8_t *state );

/**
 * @brief Silent Step 6 sleep pin setting function.
 * @details This function disables the motor bridge and changes the SLEEPN state.
 * @param[in] ctx : Click context object.
 * See #silentstep6_t object definition for detailed explanation.
 * @param[in] state : Pin state (0 - sleep, 1 - awake).
 * @return @li @c  0 - Success,
 *         @li @c -1 - Error.
 * See #err_t definition for detailed explanation.
 * @note Sleep resets the internal sequencer. The function waits 1 ms when
 * asserting sleep and 10 ms after wake-up; the bridge remains disabled.
 * Stop the motor before putting it to sleep.
 */
err_t silentstep6_set_sleep_pin ( silentstep6_t *ctx, uint8_t state );

/**
 * @brief Silent Step 6 driver enable pin reading function.
 * @details This function reads the programmed DRV_ENN output state from the expander.
 * @param[in] ctx : Click context object.
 * See #silentstep6_t object definition for detailed explanation.
 * @param[out] state : Pin state (0 - enabled, 1 - disabled).
 * @return @li @c  0 - Success,
 *         @li @c -1 - Error.
 * See #err_t definition for detailed explanation.
 * @note This reads the output latch and does not report motor faults.
 */
err_t silentstep6_get_drv_en_pin ( silentstep6_t *ctx, uint8_t *state );

/**
 * @brief Silent Step 6 driver enable pin setting function.
 * @details This function sets the active-low DRV_ENN output on the expander.
 * @param[in] ctx : Click context object.
 * See #silentstep6_t object definition for detailed explanation.
 * @param[in] state : Pin state (0 - enabled, 1 - disabled).
 * @return @li @c  0 - Success,
 *         @li @c -1 - Error.
 * See #err_t definition for detailed explanation.
 * @note This raw pin setter does not wait for StealthChop2 settling. Use
 * silentstep6_enable_device before starting STEP pulses.
 */
err_t silentstep6_set_drv_en_pin ( silentstep6_t *ctx, uint8_t state );

/**
 * @brief Silent Step 6 device enabling function.
 * @details This function enables an awake motor driver and waits for initial
 * current regulation.
 * @param[in] ctx : Click context object.
 * See #silentstep6_t object definition for detailed explanation.
 * @return @li @c  0 - Success,
 *         @li @c -1 - Error.
 * See #err_t definition for detailed explanation.
 * @note The motor is energized without STEP pulses for 100 ms. Configuration
 * and motor supply must be ready before calling this function.
 */
err_t silentstep6_enable_device ( silentstep6_t *ctx );

/**
 * @brief Silent Step 6 device disabling function.
 * @details This function disables the motor bridge by setting DRV_ENN high.
 * @param[in] ctx : Click context object.
 * See #silentstep6_t object definition for detailed explanation.
 * @return @li @c  0 - Success,
 *         @li @c -1 - Error.
 * See #err_t definition for detailed explanation.
 * @note The motor loses holding torque. Stop STEP pulses and allow the motor
 * to stop before disabling it; no deceleration is performed.
 */
err_t silentstep6_disable_device ( silentstep6_t *ctx );

/**
 * @brief Silent Step 6 direction setting function.
 * @details This function sets the direction pin and allows its setup time to elapse.
 * @param[in] ctx : Click context object.
 * See #silentstep6_t object definition for detailed explanation.
 * @param[in] dir : Direction (SILENTSTEP6_DIR_CW or SILENTSTEP6_DIR_CCW).
 * @return Nothing.
 * @note Physical rotation depends on motor wiring. Change direction only
 * between movements; this function does not stop STEP generation.
 */
void silentstep6_set_direction ( silentstep6_t *ctx, uint8_t dir );

/**
 * @brief Silent Step 6 direction switching function.
 * @details This function toggles the direction pin and allows its setup time to elapse.
 * @param[in] ctx : Click context object.
 * See #silentstep6_t object definition for detailed explanation.
 * @return Nothing.
 * @note Call between movements, with no concurrent STEP generation.
 */
void silentstep6_switch_direction ( silentstep6_t *ctx );

/**
 * @brief Silent Step 6 expander reset function.
 * @details This function stops STEP pulses and resets the PCA9538A using the RST pin.
 * @param[in] ctx : Click context object.
 * See #silentstep6_t object definition for detailed explanation.
 * @return Nothing.
 * @note All expander pins return to inputs, releasing DRV_ENN to its internal
 * pullup. Call silentstep6_default_cfg before using the driver again.
 */
void silentstep6_reset_exp ( silentstep6_t *ctx );

/**
 * @brief Silent Step 6 reset pin setting function.
 * @details This function sets the expander reset pin.
 * @param[in] ctx : Click context object.
 * See #silentstep6_t object definition for detailed explanation.
 * @param[in] state : Pin state (0 - reset, 1 - normal operation).
 * @return Nothing.
 * @note Keep RST high during SPI communication with the MCP4152.
 * Driving RST low resets the expander.
 */
void silentstep6_set_rst_pin ( silentstep6_t *ctx, uint8_t state );

/**
 * @brief Silent Step 6 interrupt pin reading function.
 * @details This function reads the PCA9538A interrupt pin.
 * @param[in] ctx : Click context object.
 * See #silentstep6_t object definition for detailed explanation.
 * @return Pin state (0 - interrupt active, 1 - inactive).
 * @note The interrupt is active low. It is not the TMC2211 ERROR signal,
 * which is connected only to the board error indicator.
 */
uint8_t silentstep6_get_int_pin ( silentstep6_t *ctx );

/**
 * @brief Silent Step 6 step pin setting function.
 * @details This function sets the STEP output pin.
 * @param[in] ctx : Click context object.
 * See #silentstep6_t object definition for detailed explanation.
 * @param[in] state : Pin state (0 - low, 1 - high).
 * @return Nothing.
 * @note Each rising edge commands one microstep. When generating pulses
 * manually, observe the TMC2211 STEP/DIR setup, hold, and pulse widths.
 */
void silentstep6_set_step_pin ( silentstep6_t *ctx, uint8_t state );

/**
 * @brief Silent Step 6 microstep resolution setting function.
 * @details This function selects the number of microsteps per full motor step.
 * @param[in] ctx : Click context object.
 * See #silentstep6_t object definition for detailed explanation.
 * @param[in] mres : SILENTSTEP6_MRES_8, _16, _32, or _64 setting.
 * @return @li @c  0 - Success,
 *         @li @c -1 - Error.
 * See #err_t definition for detailed explanation.
 * @note The bridge must be disabled. The value is a pin encoding, not a
 * literal step count. Other resolutions are not supported by the TMC2211.
 */
err_t silentstep6_set_step_res ( silentstep6_t *ctx, uint8_t mres );

/**
 * @brief Silent Step 6 run current setting function.
 * @details This function selects the TMC2211 current range using CFG3 and CFG2.
 * @param[in] ctx : Click context object.
 * See #silentstep6_t object definition for detailed explanation.
 * @param[in] irun : SILENTSTEP6_IRUN_1A, _2A, or _3A range setting.
 * @return @li @c  0 - Success,
 *         @li @c -1 - Error.
 * See #err_t definition for detailed explanation.
 * @note Set the current range during sleep, then wake the driver so the
 * configuration is read before enabling the bridge. These are nominal peak
 * ranges at 12 kohm, not the resulting RMS current. Wiper resistance and
 * the CFG4 jumper also scale current. Hold-current reduction uses CFG6/CFG7 jumpers.
 */
err_t silentstep6_set_run_current ( silentstep6_t *ctx, uint8_t irun );

/**
 * @brief Silent Step 6 chopper mode setting function.
 * @details This function selects SpreadCycle or StealthChop2 through CFG5.
 * @param[in] ctx : Click context object.
 * See #silentstep6_t object definition for detailed explanation.
 * @param[in] mode : SILENTSTEP6_CHOPPER_SPREADCYCLE or _STEALTHCHOP.
 * @return @li @c  0 - Success,
 *         @li @c -1 - Error.
 * See #err_t definition for detailed explanation.
 * @note The bridge must be disabled. silentstep6_enable_device supplies the
 * stationary settling interval before the next movement.
 */
err_t silentstep6_set_chopper_mode ( silentstep6_t *ctx, uint8_t mode );

/**
 * @brief Silent Step 6 wiper setting function.
 * @details This function writes and verifies the MCP4152 wiper position.
 * @param[in] ctx : Click context object.
 * See #silentstep6_t object definition for detailed explanation.
 * @param[in] wiper : Wiper position (0-256); a higher value reduces current.
 * @return @li @c  0 - Success,
 *         @li @c -1 - Error.
 * See #err_t definition for detailed explanation.
 * @note The bridge must be disabled. Nominal reference resistance is
 * 12 kohm + 50 kohm * wiper / 256, plus wiper resistance. Select a value
 * within the TMC2211 12-60 kohm range, accounting for resistor tolerance;
 * the potentiometer's full range extends beyond this limit.
 */
err_t silentstep6_set_wiper ( silentstep6_t *ctx, uint16_t wiper );

/**
 * @brief Silent Step 6 wiper reading function.
 * @details This function reads the MCP4152 wiper position.
 * @param[in] ctx : Click context object.
 * See #silentstep6_t object definition for detailed explanation.
 * @param[out] wiper : Wiper position (0-256), updated only on success.
 * @return @li @c  0 - Success,
 *         @li @c -1 - Error.
 * See #err_t definition for detailed explanation.
 * @note The returned position is not a measured motor current.
 */
err_t silentstep6_get_wiper ( silentstep6_t *ctx, uint16_t *wiper );

/**
 * @brief Silent Step 6 motor driving function.
 * @details This function enables the motor, generates the requested STEP pulses,
 * and disables the bridge after the movement.
 * @param[in] ctx : Click context object.
 * See #silentstep6_t object definition for detailed explanation.
 * @param[in] steps : Nonzero number of microstep pulses to generate.
 * @param[in] speed : SILENTSTEP6_SPEED_VERY_SLOW through _VERY_FAST.
 * @return @li @c  0 - Success,
 *         @li @c -1 - Error.
 * See #err_t definition for detailed explanation.
 * @note This is blocking, constant-speed motion without acceleration or
 * position feedback. The speed is a pulse rate, not RPM. It includes a
 * 100 ms settling interval before motion and releases holding torque at
 * the end. A failed disable resets the expander; reconfigure before reuse.
 */
err_t silentstep6_drive_motor ( silentstep6_t *ctx, uint32_t steps, uint8_t speed );

#ifdef __cplusplus
}
#endif
#endif // SILENTSTEP6_H

/*! @} */ // silentstep6

// ------------------------------------------------------------------------ END
