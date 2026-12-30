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
 * @file optoencoder7.h
 * @brief This file contains API for Opto Encoder 7 Click Driver.
 */

#ifndef OPTOENCODER7_H
#define OPTOENCODER7_H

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
#include "drv_analog_in.h"
#include "drv_i2c_master.h"

/*!
 * @addtogroup optoencoder7 Opto Encoder 7 Click Driver
 * @brief API for configuring and manipulating Opto Encoder 7 Click driver.
 * @{
 */

/**
 * @defgroup optoencoder7_set Opto Encoder 7 Settings
 * @brief Settings of Opto Encoder 7 Click driver.
 */

/**
 * @addtogroup optoencoder7_set
 * @{
 */

/**
 * @brief Opto Encoder 7 ADC setting.
 * @details MCP3221 conversion format and reference voltage settings.
 * The external ADC uses its supply voltage, selected by JP1, as its reference.
 */
#define OPTOENCODER7_ADC_RESOLUTION     0x0FFF
#define OPTOENCODER7_ADC_COUNTS         4096
#define OPTOENCODER7_ADC_DATA_BYTES     2
#define OPTOENCODER7_ADC_MSB_SHIFT      8
#define OPTOENCODER7_ADC_UNUSED_MASK    0xF0
#define OPTOENCODER7_VREF_3V3           3.3f
#define OPTOENCODER7_VREF_5V            5.0f
#define OPTOENCODER7_VREF_MAX           5.5f
#define OPTOENCODER7_VREF               OPTOENCODER7_VREF_3V3

/**
 * @brief Opto Encoder 7 device address setting.
 * @details Fixed 7-bit I2C address of the on-board MCP3221A5 ADC.
 */
#define OPTOENCODER7_DEVICE_ADDRESS     0x4D

/*! @} */ // optoencoder7_set

/**
 * @defgroup optoencoder7_map Opto Encoder 7 MikroBUS Map
 * @brief MikroBUS pin mapping of Opto Encoder 7 Click driver.
 */

/**
 * @addtogroup optoencoder7_map
 * @{
 */

/**
 * @brief MikroBUS pin mapping.
 * @details Mapping pins of Opto Encoder 7 Click to the selected MikroBUS.
 */
#define OPTOENCODER7_MAP_MIKROBUS( cfg, mikrobus ) \
    cfg.an  = MIKROBUS( mikrobus, MIKROBUS_AN ); \
    cfg.scl = MIKROBUS( mikrobus, MIKROBUS_SCL ); \
    cfg.sda = MIKROBUS( mikrobus, MIKROBUS_SDA ); \
    cfg.pwm = MIKROBUS( mikrobus, MIKROBUS_PWM )

/*! @} */ // optoencoder7_map
/*! @} */ // optoencoder7

/**
 * @brief Opto Encoder 7 Click driver selector.
 * @details Selects the MCU ADC or the on-board MCP3221. Match this setting to JP2.
 */
typedef enum
{
    OPTOENCODER7_DRV_SEL_ADC,               /**< MCU ADC through AN; JP2 in AN position. */
    OPTOENCODER7_DRV_SEL_I2C                /**< MCP3221 through I2C; JP2 in I2C position. */

} optoencoder7_drv_t;

/**
 * @brief Opto Encoder 7 Click context object.
 * @details Context object definition of Opto Encoder 7 Click driver.
 */
typedef struct
{
    digital_out_t pwm;                      /**< VCSEL emitter enable pin (active high). */

    analog_in_t  adc;                       /**< ADC module object. */
    i2c_master_t i2c;                       /**< I2C driver object. */

    uint8_t      slave_address;             /**< Device slave address (used for I2C driver). */
    float        vref;                      /**< Selected ADC reference voltage in volts. */
    optoencoder7_drv_t drv_sel;             /**< Master driver interface selector. */

} optoencoder7_t;

/**
 * @brief Opto Encoder 7 Click configuration object.
 * @details Configuration object definition of Opto Encoder 7 Click driver.
 */
typedef struct
{
    pin_name_t an;                          /**< Analog pin descriptor. */
    pin_name_t scl;                         /**< Clock pin descriptor for I2C driver. */
    pin_name_t sda;                         /**< Bidirectional data pin descriptor for I2C driver. */
    pin_name_t pwm;                         /**< VCSEL emitter enable pin descriptor. */

    analog_in_resolution_t resolution;      /**< MCU ADC resolution; MCP3221 is fixed at 12 bits. */
    float                  vref;            /**< JP1 supply in I2C mode or MCU ADC reference in ADC mode. */
    
    uint32_t               i2c_speed;       /**< I2C serial speed. */
    uint8_t                i2c_address;     /**< I2C slave address. */
    
    optoencoder7_drv_t drv_sel;             /**< Master driver interface selector. */

} optoencoder7_cfg_t;

/**
 * @brief Opto Encoder 7 Click return value data.
 * @details Predefined enum values for driver return values.
 */
typedef enum
{
    OPTOENCODER7_OK = 0,
    OPTOENCODER7_ERROR = -1

} optoencoder7_return_value_t;

/*!
 * @addtogroup optoencoder7 Opto Encoder 7 Click Driver
 * @brief API for configuring and manipulating Opto Encoder 7 Click driver.
 * @{
 */

/**
 * @brief Opto Encoder 7 configuration object setup function.
 * @details This function initializes Click configuration structure to initial
 * values.
 * @param[out] cfg : Click configuration structure.
 * See #optoencoder7_cfg_t object definition for detailed explanation.
 * @return Nothing.
 * @note The all used pins will be set to unconnected state.
 */
void optoencoder7_cfg_setup ( optoencoder7_cfg_t *cfg );

/**
 * @brief Opto Encoder 7 driver interface setup function.
 * @details This function sets a serial driver interface which will be used
 * further in the Click driver.
 * @param[out] cfg : Click configuration structure.
 * See #optoencoder7_cfg_t object definition for detailed explanation.
 * @param[in] drv_sel : Driver interface selection.
 * See #optoencoder7_drv_t object definition for detailed explanation.
 * @return Nothing.
 * @note This driver selection should be called before init function to configure
 * the driver to work with the serial interface which is consistent with the
 * real state of the hardware. If this function is not called, the default
 * driver interface will be set.
 */
void optoencoder7_drv_interface_sel ( optoencoder7_cfg_t *cfg, optoencoder7_drv_t drv_sel );

/**
 * @brief Opto Encoder 7 initialization function.
 * @details This function initializes all necessary pins and peripherals used
 * for this Click board.
 * @param[out] ctx : Click context object.
 * See #optoencoder7_t object definition for detailed explanation.
 * @param[in] cfg : Click configuration structure.
 * See #optoencoder7_cfg_t object definition for detailed explanation.
 * @return @li @c  0 - Success,
 *         @li @c -1 - Error.
 * See #err_t definition for detailed explanation.
 * @note None.
 */
err_t optoencoder7_init ( optoencoder7_t *ctx, optoencoder7_cfg_t *cfg );

/**
 * @brief Opto Encoder 7 default configuration function.
 * @details This function disables the emitter and verifies communication by
 * reading one ADC conversion.
 * @param[in] ctx : Click context object.
 * See #optoencoder7_t object definition for detailed explanation.
 * @return @li @c  0 - Success,
 *         @li @c -1 - Error.
 * See #err_t definition for detailed explanation.
 * @note The MCP3221 has no configuration or device ID registers. A successful
 * ADC read does not verify the optical path or jumper positions. The emitter
 * remains disabled after configuration.
 */
err_t optoencoder7_default_cfg ( optoencoder7_t *ctx );

/**
 * @brief Opto Encoder 7 enable emitter function.
 * @details This function enables the VCSEL emitter by setting PWM high.
 * @param[in] ctx : Click context object.
 * See #optoencoder7_t object definition for detailed explanation.
 * @return Nothing.
 * @note The emitter is continuously enabled; no PWM waveform is generated.
 */
void optoencoder7_enable_emitter ( optoencoder7_t *ctx );

/**
 * @brief Opto Encoder 7 disable emitter function.
 * @details This function disables the VCSEL emitter by setting PWM low.
 * @param[in] ctx : Click context object.
 * See #optoencoder7_t object definition for detailed explanation.
 * @return Nothing.
 * @note The detector can still respond to ambient light with the emitter off.
 */
void optoencoder7_disable_emitter ( optoencoder7_t *ctx );

/**
 * @brief Opto Encoder 7 read raw ADC value function.
 * @details This function reads raw ADC value.
 * @param[in] ctx : Click context object.
 * See #optoencoder7_t object definition for detailed explanation.
 * @param[out] raw_adc : Output ADC result.
 * @return @li @c  0 - Success,
 *         @li @c -1 - Error.
 * See #err_t definition for detailed explanation.
 * @note None.
 */
err_t optoencoder7_read_raw_adc ( optoencoder7_t *ctx, uint16_t *raw_adc );

/**
 * @brief Opto Encoder 7 read voltage level function.
 * @details This function reads raw ADC value and converts it to proportional voltage level.
 * @param[in] ctx : Click context object.
 * See #optoencoder7_t object definition for detailed explanation.
 * @param[out] voltage : Output voltage level [V].
 * @return @li @c  0 - Success,
 *         @li @c -1 - Error.
 * See #err_t definition for detailed explanation.
 * @note The conversion to voltage depends on the entered reference voltage.
 */
err_t optoencoder7_read_voltage ( optoencoder7_t *ctx, float *voltage );

/**
 * @brief Opto Encoder 7 read reflected signal function.
 * @details This function pulses the emitter and subtracts the emitter-off
 * voltage from a sample taken shortly after turn-on.
 * @param[in] ctx : Click context object.
 * See #optoencoder7_t object definition for detailed explanation.
 * @param[out] reflection : Positive signal amplitude [V]; unchanged on error.
 * @return @li @c  0 - Success,
 *         @li @c -1 - Error.
 * See #err_t definition for detailed explanation.
 * @note Use JP3 OUT_OP and, in I2C mode, a 400 kHz bus. Leaves the emitter off.
 * The signal depends on target reflectivity and distance; it is not a distance reading.
 */
err_t optoencoder7_read_reflection ( optoencoder7_t *ctx, float *reflection );

/**
 * @brief Opto Encoder 7 set vref function.
 * @details This function sets the voltage reference for Opto Encoder 7 Click driver.
 * @param[in] ctx : Click context object.
 * See #optoencoder7_t object definition for detailed explanation.
 * @param[in] vref : Reference voltage (volts).
 * @return @li @c  0 - Success,
 *         @li @c -1 - Error.
 * See #err_t definition for detailed explanation.
 * @note The default voltage reference set with @b optoencoder7_init is defined in OPTOENCODER7_VREF.
 */
err_t optoencoder7_set_vref ( optoencoder7_t *ctx, float vref );

#ifdef __cplusplus
}
#endif
#endif // OPTOENCODER7_H

/*! @} */ // optoencoder7

// ------------------------------------------------------------------------ END
