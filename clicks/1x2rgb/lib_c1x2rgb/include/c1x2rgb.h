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
 * @file c1x2rgb.h
 * @brief This file contains API for 1x2 RGB Click Driver.
 */

#ifndef C1X2RGB_H
#define C1X2RGB_H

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

/*!
 * @addtogroup c1x2rgb 1x2 RGB Click Driver
 * @brief API for configuring and manipulating 1x2 RGB Click driver.
 * @{
 */

/**
 * @defgroup c1x2rgb_reg 1x2 RGB Registers List
 * @brief List of registers of 1x2 RGB Click driver.
 */

/**
 * @addtogroup c1x2rgb_reg
 * @{
 */

/**
 * @brief 1x2 RGB register list.
 * @details Specified register list of 1x2 RGB Click driver.
 */
#define C1X2RGB_REG_PRODUCT_ID              0x00
#define C1X2RGB_REG_SHUTDOWN_CTRL           0x01
#define C1X2RGB_REG_OP_CFG_1                0x04
#define C1X2RGB_REG_OP_CFG_2                0x05
#define C1X2RGB_REG_GLOBAL_CURRENT          0x07
#define C1X2RGB_REG_CL_LED1_GREEN           0x10
#define C1X2RGB_REG_CL_LED1_RED             0x11
#define C1X2RGB_REG_CL_LED1_BLUE            0x12
#define C1X2RGB_REG_CL_LED2_GREEN           0x13
#define C1X2RGB_REG_CL_LED2_RED             0x14
#define C1X2RGB_REG_CL_LED2_BLUE            0x15
#define C1X2RGB_REG_PWM_LED1_GREEN_L        0x40
#define C1X2RGB_REG_PWM_LED1_GREEN_H        0x41
#define C1X2RGB_REG_PWM_LED1_RED_L          0x42
#define C1X2RGB_REG_PWM_LED1_RED_H          0x43
#define C1X2RGB_REG_PWM_LED1_BLUE_L         0x44
#define C1X2RGB_REG_PWM_LED1_BLUE_H         0x45
#define C1X2RGB_REG_PWM_LED2_GREEN_L        0x46
#define C1X2RGB_REG_PWM_LED2_GREEN_H        0x47
#define C1X2RGB_REG_PWM_LED2_RED_L          0x48
#define C1X2RGB_REG_PWM_LED2_RED_H          0x49
#define C1X2RGB_REG_PWM_LED2_BLUE_L         0x4A
#define C1X2RGB_REG_PWM_LED2_BLUE_H         0x4B
#define C1X2RGB_REG_COLOR_UPDATE            0x99
#define C1X2RGB_REG_PWM_UPDATE              0x9A
#define C1X2RGB_REG_RESET                   0x9F

/*! @} */ // c1x2rgb_reg

/**
 * @defgroup c1x2rgb_set 1x2 RGB Registers Settings
 * @brief Settings for registers of 1x2 RGB Click driver.
 */

/**
 * @addtogroup c1x2rgb_set
 * @{
 */

/**
 * @brief 1x2 RGB shutdown control register setting.
 * @details Specified setting for shutdown control register of 1x2 RGB Click driver.
 */
#define C1X2RGB_SSD_SHUTDOWN                0x00
#define C1X2RGB_SSD_NORMAL                  0x01
#define C1X2RGB_SLE_DISABLE                 0x00
#define C1X2RGB_SLE_ENABLE                  0x02
#define C1X2RGB_PFS_220_HZ                  0x00
#define C1X2RGB_PFS_440_HZ                  0x04
#define C1X2RGB_PFS_23_KHZ                  0x08
#define C1X2RGB_SYNC_DISABLE                0x00
#define C1X2RGB_SYNC_ENABLE                 0x10
#define C1X2RGB_MS_SLAVE                    0x00
#define C1X2RGB_MS_MASTER                   0x20
#define C1X2RGB_IMAX_30_MA                  0x00
#define C1X2RGB_IMAX_40_MA                  0x40
#define C1X2RGB_LCAI_DISABLE                0x00
#define C1X2RGB_LCAI_ENABLE                 0x80

/**
 * @brief 1x2 RGB operation configure register setting.
 * @details Specified setting for operation configure register of 1x2 RGB Click driver.
 */
#define C1X2RGB_OP_CFG_PWM_MODE             0x00

/**
 * @brief 1x2 RGB global current control register setting.
 * @details Specified setting for global current control register of 1x2 RGB Click driver.
 */
#define C1X2RGB_GLOBAL_CURRENT_MIN          0x00
#define C1X2RGB_GLOBAL_CURRENT_MAX          0x3F

/**
 * @brief 1x2 RGB current level register setting.
 * @details Specified setting for current level register of 1x2 RGB Click driver.
 */
#define C1X2RGB_CURRENT_LEVEL_MIN           0x00
#define C1X2RGB_CURRENT_LEVEL_MAX           0xFF

/**
 * @brief 1x2 RGB data length setting.
 * @details Specified setting for data length of 1x2 RGB Click driver.
 */
#define C1X2RGB_CL_REG_NUM                  6
#define C1X2RGB_PWM_REG_NUM                 12
#define C1X2RGB_PWM_REG_NUM_PER_LED         6

/**
 * @brief 1x2 RGB CLK pin logic state setting.
 * @details Specified setting for CLK pin logic state of 1x2 RGB Click driver.
 */
#define C1X2RGB_CLK_LOW                     0
#define C1X2RGB_CLK_HIGH                    1

/**
 * @brief 1x2 RGB PWM duty cycle setting.
 * @details Specified setting for PWM duty cycle of 1x2 RGB Click driver.
 */
#define C1X2RGB_PWM_MIN                     0x0000
#define C1X2RGB_PWM_MAX                     0x0FFF

/**
 * @brief 1x2 RGB update and reset key setting.
 * @details Specified setting for update and reset key of 1x2 RGB Click driver.
 */
#define C1X2RGB_UPDATE_KEY                  0xC5
#define C1X2RGB_RESET_KEY                   0xC5

/**
 * @brief 1x2 RGB LED selection setting.
 * @details Specified setting for LED selection of 1x2 RGB Click driver.
 */
#define C1X2RGB_LED_1                       0
#define C1X2RGB_LED_2                       1

/**
 * @brief 1x2 RGB device address setting.
 * @details Specified setting for device slave address selection of
 * 1x2 RGB Click driver.
 */
#define C1X2RGB_DEVICE_ADDRESS_GND          0x4C
#define C1X2RGB_DEVICE_ADDRESS_VCC          0x4F
#define C1X2RGB_DEVICE_ADDRESS              C1X2RGB_DEVICE_ADDRESS_VCC

/*! @} */ // c1x2rgb_set

/**
 * @defgroup c1x2rgb_map 1x2 RGB MikroBUS Map
 * @brief MikroBUS pin mapping of 1x2 RGB Click driver.
 */

/**
 * @addtogroup c1x2rgb_map
 * @{
 */

/**
 * @brief MikroBUS pin mapping.
 * @details Mapping pins of 1x2 RGB Click to the selected MikroBUS.
 */
#define C1X2RGB_MAP_MIKROBUS( cfg, mikrobus ) \
    cfg.scl = MIKROBUS( mikrobus, MIKROBUS_SCL ); \
    cfg.sda = MIKROBUS( mikrobus, MIKROBUS_SDA ); \
    cfg.sdb = MIKROBUS( mikrobus, MIKROBUS_RST ); \
    cfg.clk = MIKROBUS( mikrobus, MIKROBUS_PWM ); \
    cfg.vbm = MIKROBUS( mikrobus, MIKROBUS_INT )

/*! @} */ // c1x2rgb_map
/*! @} */ // c1x2rgb

/**
 * @brief 1x2 RGB Click context object.
 * @details Context object definition of 1x2 RGB Click driver.
 */
typedef struct
{
    // Output pins
    digital_out_t sdb;                          /**< Shutdown pin (active low). */
    digital_out_t clk;                          /**< CLK for cascade connection pin. */

    // Input pins
    digital_in_t vbm;                           /**< VBM pin (active low). */

    // Modules
    i2c_master_t i2c;                           /**< I2C driver object. */

    // I2C slave address
    uint8_t slave_address;                      /**< Device slave address (used for I2C driver). */

} c1x2rgb_t;

/**
 * @brief 1x2 RGB Click configuration object.
 * @details Configuration object definition of 1x2 RGB Click driver.
 */
typedef struct
{
    pin_name_t scl;                             /**< Clock pin descriptor for I2C driver. */
    pin_name_t sda;                             /**< Bidirectional data pin descriptor for I2C driver. */

    pin_name_t sdb;                             /**< Shutdown pin descriptor. */
    pin_name_t clk;                             /**< CLK for cascade connection pin descriptor. */
    pin_name_t vbm;                             /**< VBM pin descriptor. */

    uint32_t   i2c_speed;                       /**< I2C serial speed. */
    uint8_t    i2c_address;                     /**< I2C slave address. */

} c1x2rgb_cfg_t;

/**
 * @brief 1x2 RGB Click return value data.
 * @details Predefined enum values for driver return values.
 */
typedef enum
{
    C1X2RGB_OK = 0,
    C1X2RGB_ERROR = -1

} c1x2rgb_return_value_t;

/*!
 * @addtogroup c1x2rgb 1x2 RGB Click Driver
 * @brief API for configuring and manipulating 1x2 RGB Click driver.
 * @{
 */

/**
 * @brief 1x2 RGB configuration object setup function.
 * @details This function initializes Click configuration structure to initial
 * values.
 * @param[out] cfg : Click configuration structure.
 * See #c1x2rgb_cfg_t object definition for detailed explanation.
 * @return Nothing.
 * @note The all used pins will be set to unconnected state.
 */
void c1x2rgb_cfg_setup ( c1x2rgb_cfg_t *cfg );

/**
 * @brief 1x2 RGB initialization function.
 * @details This function initializes all necessary pins and peripherals used
 * for this Click board.
 * @param[out] ctx : Click context object.
 * See #c1x2rgb_t object definition for detailed explanation.
 * @param[in] cfg : Click configuration structure.
 * See #c1x2rgb_cfg_t object definition for detailed explanation.
 * @return @li @c  0 - Success,
 *         @li @c -1 - Error.
 * See #err_t definition for detailed explanation.
 * @note None.
 */
err_t c1x2rgb_init ( c1x2rgb_t *ctx, c1x2rgb_cfg_t *cfg );

/**
 * @brief 1x2 RGB default configuration function.
 * @details This function executes a default configuration of 1x2 RGB
 * Click board.
 * @param[in] ctx : Click context object.
 * See #c1x2rgb_t object definition for detailed explanation.
 * @return @li @c  0 - Success,
 *         @li @c -1 - Error.
 * See #err_t definition for detailed explanation.
 * @note This function can consist any necessary configuration or setting to put
 * device into operating mode.
 */
err_t c1x2rgb_default_cfg ( c1x2rgb_t *ctx );

/**
 * @brief 1x2 RGB write register function.
 * @details This function writes a single byte of data to the selected register.
 * @param[in] ctx : Click context object.
 * See #c1x2rgb_t object definition for detailed explanation.
 * @param[in] reg : Register address.
 * @param[in] data_in : Data to be written.
 * @return @li @c  0 - Success,
 *         @li @c -1 - Error.
 * See #err_t definition for detailed explanation.
 * @note None.
 */
err_t c1x2rgb_write_reg ( c1x2rgb_t *ctx, uint8_t reg, uint8_t data_in );

/**
 * @brief 1x2 RGB write registers function.
 * @details This function writes a sequential block of data starting from the selected register.
 * @param[in] ctx : Click context object.
 * See #c1x2rgb_t object definition for detailed explanation.
 * @param[in] reg : Start register address.
 * @param[in] data_in : Pointer to the input data buffer.
 * @param[in] len : Number of bytes to be written.
 * @return @li @c  0 - Success,
 *         @li @c -1 - Error.
 * See #err_t definition for detailed explanation.
 * @note None.
 */
err_t c1x2rgb_write_regs ( c1x2rgb_t *ctx, uint8_t reg, uint8_t *data_in, uint8_t len );

/**
 * @brief 1x2 RGB read register function.
 * @details This function reads a single byte of data from the selected register.
 * @param[in] ctx : Click context object.
 * See #c1x2rgb_t object definition for detailed explanation.
 * @param[in] reg : Register address.
 * @param[out] data_out : Pointer to the output data.
 * @return @li @c  0 - Success,
 *         @li @c -1 - Error.
 * See #err_t definition for detailed explanation.
 * @note None.
 */
err_t c1x2rgb_read_reg ( c1x2rgb_t *ctx, uint8_t reg, uint8_t *data_out );

/**
 * @brief 1x2 RGB read registers function.
 * @details This function reads a sequential block of data starting from the selected register.
 * @param[in] ctx : Click context object.
 * See #c1x2rgb_t object definition for detailed explanation.
 * @param[in] reg : Start register address.
 * @param[out] data_out : Pointer to the output data buffer.
 * @param[in] len : Number of bytes to be read.
 * @return @li @c  0 - Success,
 *         @li @c -1 - Error.
 * See #err_t definition for detailed explanation.
 * @note None.
 */
err_t c1x2rgb_read_regs ( c1x2rgb_t *ctx, uint8_t reg, uint8_t *data_out, uint8_t len );

/**
 * @brief 1x2 RGB set LED color function.
 * @details This function sets the PWM duty cycle of the red, green and blue channel
 * of the selected RGB LED.
 * @param[in] ctx : Click context object.
 * See #c1x2rgb_t object definition for detailed explanation.
 * @param[in] led_sel : @li @c 0 - LED 1 (LD2),
 *                      @li @c 1 - LED 2 (LD3).
 * @param[in] red : Red channel PWM duty cycle [0x0000-0x0FFF].
 * @param[in] green : Green channel PWM duty cycle [0x0000-0x0FFF].
 * @param[in] blue : Blue channel PWM duty cycle [0x0000-0x0FFF].
 * @return @li @c  0 - Success,
 *         @li @c -1 - Error.
 * See #err_t definition for detailed explanation.
 * @note The peak current of every channel is limited by the global current and
 * current level registers configured in the default configuration function.
 */
err_t c1x2rgb_set_led_color ( c1x2rgb_t *ctx, uint8_t led_sel, uint16_t red, uint16_t green, uint16_t blue );

/**
 * @brief 1x2 RGB set CLK pin function.
 * @details This function sets the CLK pin logic state.
 * @param[in] ctx : Click context object.
 * See #c1x2rgb_t object definition for detailed explanation.
 * @param[in] state : CLK pin logic state.
 * @return Nothing.
 * @note None.
 */
void c1x2rgb_set_clk ( c1x2rgb_t *ctx, uint8_t state );

/**
 * @brief 1x2 RGB get VBM pin function.
 * @details This function reads the VBM pin logic state.
 * @param[in] ctx : Click context object.
 * See #c1x2rgb_t object definition for detailed explanation.
 * @return VBM pin logic state.
 * @note None.
 */
uint8_t c1x2rgb_get_vbm ( c1x2rgb_t *ctx );

#ifdef __cplusplus
}
#endif
#endif // C1X2RGB_H

/*! @} */ // c1x2rgb

// ------------------------------------------------------------------------ END
