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
 * @file smartups.h
 * @brief This file contains API for Smart UPS Click Driver.
 */

#ifndef SMARTUPS_H
#define SMARTUPS_H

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
 * @addtogroup smartups Smart UPS Click Driver
 * @brief API for configuring and manipulating Smart UPS Click driver.
 * @{
 */

/**
 * @defgroup smartups_reg Smart UPS Registers List
 * @brief List of registers of Smart UPS Click driver.
 */

/**
 * @addtogroup smartups_reg
 * @{
 */

/**
 * @brief Smart UPS register list.
 * @details Specified register list of Smart UPS Click driver.
 */
#define SMARTUPS_REG_CHIP_ID                    0x00
#define SMARTUPS_REG_BOOST_SET1                 0x01
#define SMARTUPS_REG_BOOST_SET2                 0x02
#define SMARTUPS_REG_BOOST_SET3                 0x03
#define SMARTUPS_REG_CHGR_SET1                  0x04
#define SMARTUPS_REG_CHGR_SET2                  0x05
#define SMARTUPS_REG_CHGR_SET3                  0x06
#define SMARTUPS_REG_CHGR_SET4                  0x07
#define SMARTUPS_REG_CHGR_STATUS                0x08
#define SMARTUPS_REG_SOH_SET1                   0x09
#define SMARTUPS_REG_SOH_SET2                   0x0A
#define SMARTUPS_REG_CONTROL_STATUS             0x0B
#define SMARTUPS_REG_FAULT_CONDITION            0x0C
#define SMARTUPS_REG_STATUS_PIN_SET             0x0D
#define SMARTUPS_REG_SW_RST                     0x0E

/*! @} */ // smartups_reg

/**
 * @defgroup smartups_set Smart UPS Registers Settings
 * @brief Settings for registers of Smart UPS Click driver.
 */

/**
 * @addtogroup smartups_set
 * @{
 */

/**
 * @brief Smart UPS BOOST_SET1 register setting.
 * @details Specified setting for BOOST_SET1 register of Smart UPS Click driver.
 */
#define SMARTUPS_BST_PFM_AUTO                   0x00
#define SMARTUPS_BST_PFM_FORCED                 0x40
#define SMARTUPS_BST_PFM_MASK                   0x40
#define SMARTUPS_BST_SS_DISABLE                 0x00
#define SMARTUPS_BST_SS_6_5KHZ                  0x10
#define SMARTUPS_BST_SS_3_2KHZ                  0x20
#define SMARTUPS_BST_SS_1_6KHZ                  0x30
#define SMARTUPS_BST_SS_MASK                    0x30
#define SMARTUPS_BST_SCP_DISABLE                0x00
#define SMARTUPS_BST_SCP_ENABLE                 0x08
#define SMARTUPS_BST_SCP_MASK                   0x08

/**
 * @brief Smart UPS BOOST_SET2 register setting.
 * @details Specified setting for BOOST_SET2 register of Smart UPS Click driver.
 */
#define SMARTUPS_BST_VOUT_5V                    0x00
#define SMARTUPS_BST_VOUT_5V5                   0x10
#define SMARTUPS_BST_VOUT_6V                    0x20
#define SMARTUPS_BST_VOUT_6V2                   0x30
#define SMARTUPS_BST_VOUT_6V5                   0x40
#define SMARTUPS_BST_VOUT_6V8                   0x50
#define SMARTUPS_BST_VOUT_7V1                   0x60
#define SMARTUPS_BST_VOUT_7V5                   0x70
#define SMARTUPS_BST_VOUT_8V                    0x80
#define SMARTUPS_BST_VOUT_8V5                   0x90
#define SMARTUPS_BST_VOUT_9V                    0xA0
#define SMARTUPS_BST_VOUT_9V5                   0xB0
#define SMARTUPS_BST_VOUT_10V                   0xC0
#define SMARTUPS_BST_VOUT_10V5                  0xD0
#define SMARTUPS_BST_VOUT_11V                   0xE0
#define SMARTUPS_BST_VOUT_12V                   0xF0
#define SMARTUPS_BST_VOUT_MASK                  0xF0
#define SMARTUPS_BST_ILIM_5A                    0x00
#define SMARTUPS_BST_ILIM_10A                   0x02
#define SMARTUPS_BST_ILIM_15A                   0x04
#define SMARTUPS_BST_ILIM_MASK                  0x06
#define SMARTUPS_BST_ILIM_EN_DISABLE            0x00
#define SMARTUPS_BST_ILIM_EN_ENABLE             0x01
#define SMARTUPS_BST_ILIM_EN_MASK               0x01

/**
 * @brief Smart UPS BOOST_SET3 register setting.
 * @details Specified setting for BOOST_SET3 register of Smart UPS Click driver.
 */
#define SMARTUPS_BST_VINLOOP_1V                 0x00
#define SMARTUPS_BST_VINLOOP_1V2                0x40
#define SMARTUPS_BST_VINLOOP_1V5                0x80
#define SMARTUPS_BST_VINLOOP_2V                 0xC0
#define SMARTUPS_BST_VINLOOP_MASK               0xC0
#define SMARTUPS_BST_VINLOOP_EN_DISABLE         0x00
#define SMARTUPS_BST_VINLOOP_EN_ENABLE          0x20
#define SMARTUPS_BST_VINLOOP_EN_MASK            0x20
#define SMARTUPS_BST_WAKE_4V5                   0x00
#define SMARTUPS_BST_WAKE_5V                    0x04
#define SMARTUPS_BST_WAKE_5V5                   0x08
#define SMARTUPS_BST_WAKE_6V                    0x0C
#define SMARTUPS_BST_WAKE_6V5                   0x10
#define SMARTUPS_BST_WAKE_7V5                   0x14
#define SMARTUPS_BST_WAKE_8V                    0x18
#define SMARTUPS_BST_WAKE_VOUT_3PCT             0x1C
#define SMARTUPS_BST_WAKE_MASK                  0x1C

/**
 * @brief Smart UPS CHGR_SET1 register setting.
 * @details Specified setting for CHGR_SET1 register of Smart UPS Click driver.
 */
#define SMARTUPS_BUB_TYP_LI_ION                 0x00
#define SMARTUPS_BUB_TYP_LIFEPO4                0x40
#define SMARTUPS_BUB_TYP_NIMH                   0x80
#define SMARTUPS_BUB_TYP_SUPERCAP               0xC0
#define SMARTUPS_BUB_TYP_MASK                   0xC0
#define SMARTUPS_BUB_CV_1V7                     0x00
#define SMARTUPS_BUB_CV_2V                      0x04
#define SMARTUPS_BUB_CV_2V2                     0x08
#define SMARTUPS_BUB_CV_2V4                     0x0C
#define SMARTUPS_BUB_CV_2V5                     0x10
#define SMARTUPS_BUB_CV_2V7                     0x14
#define SMARTUPS_BUB_CV_3V                      0x18
#define SMARTUPS_BUB_CV_3V5                     0x1C
#define SMARTUPS_BUB_CV_3V6                     0x20
#define SMARTUPS_BUB_CV_3V7                     0x24
#define SMARTUPS_BUB_CV_3V8                     0x28
#define SMARTUPS_BUB_CV_MASK                    0x3C
#define SMARTUPS_BUB_NIMH_TIMER_4H              0x00
#define SMARTUPS_BUB_NIMH_TIMER_8H              0x01
#define SMARTUPS_BUB_NIMH_TIMER_16H             0x02
#define SMARTUPS_BUB_NIMH_TIMER_32H             0x03
#define SMARTUPS_BUB_NIMH_TIMER_MASK            0x03

/**
 * @brief Smart UPS CHGR_SET2 register setting.
 * @details Specified setting for CHGR_SET2 register of Smart UPS Click driver.
 */
#define SMARTUPS_BUB_CELL_1                     0x00
#define SMARTUPS_BUB_CELL_2                     0x20
#define SMARTUPS_BUB_CELL_MASK                  0x20
#define SMARTUPS_BUB_CC_50MA                    0x00
#define SMARTUPS_BUB_CC_100MA                   0x01
#define SMARTUPS_BUB_CC_150MA                   0x02
#define SMARTUPS_BUB_CC_200MA                   0x03
#define SMARTUPS_BUB_CC_250MA                   0x04
#define SMARTUPS_BUB_CC_300MA                   0x05
#define SMARTUPS_BUB_CC_350MA                   0x06
#define SMARTUPS_BUB_CC_400MA                   0x07
#define SMARTUPS_BUB_CC_450MA                   0x08
#define SMARTUPS_BUB_CC_500MA                   0x09
#define SMARTUPS_BUB_CC_550MA                   0x0A
#define SMARTUPS_BUB_CC_600MA                   0x0B
#define SMARTUPS_BUB_CC_650MA                   0x0C
#define SMARTUPS_BUB_CC_700MA                   0x0D
#define SMARTUPS_BUB_CC_750MA                   0x0E
#define SMARTUPS_BUB_CC_800MA                   0x0F
#define SMARTUPS_BUB_CC_850MA                   0x10
#define SMARTUPS_BUB_CC_900MA                   0x11
#define SMARTUPS_BUB_CC_950MA                   0x12
#define SMARTUPS_BUB_CC_1A                      0x13
#define SMARTUPS_BUB_CC_1A5                     0x14
#define SMARTUPS_BUB_CC_2A                      0x15
#define SMARTUPS_BUB_CC_2A5                     0x16
#define SMARTUPS_BUB_CC_3A                      0x17
#define SMARTUPS_BUB_CC_MASK                    0x1F

/**
 * @brief Smart UPS CHGR_SET3 register setting.
 * @details Specified setting for CHGR_SET3 register of Smart UPS Click driver.
 */
#define SMARTUPS_CHGR_TO_LDO                    0x00
#define SMARTUPS_CHGR_TO_BUCK                   0x80
#define SMARTUPS_CHGR_TO_MASK                   0x80
#define SMARTUPS_BUCK_SS_DISABLE                0x00
#define SMARTUPS_BUCK_SS_6_5KHZ                 0x08
#define SMARTUPS_BUCK_SS_3_2KHZ                 0x10
#define SMARTUPS_BUCK_SS_1_6KHZ                 0x18
#define SMARTUPS_BUCK_SS_MASK                   0x18
#define SMARTUPS_BUB_TER_DISABLE                0x00
#define SMARTUPS_BUB_TER_ENABLE                 0x04
#define SMARTUPS_BUB_TER_MASK                   0x04
#define SMARTUPS_CHG_TEM_CURRENT_10PCT          0x00
#define SMARTUPS_CHG_TEM_CURRENT_20PCT          0x02
#define SMARTUPS_CHG_TEM_CURRENT_MASK           0x02

/**
 * @brief Smart UPS CHGR_SET4 register setting.
 * @details Specified setting for CHGR_SET4 register of Smart UPS Click driver.
 */
#define SMARTUPS_SAFT_TIMER_EN_DISABLE          0x00
#define SMARTUPS_SAFT_TIMER_EN_ENABLE           0x80
#define SMARTUPS_SAFT_TIMER_EN_MASK             0x80
#define SMARTUPS_SAFT_TIMER_5H                  0x00
#define SMARTUPS_SAFT_TIMER_10H                 0x40
#define SMARTUPS_SAFT_TIMER_MASK                0x40

/**
 * @brief Smart UPS CHGR_STATUS register setting.
 * @details Specified setting for CHGR_STATUS register of Smart UPS Click driver.
 */
#define SMARTUPS_CHGR_STATUS_MODE_PRE           0x80
#define SMARTUPS_CHGR_STATUS_MODE_CC            0x40
#define SMARTUPS_CHGR_STATUS_MODE_CV            0x20
#define SMARTUPS_CHGR_STATUS_MODE_DONE          0x10
#define SMARTUPS_CHGR_STATUS_ALRT_DONE          0x08

/**
 * @brief Smart UPS SOH_SET1 register setting.
 * @details Specified setting for SOH_SET1 register of Smart UPS Click driver.
 */
#define SMARTUPS_SOH_I_0A                       0x00
#define SMARTUPS_SOH_I_100MA                    0x20
#define SMARTUPS_SOH_I_200MA                    0x40
#define SMARTUPS_SOH_I_300MA                    0x60
#define SMARTUPS_SOH_I_500MA                    0x80
#define SMARTUPS_SOH_I_800MA                    0xA0
#define SMARTUPS_SOH_I_1A                       0xC0
#define SMARTUPS_SOH_I_1A5                      0xE0
#define SMARTUPS_SOH_I_MASK                     0xE0

/**
 * @brief Smart UPS SOH_SET2 register setting.
 * @details Specified setting for SOH_SET2 register of Smart UPS Click driver.
 */
#define SMARTUPS_AVI_I_RATIO_X0P5               0x00
#define SMARTUPS_AVI_I_RATIO_X1                 0x40
#define SMARTUPS_AVI_I_RATIO_X2                 0x80
#define SMARTUPS_AVI_I_RATIO_MASK               0xC0
#define SMARTUPS_AVI_V_RATIO_X0P25              0x00
#define SMARTUPS_AVI_V_RATIO_X0P5               0x10
#define SMARTUPS_AVI_V_RATIO_X1                 0x20
#define SMARTUPS_AVI_V_RATIO_MASK               0x30
#define SMARTUPS_SOH_AVI_EN_DISABLE             0x00
#define SMARTUPS_SOH_AVI_EN_VOLTAGE             0x01
#define SMARTUPS_SOH_AVI_EN_CURRENT             0x02
#define SMARTUPS_SOH_AVI_EN_TEMPERATURE         0x03
#define SMARTUPS_SOH_AVI_EN_MASK                0x03

/**
 * @brief Smart UPS CONTROL_STATUS register setting.
 * @details Specified setting for CONTROL_STATUS register of Smart UPS Click driver.
 */
#define SMARTUPS_BST_EN_DISABLE                 0x00
#define SMARTUPS_BST_EN_ENABLE                  0x80
#define SMARTUPS_BST_EN_MASK                    0x80
#define SMARTUPS_CHGR_SOH_EN_DISABLE            0x00
#define SMARTUPS_CHGR_SOH_EN_CHARGER            0x20
#define SMARTUPS_CHGR_SOH_EN_SOH                0x40
#define SMARTUPS_CHGR_SOH_EN_MASK               0x60
#define SMARTUPS_STATUS_ALRT_BST_ACTIVE         0x10
#define SMARTUPS_STATUS_BST_ACTIVE              0x08
#define SMARTUPS_STATUS_CHGR_ACTIVE             0x04
#define SMARTUPS_STATUS_SOH_ACTIVE              0x02
#define SMARTUPS_STATUS_STANDBY_ACTIVE          0x01

/**
 * @brief Smart UPS FAULT_CONDITION register setting.
 * @details Specified setting for FAULT_CONDITION register of Smart UPS Click driver.
 */
#define SMARTUPS_FAULT_SYSTEM_OVP               0x80
#define SMARTUPS_FAULT_TS_FAULT                 0x40
#define SMARTUPS_FAULT_BUB_SHORT                0x20
#define SMARTUPS_FAULT_TIMER_FAULT              0x10
#define SMARTUPS_FAULT_BUB_OVP                  0x08
#define SMARTUPS_FAULT_THRM_SD                  0x04

/**
 * @brief Smart UPS STATUS_PIN_SET register setting.
 * @details Specified setting for STATUS_PIN_SET register of Smart UPS Click driver.
 */
#define SMARTUPS_INC_BST                        0x80
#define SMARTUPS_INC_ABST                       0x40
#define SMARTUPS_INC_ADN                        0x20
#define SMARTUPS_INC_TSD                        0x10
#define SMARTUPS_INC_TSFAULT                    0x08
#define SMARTUPS_STATUS_OR_DRV_STATUS           0x00
#define SMARTUPS_STATUS_OR_DRV_DRV              0x04
#define SMARTUPS_STATUS_OR_DRV_MASK             0x04
#define SMARTUPS_DRV_CONTROL_AUTO               0x00
#define SMARTUPS_DRV_CONTROL_MANUAL             0x02
#define SMARTUPS_DRV_CONTROL_MASK               0x02
#define SMARTUPS_DRV_OUT_OFF                    0x00
#define SMARTUPS_DRV_OUT_ON                     0x01
#define SMARTUPS_DRV_OUT_MASK                   0x01

/**
 * @brief Smart UPS chip ID value setting.
 * @details Specified setting for chip ID value of Smart UPS Click driver.
 */
#define SMARTUPS_CHIP_ID                        0x30

/**
 * @brief Smart UPS I2C data length setting.
 * @details Specified setting for I2C data length of Smart UPS Click driver.
 */
#define SMARTUPS_REG_DATA_LEN                   2

/**
 * @brief Smart UPS health measurement setting.
 * @details Specified settings for health measurement of Smart UPS Click driver.
 */
#define SMARTUPS_SOH_DISCHARGE_CNT              5
#define SMARTUPS_SOH_SETTLE_CNT                 8
#define SMARTUPS_SOH_AVI_CURR_DIV               2.0
#define SMARTUPS_SOH_CURRENT_MIN_A              0.01
#define SMARTUPS_OHM_TO_MILLIOHM                1000.0

/**
 * @brief Smart UPS default ADC samples number for averaging.
 * @details Specified default ADC samples number for averaging of Smart UPS Click driver.
 */
#define SMARTUPS_NUM_CONVERSIONS                200

/**
 * @brief Smart UPS ADC setting.
 * @details Specified settings for ADC of Smart UPS Click driver.
 */
#define SMARTUPS_ADC_RESOLUTION                 0x0FFF
#define SMARTUPS_ADC_DATA_LEN                   2
#define SMARTUPS_VREF_3V3                       3.3
#define SMARTUPS_VREF_5V                        5.0
#define SMARTUPS_VREF                           SMARTUPS_VREF_3V3

/**
 * @brief Smart UPS timeout setting.
 * @details Specified settings for timeout of Smart UPS Click driver.
 */
#define SMARTUPS_TIMEOUT_MS                     2000

/**
 * @brief Smart UPS device address setting.
 * @details Specified setting for device slave address selection of
 * Smart UPS Click driver.
 */
#define SMARTUPS_DEVICE_ADDRESS                 0x31
#define SMARTUPS_ADC_DEVICE_ADDRESS             0x4D

/*! @} */ // smartups_set

/**
 * @defgroup smartups_map Smart UPS MikroBUS Map
 * @brief MikroBUS pin mapping of Smart UPS Click driver.
 */

/**
 * @addtogroup smartups_map
 * @{
 */

/**
 * @brief MikroBUS pin mapping.
 * @details Mapping pins of Smart UPS Click to the selected MikroBUS.
 */
#define SMARTUPS_MAP_MIKROBUS( cfg, mikrobus ) \
    cfg.an  = MIKROBUS( mikrobus, MIKROBUS_AN ); \
    cfg.scl = MIKROBUS( mikrobus, MIKROBUS_SCL ); \
    cfg.sda = MIKROBUS( mikrobus, MIKROBUS_SDA ); \
    cfg.enc = MIKROBUS( mikrobus, MIKROBUS_RST ); \
    cfg.enb = MIKROBUS( mikrobus, MIKROBUS_PWM ); \
    cfg.ind = MIKROBUS( mikrobus, MIKROBUS_INT )

/*! @} */ // smartups_map
/*! @} */ // smartups

/**
 * @brief Smart UPS Click driver selector.
 * @details Selects target driver interface of Smart UPS Click driver.
 */
typedef enum
{
    SMARTUPS_DRV_SEL_ADC,                           /**< ADC driver descriptor. */
    SMARTUPS_DRV_SEL_I2C                            /**< I2C driver descriptor. */

} smartups_drv_t;

/**
 * @brief Smart UPS Click context object.
 * @details Context object definition of Smart UPS Click driver.
 */
typedef struct
{
    digital_out_t enc;                              /**< Charger enable pin(active high). */
    digital_out_t enb;                              /**< Boost enable pin(active high). */

    digital_in_t ind;                               /**< Status pin. */

    analog_in_t  adc;                               /**< ADC module object. */
    i2c_master_t i2c;                               /**< I2C driver object. */

    uint8_t      dev_address;                       /**< Device slave address (used for I2C driver). */
    uint8_t      adc_address;                       /**< On-board ADC slave address (used for I2C driver). */
    float        vref;                              /**< ADC reference voltage. */
    smartups_drv_t drv_sel;                         /**< Master driver interface selector. */

} smartups_t;

/**
 * @brief Smart UPS Click configuration object.
 * @details Configuration object definition of Smart UPS Click driver.
 */
typedef struct
{
    pin_name_t an;                                  /**< Analog pin descriptor. */
    pin_name_t scl;                                 /**< Clock pin descriptor for I2C driver. */
    pin_name_t sda;                                 /**< Bidirectional data pin descriptor for I2C driver. */
    pin_name_t enc;                                 /**< Charger enable pin descriptor. */
    pin_name_t enb;                                 /**< Boost enable pin descriptor. */
    pin_name_t ind;                                 /**< Status pin descriptor. */

    analog_in_resolution_t resolution;              /**< ADC resolution. */
    float                  vref;                    /**< ADC reference voltage. */
    
    uint32_t               i2c_speed;               /**< I2C serial speed. */
    uint8_t                dev_address;             /**< Device I2C slave address. */
    uint8_t                adc_address;             /**< On-board ADC I2C slave address. */
    
    smartups_drv_t drv_sel;                         /**< Master driver interface selector. */

} smartups_cfg_t;

/**
 * @brief Smart UPS Click return value data.
 * @details Predefined enum values for driver return values.
 */
typedef enum
{
    SMARTUPS_OK = 0,
    SMARTUPS_ERROR = -1

} smartups_return_value_t;

/*!
 * @addtogroup smartups Smart UPS Click Driver
 * @brief API for configuring and manipulating Smart UPS Click driver.
 * @{
 */

/**
 * @brief Smart UPS configuration object setup function.
 * @details This function initializes Click configuration structure to initial
 * values.
 * @param[out] cfg : Click configuration structure.
 * See #smartups_cfg_t object definition for detailed explanation.
 * @return Nothing.
 * @note The all used pins will be set to unconnected state.
 */
void smartups_cfg_setup ( smartups_cfg_t *cfg );

/**
 * @brief Smart UPS driver interface setup function.
 * @details This function sets a serial driver interface which will be used
 * further in the Click driver.
 * @param[out] cfg : Click configuration structure.
 * See #smartups_cfg_t object definition for detailed explanation.
 * @param[in] drv_sel : Driver interface selection.
 * See #smartups_drv_t object definition for detailed explanation.
 * @return Nothing.
 * @note This driver selection should be called before init function to configure
 * the driver to work with the serial interface which is consistent with the
 * real state of the hardware. If this function is not called, the default
 * driver interface will be set.
 */
void smartups_drv_interface_sel ( smartups_cfg_t *cfg, smartups_drv_t drv_sel );

/**
 * @brief Smart UPS initialization function.
 * @details This function initializes all necessary pins and peripherals used
 * for this Click board.
 * @param[out] ctx : Click context object.
 * See #smartups_t object definition for detailed explanation.
 * @param[in] cfg : Click configuration structure.
 * See #smartups_cfg_t object definition for detailed explanation.
 * @return @li @c  0 - Success,
 *         @li @c -1 - Error.
 * See #err_t definition for detailed explanation.
 * @note None.
 */
err_t smartups_init ( smartups_t *ctx, smartups_cfg_t *cfg );

/**
 * @brief Smart UPS default configuration function.
 * @details This function executes a default configuration of Smart UPS
 * Click board.
 * @param[in] ctx : Click context object.
 * See #smartups_t object definition for detailed explanation.
 * @return @li @c  0 - Success,
 *         @li @c -1 - Error.
 * See #err_t definition for detailed explanation.
 * @note This function can consist any necessary configuration or setting to put
 * device into operating mode.
 */
err_t smartups_default_cfg ( smartups_t *ctx );

/**
 * @brief Smart UPS write register function.
 * @details This function writes a single byte to the selected device register.
 * @param[in] ctx : Click context object.
 * See #smartups_t object definition for detailed explanation.
 * @param[in] reg : Register address.
 * @param[in] data_in : Data byte to be written.
 * @return @li @c  0 - Success,
 *         @li @c -1 - Error.
 * See #err_t definition for detailed explanation.
 * @note None.
 */
err_t smartups_write_reg ( smartups_t *ctx, uint8_t reg, uint8_t data_in );

/**
 * @brief Smart UPS read register function.
 * @details This function reads a single byte from the selected device register.
 * @param[in] ctx : Click context object.
 * See #smartups_t object definition for detailed explanation.
 * @param[in] reg : Register address.
 * @param[out] data_out : Pointer to the output data byte.
 * @return @li @c  0 - Success,
 *         @li @c -1 - Error.
 * See #err_t definition for detailed explanation.
 * @note None.
 */
err_t smartups_read_reg ( smartups_t *ctx, uint8_t reg, uint8_t *data_out );

/**
 * @brief Smart UPS read raw ADC value function.
 * @details This function reads raw ADC value.
 * @param[in] ctx : Click context object.
 * See #smartups_t object definition for detailed explanation.
 * @param[out] raw_adc : Output ADC result.
 * @return @li @c  0 - Success,
 *         @li @c -1 - Error.
 * See #err_t definition for detailed explanation.
 * @note None.
 */
err_t smartups_read_raw_adc ( smartups_t *ctx, uint16_t *raw_adc );

/**
 * @brief Smart UPS read voltage level function.
 * @details This function reads raw ADC value and converts it to proportional voltage level.
 * @param[in] ctx : Click context object.
 * See #smartups_t object definition for detailed explanation.
 * @param[out] voltage : Output voltage level [V].
 * @return @li @c  0 - Success,
 *         @li @c -1 - Error.
 * See #err_t definition for detailed explanation.
 * @note The conversion to voltage depends on the entered reference voltage.
 */
err_t smartups_read_voltage ( smartups_t *ctx, float *voltage );

/**
 * @brief Smart UPS read average voltage level function.
 * @details This function reads a desired number of ADC samples and calculates the average voltage level.
 * @param[in] ctx : Click context object.
 * See #smartups_t object definition for detailed explanation.
 * @param[in] num_conv : Number of ADC samples.
 * @param[out] voltage_avg : Average output voltage level [V].
 * @return @li @c  0 - Success,
 *         @li @c -1 - Error.
 * See #err_t definition for detailed explanation.
 * @note The conversion to voltage depends on the entered reference voltage.
 */
err_t smartups_read_voltage_avg ( smartups_t *ctx, uint16_t num_conv, float *voltage_avg );

/**
 * @brief Smart UPS set vref function.
 * @details This function sets the voltage reference for Smart UPS Click driver.
 * @param[in] ctx : Click context object.
 * See #smartups_t object definition for detailed explanation.
 * @param[in] vref : Reference voltage (volts).
 * @return @li @c  0 - Success,
 *         @li @c -1 - Error.
 * See #err_t definition for detailed explanation.
 * @note The default voltage reference set with @b smartups_init is defined in SMARTUPS_VREF.
 */
err_t smartups_set_vref ( smartups_t *ctx, float vref );

/**
 * @brief Smart UPS enable boost function.
 * @details This function enables the boost function by setting the ENB pin to high logic level.
 * @param[in] ctx : Click context object.
 * See #smartups_t object definition for detailed explanation.
 * @return Nothing.
 * @note None.
 */
void smartups_enable_boost ( smartups_t *ctx );

/**
 * @brief Smart UPS disable boost function.
 * @details This function disables the boost function by setting the ENB pin to low logic level.
 * @param[in] ctx : Click context object.
 * See #smartups_t object definition for detailed explanation.
 * @return Nothing.
 * @note None.
 */
void smartups_disable_boost ( smartups_t *ctx );

/**
 * @brief Smart UPS enable charger function.
 * @details This function enables the charger and SOH functions by setting the ENC pin
 * to high logic level.
 * @param[in] ctx : Click context object.
 * See #smartups_t object definition for detailed explanation.
 * @return Nothing.
 * @note None.
 */
void smartups_enable_charger ( smartups_t *ctx );

/**
 * @brief Smart UPS disable charger function.
 * @details This function disables the charger and SOH functions by setting the ENC pin
 * to low logic level.
 * @param[in] ctx : Click context object.
 * See #smartups_t object definition for detailed explanation.
 * @return Nothing.
 * @note None.
 */
void smartups_disable_charger ( smartups_t *ctx );

/**
 * @brief Smart UPS get IND pin function.
 * @details This function returns the IND pin logic state.
 * @param[in] ctx : Click context object.
 * See #smartups_t object definition for detailed explanation.
 * @return IND pin logic state.
 * @note None.
 */
uint8_t smartups_get_ind_pin ( smartups_t *ctx );

/**
 * @brief Smart UPS measure ESR function.
 * @details This function measures the internal resistance of the back-up battery.
 * @param[in] ctx : Click context object.
 * See #smartups_t object definition for detailed explanation.
 * @param[out] esr : Internal resistance of the back-up battery [mOhm].
 * @return @li @c  0 - Success,
 *         @li @c -1 - Error.
 * See #err_t definition for detailed explanation.
 * @note This function follows the TI procedure for calculating impedance 
 * of back up battery, datasheet page 43.
 */
err_t smartups_measure_esr ( smartups_t *ctx, float *esr );

#ifdef __cplusplus
}
#endif
#endif // SMARTUPS_H

/*! @} */ // smartups

// ------------------------------------------------------------------------ END
