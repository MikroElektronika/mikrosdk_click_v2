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
 * @file pot6.h
 * @brief This file contains API for POT 6 Click Driver.
 */

#ifndef POT6_H
#define POT6_H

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
#include "drv_analog_in.h"
#include "drv_i2c_master.h"

/*!
 * @addtogroup pot6 POT 6 Click Driver
 * @brief API for configuring and manipulating POT 6 Click driver.
 * @{
 */

/**
 * @defgroup pot6_set POT 6 Settings
 * @brief Settings of POT 6 Click driver.
 */

/**
 * @addtogroup pot6_set
 * @{
 */

/**
 * @brief POT 6 default ADC samples number for averaging.
 * @details Specified default ADC samples number for averaging of POT 6 Click driver.
 */
#define POT6_NUM_CONVERSIONS   200

/**
 * @brief POT 6 ADC setting.
 * @details Specified settings for ADC of POT 6 Click driver.
 */
#define POT6_ADC_RESOLUTION    0x0FFF
#define POT6_VREF_3V3          3.3
#define POT6_VREF_5V           5.0
#define POT6_VREF              POT6_VREF_3V3

/**
 * @brief POT 6 timeout setting.
 * @details Specified settings for timeout of POT 6 Click driver.
 */
#define POT6_TIMEOUT_MS        2000

/**
 * @brief POT 6 device address setting.
 * @details Specified setting for device slave address selection of
 * POT 6 Click driver.
 */
#define POT6_DEVICE_ADDRESS    0x4D

/*! @} */ // pot6_set

/**
 * @defgroup pot6_map POT 6 MikroBUS Map
 * @brief MikroBUS pin mapping of POT 6 Click driver.
 */

/**
 * @addtogroup pot6_map
 * @{
 */

/**
 * @brief MikroBUS pin mapping.
 * @details Mapping pins of POT 6 Click to the selected MikroBUS.
 */
#define POT6_MAP_MIKROBUS( cfg, mikrobus ) \
    cfg.an  = MIKROBUS( mikrobus, MIKROBUS_AN ); \
    cfg.scl = MIKROBUS( mikrobus, MIKROBUS_SCL ); \
    cfg.sda = MIKROBUS( mikrobus, MIKROBUS_SDA );

/*! @} */ // pot6_map
/*! @} */ // pot6

/**
 * @brief POT 6 Click driver selector.
 * @details Selects target driver interface of POT 6 Click driver.
 */
typedef enum
{
    POT6_DRV_SEL_ADC,                               /**< ADC driver descriptor. */
    POT6_DRV_SEL_I2C                                /**< I2C driver descriptor. */

} pot6_drv_t;

/**
 * @brief POT 6 Click context object.
 * @details Context object definition of POT 6 Click driver.
 */
typedef struct
{
    analog_in_t  adc;                               /**< ADC module object. */
    i2c_master_t i2c;                               /**< I2C driver object. */

    uint8_t      slave_address;                     /**< Device slave address (used for I2C driver). */
    float        vref;                              /**< ADC reference voltage. */
    pot6_drv_t drv_sel;                             /**< Master driver interface selector. */

} pot6_t;

/**
 * @brief POT 6 Click configuration object.
 * @details Configuration object definition of POT 6 Click driver.
 */
typedef struct
{
    pin_name_t an;                                  /**< Analog pin descriptor. */
    pin_name_t scl;                                 /**< Clock pin descriptor for I2C driver. */
    pin_name_t sda;                                 /**< Bidirectional data pin descriptor for I2C driver. */

    analog_in_resolution_t resolution;              /**< ADC resolution. */
    float                  vref;                    /**< ADC reference voltage. */
    
    uint32_t               i2c_speed;               /**< I2C serial speed. */
    uint8_t                i2c_address;             /**< I2C slave address. */
    
    pot6_drv_t drv_sel;                             /**< Master driver interface selector. */

} pot6_cfg_t;

/**
 * @brief POT 6 Click return value data.
 * @details Predefined enum values for driver return values.
 */
typedef enum
{
    POT6_OK = 0,
    POT6_ERROR = -1

} pot6_return_value_t;

/*!
 * @addtogroup pot6 POT 6 Click Driver
 * @brief API for configuring and manipulating POT 6 Click driver.
 * @{
 */

/**
 * @brief POT 6 configuration object setup function.
 * @details This function initializes Click configuration structure to initial
 * values.
 * @param[out] cfg : Click configuration structure.
 * See #pot6_cfg_t object definition for detailed explanation.
 * @return Nothing.
 * @note The all used pins will be set to unconnected state.
 */
void pot6_cfg_setup ( pot6_cfg_t *cfg );

/**
 * @brief POT 6 driver interface setup function.
 * @details This function sets a serial driver interface which will be used
 * further in the Click driver.
 * @param[out] cfg : Click configuration structure.
 * See #pot6_cfg_t object definition for detailed explanation.
 * @param[in] drv_sel : Driver interface selection.
 * See #pot6_drv_t object definition for detailed explanation.
 * @return Nothing.
 * @note This driver selection should be called before init function to configure
 * the driver to work with the serial interface which is consistent with the
 * real state of the hardware. If this function is not called, the default
 * driver interface will be set.
 */
void pot6_drv_interface_sel ( pot6_cfg_t *cfg, pot6_drv_t drv_sel );

/**
 * @brief POT 6 initialization function.
 * @details This function initializes all necessary pins and peripherals used
 * for this Click board.
 * @param[out] ctx : Click context object.
 * See #pot6_t object definition for detailed explanation.
 * @param[in] cfg : Click configuration structure.
 * See #pot6_cfg_t object definition for detailed explanation.
 * @return @li @c  0 - Success,
 *         @li @c -1 - Error.
 * See #err_t definition for detailed explanation.
 * @note None.
 */
err_t pot6_init ( pot6_t *ctx, pot6_cfg_t *cfg );

/**
 * @brief POT 6 read raw ADC value function.
 * @details This function reads raw ADC value.
 * @param[in] ctx : Click context object.
 * See #pot6_t object definition for detailed explanation.
 * @param[out] raw_adc : Output ADC result.
 * @return @li @c  0 - Success,
 *         @li @c -1 - Error.
 * See #err_t definition for detailed explanation.
 * @note None.
 */
err_t pot6_read_raw_adc ( pot6_t *ctx, uint16_t *raw_adc );

/**
 * @brief POT 6 read voltage level function.
 * @details This function reads raw ADC value and converts it to proportional voltage level.
 * @param[in] ctx : Click context object.
 * See #pot6_t object definition for detailed explanation.
 * @param[out] voltage : Output voltage level [V].
 * @return @li @c  0 - Success,
 *         @li @c -1 - Error.
 * See #err_t definition for detailed explanation.
 * @note The conversion to voltage depends on the entered reference voltage.
 */
err_t pot6_read_voltage ( pot6_t *ctx, float *voltage );

/**
 * @brief POT 6 read average voltage level function.
 * @details This function reads a desired number of ADC samples and calculates the average voltage level.
 * @param[in] ctx : Click context object.
 * See #pot6_t object definition for detailed explanation.
 * @param[in] num_conv : Number of ADC samples.
 * @param[out] voltage_avg : Average output voltage level [V].
 * @return @li @c  0 - Success,
 *         @li @c -1 - Error.
 * See #err_t definition for detailed explanation.
 * @note The conversion to voltage depends on the entered reference voltage.
 */
err_t pot6_read_voltage_avg ( pot6_t *ctx, uint16_t num_conv, float *voltage_avg );

/**
 * @brief POT 6 set vref function.
 * @details This function sets the voltage reference for POT 6 Click driver.
 * @param[in] ctx : Click context object.
 * See #pot6_t object definition for detailed explanation.
 * @param[in] vref : Reference voltage (volts).
 * @return @li @c  0 - Success,
 *         @li @c -1 - Error.
 * See #err_t definition for detailed explanation.
 * @note The default voltage reference set with @b pot6_init is defined in POT6_VREF.
 */
err_t pot6_set_vref ( pot6_t *ctx, float vref );

#ifdef __cplusplus
}
#endif
#endif // POT6_H

/*! @} */ // pot6

// ------------------------------------------------------------------------ END
