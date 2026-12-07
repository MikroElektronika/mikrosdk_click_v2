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
 * @file leddriver23.h
 * @brief This file contains API for LED Driver 23 Click Driver.
 */

#ifndef LEDDRIVER23_H
#define LEDDRIVER23_H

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
#include "drv_pwm.h"

/*!
 * @addtogroup leddriver23 LED Driver 23 Click Driver
 * @brief API for configuring and manipulating LED Driver 23 Click driver.
 * @{
 */

/**
 * @defgroup leddriver23_cfg LED Driver 23 PWM Settings
 * @brief Settings for configuration of LED Driver 23 Click driver.
 */

/**
 * @addtogroup leddriver23_cfg
 * @{
 */

/**
 * @brief LED Driver 23 default PWM settings.
 * @details Specified default PWM settings of LED Driver 23 Click driver.
 */
#define LEDDRIVER23_DEF_FREQ                20000
#define LEDDRIVER23_DEF_DC                  0.0

/**
 * @brief LED Driver 23 pin logic state setting.
 * @details Specified setting for pin logic state of LED Driver 23 Click driver.
 */
#define LEDDRIVER23_PIN_STATE_LOW           0
#define LEDDRIVER23_PIN_STATE_HIGH          1

/*! @} */ // leddriver23_cfg

/**
 * @defgroup leddriver23_map LED Driver 23 MikroBUS Map
 * @brief MikroBUS pin mapping of LED Driver 23 Click driver.
 */

/**
 * @addtogroup leddriver23_map
 * @{
 */

/**
 * @brief MikroBUS pin mapping.
 * @details Mapping pins of LED Driver 23 Click to the selected MikroBUS.
 */
#define LEDDRIVER23_MAP_MIKROBUS( cfg, mikrobus ) \
    cfg.pwm  = MIKROBUS( mikrobus, MIKROBUS_PWM ); \
    cfg.en   = MIKROBUS( mikrobus, MIKROBUS_RST ); \
    cfg.fail = MIKROBUS( mikrobus, MIKROBUS_INT );

/*! @} */ // leddriver23_map
/*! @} */ // leddriver23

/**
 * @brief LED Driver 23 Click context object.
 * @details Context object definition of LED Driver 23 Click driver.
 */
typedef struct
{
    // Output pins
    digital_out_t en;                           /**< Enable pin (active high). */

    // Input pins
    digital_in_t fail;                          /**< Fail indication pin (active low). */

    // Modules
    pwm_t pwm;                                  /**< PWM driver object. */

    // ctx variable
    uint32_t pwm_freq;                          /**< PWM frequency value. */

} leddriver23_t;

/**
 * @brief LED Driver 23 Click configuration object.
 * @details Configuration object definition of LED Driver 23 Click driver.
 */
typedef struct
{
    // Communication gpio pins
    pin_name_t pwm;                             /**< PWM pin. */

    // Additional gpio pins
    pin_name_t en;                              /**< Enable pin descriptor. */
    pin_name_t fail;                            /**< Fail indication pin descriptor. */

    // Static variable
    uint32_t dev_pwm_freq;                      /**< PWM frequency value. */

} leddriver23_cfg_t;

/**
 * @brief LED Driver 23 Click return value data.
 * @details Predefined enum values for driver return values.
 */
typedef enum
{
    LEDDRIVER23_OK = 0,
    LEDDRIVER23_ERROR = -1

} leddriver23_return_value_t;

/*!
 * @addtogroup leddriver23 LED Driver 23 Click Driver
 * @brief API for configuring and manipulating LED Driver 23 Click driver.
 * @{
 */

/**
 * @brief LED Driver 23 configuration object setup function.
 * @details This function initializes Click configuration structure to initial
 * values.
 * @param[out] cfg : Click configuration structure.
 * See #leddriver23_cfg_t object definition for detailed explanation.
 * @return Nothing.
 * @note The all used pins will be set to unconnected state.
 */
void leddriver23_cfg_setup ( leddriver23_cfg_t *cfg );

/**
 * @brief LED Driver 23 initialization function.
 * @details This function initializes all necessary pins and peripherals used
 * for this Click board.
 * @param[out] ctx : Click context object.
 * See #leddriver23_t object definition for detailed explanation.
 * @param[in] cfg : Click configuration structure.
 * See #leddriver23_cfg_t object definition for detailed explanation.
 * @return @li @c  0 - Success,
 *         @li @c -1 - Error.
 * See #err_t definition for detailed explanation.
 * @note None.
 */
err_t leddriver23_init ( leddriver23_t *ctx, leddriver23_cfg_t *cfg );

/**
 * @brief LED Driver 23 default configuration function.
 * @details This function executes a default configuration of LED Driver 23
 * Click board.
 * @param[in] ctx : Click context object.
 * See #leddriver23_t object definition for detailed explanation.
 * @return @li @c  0 - Success,
 *         @li @c -1 - Error.
 * See #err_t definition for detailed explanation.
 * @note This function can consist any necessary configuration or setting to put
 * device into operating mode.
 */
err_t leddriver23_default_cfg ( leddriver23_t *ctx );

/**
 * @brief LED Driver 23 sets PWM duty cycle.
 * @details This function sets the PWM duty cycle in percentages ( Range[ 0..1 ] ).
 * @param[in] ctx : Click context object.
 * See #leddriver23_t object definition for detailed explanation.
 * @param[in] duty_cycle : PWM duty cycle.
 * @return @li @c  0 - Success,
 *         @li @c -1 - Error.
 * See #err_t definition for detailed explanation.
 * @note None.
 */
err_t leddriver23_set_duty_cycle ( leddriver23_t *ctx, float duty_cycle );

/**
 * @brief LED Driver 23 stop PWM module.
 * @details This function stops the PWM module output.
 * @param[in] ctx : Click context object.
 * See #leddriver23_t object definition for detailed explanation.
 * @return @li @c  0 - Success,
 *         @li @c -1 - Error.
 * See #err_t definition for detailed explanation.
 * @note None.
 */
err_t leddriver23_pwm_stop ( leddriver23_t *ctx );

/**
 * @brief LED Driver 23 start PWM module.
 * @details This function starts the PWM module output.
 * @param[in] ctx : Click context object.
 * See #leddriver23_t object definition for detailed explanation.
 * @return @li @c  0 - Success,
 *         @li @c -1 - Error.
 * See #err_t definition for detailed explanation.
 * @note None.
 */
err_t leddriver23_pwm_start ( leddriver23_t *ctx );

/**
 * @brief LED Driver 23 get fail pin function.
 * @details This function returns the FAIL pin logic state.
 * @param[in] ctx : Click context object.
 * See #leddriver23_t object definition for detailed explanation.
 * @return FAIL pin logic state.
 * @note None.
 */
uint8_t leddriver23_get_fail_pin ( leddriver23_t *ctx );

/**
 * @brief LED Driver 23 set EN pin function.
 * @details This function sets the EN pin logic state.
 * @param[in] ctx : Click context object.
 * See #leddriver23_t object definition for detailed explanation.
 * @param[in] state : En pin logic state.
 * @return Nothing.
 * @note None.
 */
void leddriver23_set_en_pin ( leddriver23_t *ctx, uint8_t state );

#ifdef __cplusplus
}
#endif
#endif // LEDDRIVER23_H

/*! @} */ // leddriver23

// ------------------------------------------------------------------------ END
