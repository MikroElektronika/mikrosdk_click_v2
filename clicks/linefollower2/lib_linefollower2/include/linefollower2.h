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
 * @file linefollower2.h
 * @brief This file contains API for Line Follower 2 Click Driver.
 */

#ifndef LINEFOLLOWER2_H
#define LINEFOLLOWER2_H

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
 * @addtogroup linefollower2 Line Follower 2 Click Driver
 * @brief API for configuring and manipulating Line Follower 2 Click driver.
 * @{
 */

/**
 * @defgroup linefollower2_set Line Follower 2 Settings
 * @brief Settings of Line Follower 2 Click driver.
 */

/**
 * @addtogroup linefollower2_set
 * @{
 */

/**
 * @brief Line Follower 2 sensor mask setting.
 * @details Specified setting for sensor mask of Line Follower 2 Click driver.
 */
#define LINEFOLLOWER2_SENSOR_NONE               0x00
#define LINEFOLLOWER2_SENSOR_OT1                0x01
#define LINEFOLLOWER2_SENSOR_OT2                0x02
#define LINEFOLLOWER2_SENSOR_OT3                0x04
#define LINEFOLLOWER2_SENSOR_OT4                0x08
#define LINEFOLLOWER2_SENSOR_OT5                0x10
#define LINEFOLLOWER2_SENSOR_ALL                0x1F

/**
 * @brief Line Follower 2 sensor array setting.
 * @details Specified setting for sensor array of Line Follower 2 Click driver.
 */
#define LINEFOLLOWER2_SENSOR_NUM                5
#define LINEFOLLOWER2_SENSOR_CENTER_POS         2
#define LINEFOLLOWER2_POS_DEV_SHARP_NUM         3
#define LINEFOLLOWER2_POS_DEV_SHARP_DEN         2

/**
 * @brief Line Follower 2 direction setting.
 * @details Specified setting for direction of Line Follower 2 Click driver.
 */
#define LINEFOLLOWER2_DIR_STRAIGHT              0
#define LINEFOLLOWER2_DIR_LEFT                  1
#define LINEFOLLOWER2_DIR_RIGHT                 2
#define LINEFOLLOWER2_DIR_SHARP_LEFT            3
#define LINEFOLLOWER2_DIR_SHARP_RIGHT           4
#define LINEFOLLOWER2_DIR_TRACKING_LOST         5

/**
 * @brief Line Follower 2 sensor state setting.
 * @details Specified setting for sensor state of Line Follower 2 Click driver.
 */
#define LINEFOLLOWER2_SENSOR_STATE_INVALID      0xFF

/*! @} */ // linefollower2_set

/**
 * @defgroup linefollower2_map Line Follower 2 MikroBUS Map
 * @brief MikroBUS pin mapping of Line Follower 2 Click driver.
 */

/**
 * @addtogroup linefollower2_map
 * @{
 */

/**
 * @brief MikroBUS pin mapping.
 * @details Mapping pins of Line Follower 2 Click to the selected MikroBUS.
 */
#define LINEFOLLOWER2_MAP_MIKROBUS( cfg, mikrobus ) \
    cfg.ot3 = MIKROBUS( mikrobus, MIKROBUS_AN ); \
    cfg.ot2 = MIKROBUS( mikrobus, MIKROBUS_RST ); \
    cfg.ot1 = MIKROBUS( mikrobus, MIKROBUS_CS ); \
    cfg.ot4 = MIKROBUS( mikrobus, MIKROBUS_PWM ); \
    cfg.ot5 = MIKROBUS( mikrobus, MIKROBUS_INT )

/*! @} */ // linefollower2_map
/*! @} */ // linefollower2

/**
 * @brief Line Follower 2 Click context object.
 * @details Context object definition of Line Follower 2 Click driver.
 */
typedef struct
{
    digital_in_t ot3;           /**< OT3 sensor output pin (1 - line detected). */
    digital_in_t ot2;           /**< OT2 sensor output pin (1 - line detected). */
    digital_in_t ot1;           /**< OT1 sensor output pin (1 - line detected). */
    digital_in_t ot4;           /**< OT4 sensor output pin (1 - line detected). */
    digital_in_t ot5;           /**< OT5 sensor output pin (1 - line detected). */

} linefollower2_t;

/**
 * @brief Line Follower 2 Click configuration object.
 * @details Configuration object definition of Line Follower 2 Click driver.
 */
typedef struct
{
    pin_name_t ot3;             /**< OT3 sensor output pin descriptor. */
    pin_name_t ot2;             /**< OT2 sensor output pin descriptor. */
    pin_name_t ot1;             /**< OT1 sensor output pin descriptor. */
    pin_name_t ot4;             /**< OT4 sensor output pin descriptor. */
    pin_name_t ot5;             /**< OT5 sensor output pin descriptor. */

} linefollower2_cfg_t;

/**
 * @brief Line Follower 2 Click return value data.
 * @details Predefined enum values for driver return values.
 */
typedef enum
{
    LINEFOLLOWER2_OK = 0,
    LINEFOLLOWER2_ERROR = -1

} linefollower2_return_value_t;

/*!
 * @addtogroup linefollower2 Line Follower 2 Click Driver
 * @brief API for configuring and manipulating Line Follower 2 Click driver.
 * @{
 */

/**
 * @brief Line Follower 2 configuration object setup function.
 * @details This function initializes Click configuration structure to initial
 * values.
 * @param[out] cfg : Click configuration structure.
 * See #linefollower2_cfg_t object definition for detailed explanation.
 * @return Nothing.
 * @note The all used pins will be set to unconnected state.
 */
void linefollower2_cfg_setup ( linefollower2_cfg_t *cfg );

/**
 * @brief Line Follower 2 initialization function.
 * @details This function initializes all necessary pins and peripherals used
 * for this Click board.
 * @param[out] ctx : Click context object.
 * See #linefollower2_t object definition for detailed explanation.
 * @param[in] cfg : Click configuration structure.
 * See #linefollower2_cfg_t object definition for detailed explanation.
 * @return @li @c  0 - Success,
 *         @li @c -1 - Error.
 * See #err_t definition for detailed explanation.
 * @note None.
 */
err_t linefollower2_init ( linefollower2_t *ctx, linefollower2_cfg_t *cfg );

/**
 * @brief Line Follower 2 read sensors function.
 * @details This function reads the logic state of all five sensors
 * and packs them into a single sensor mask.
 * @param[in] ctx : Click context object.
 * See #linefollower2_t object definition for detailed explanation.
 * @return Sensor mask.
 * @note None.
 */
uint8_t linefollower2_read_sensors ( linefollower2_t *ctx );

/**
 * @brief Line Follower 2 get direction function.
 * @details This function reads the sensor mask and decodes it into the movement
 * direction.
 * @param[in] ctx : Click context object.
 * See #linefollower2_t object definition for detailed explanation.
 * @return @li @c 0 - Straight,
 *         @li @c 1 - Left,
 *         @li @c 2 - Right,
 *         @li @c 3 - Sharp left,
 *         @li @c 4 - Sharp right,
 *         @li @c 5 - Tracking lost.
 * @note None.
 */
uint8_t linefollower2_get_direction ( linefollower2_t *ctx );

#ifdef __cplusplus
}
#endif
#endif // LINEFOLLOWER2_H

/*! @} */ // linefollower2

// ------------------------------------------------------------------------ END
