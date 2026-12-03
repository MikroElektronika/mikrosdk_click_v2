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
 * @file accel38.h
 * @brief This file contains API for Accel 38 Click Driver.
 */

#ifndef ACCEL38_H
#define ACCEL38_H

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
 * @addtogroup accel38 Accel 38 Click Driver
 * @brief API for configuring and manipulating Accel 38 Click driver.
 * @{
 */

/**
 * @defgroup accel38_reg Accel 38 Registers List
 * @brief List of registers of Accel 38 Click driver.
 */

/**
 * @addtogroup accel38_reg
 * @{
 */

/**
 * @brief Accel 38 register list.
 * @details Specified register list of Accel 38 Click driver.
 */
#define ACCEL38_REG_T_OUT_L                     0x0D
#define ACCEL38_REG_T_OUT_H                     0x0E
#define ACCEL38_REG_DEVICE_ID                   0x0F
#define ACCEL38_REG_CTRL_1                      0x20
#define ACCEL38_REG_CTRL_2                      0x21
#define ACCEL38_REG_CTRL_3                      0x22
#define ACCEL38_REG_CTRL_4                      0x23
#define ACCEL38_REG_CTRL_5                      0x24
#define ACCEL38_REG_CTRL_6                      0x25
#define ACCEL38_REG_T_OUT                       0x26
#define ACCEL38_REG_STATUS                      0x27
#define ACCEL38_REG_X_OUT_L                     0x28
#define ACCEL38_REG_X_OUT_H                     0x29
#define ACCEL38_REG_Y_OUT_L                     0x2A
#define ACCEL38_REG_Y_OUT_H                     0x2B
#define ACCEL38_REG_Z_OUT_L                     0x2C
#define ACCEL38_REG_Z_OUT_H                     0x2D
#define ACCEL38_REG_FIFO_CTRL                   0x2E
#define ACCEL38_REG_FIFO_SAMPLES                0x2F
#define ACCEL38_REG_TAP_X_TH                    0x30
#define ACCEL38_REG_TAP_Y_TH                    0x31
#define ACCEL38_REG_TAP_Z_TH                    0x32
#define ACCEL38_REG_INT_DUR                     0x33
#define ACCEL38_REG_WAKE_UP_TH                  0x34
#define ACCEL38_REG_WAKE_UP_DUR                 0x35
#define ACCEL38_REG_FREE_FALL                   0x36
#define ACCEL38_REG_STATUS_DETECT               0x37
#define ACCEL38_REG_WAKE_UP_EVENT               0x38
#define ACCEL38_REG_TAP_EVENT                   0x39
#define ACCEL38_REG_6D_EVENT                    0x3A
#define ACCEL38_REG_ALL_INT_EVENT               0x3B
#define ACCEL38_REG_X_OFS_USR                   0x3C
#define ACCEL38_REG_Y_OFS_USR                   0x3D
#define ACCEL38_REG_Z_OFS_USR                   0x3E
#define ACCEL38_REG_CTRL_7                      0x3F

/*! @} */ // accel38_reg

/**
 * @defgroup accel38_set Accel 38 Registers Settings
 * @brief Settings for registers of Accel 38 Click driver.
 */

/**
 * @addtogroup accel38_set
 * @{
 */

/**
 * @brief Accel 38 reserved register range setting.
 * @details Specified setting for reserved register range of Accel 38 Click driver.
 */
#define ACCEL38_REG_RESERVED_START              0x10
#define ACCEL38_REG_RESERVED_END                0x1F

/**
 * @brief Accel 38 CTRL_1 register setting.
 * @details Specified setting for CTRL_1 register of Accel 38 Click driver.
 */
#define ACCEL38_CTRL_1_ODR_POWER_DOWN           0x00
#define ACCEL38_CTRL_1_ODR_1_6HZ                0x10
#define ACCEL38_CTRL_1_ODR_12_5HZ               0x20
#define ACCEL38_CTRL_1_ODR_25HZ                 0x30
#define ACCEL38_CTRL_1_ODR_50HZ                 0x40
#define ACCEL38_CTRL_1_ODR_100HZ                0x50
#define ACCEL38_CTRL_1_ODR_200HZ                0x60
#define ACCEL38_CTRL_1_ODR_400HZ                0x70
#define ACCEL38_CTRL_1_ODR_800HZ                0x80
#define ACCEL38_CTRL_1_ODR_1600HZ               0x90
#define ACCEL38_CTRL_1_ODR_MASK                 0xF0
#define ACCEL38_CTRL_1_MODE_NORMAL_LP           0x00
#define ACCEL38_CTRL_1_MODE_HIGH_PERF           0x04
#define ACCEL38_CTRL_1_MODE_SINGLE_CONV         0x08
#define ACCEL38_CTRL_1_MODE_MASK                0x0C
#define ACCEL38_CTRL_1_LP_MODE_LOW_POWER        0x00
#define ACCEL38_CTRL_1_LP_MODE_NORMAL           0x02
#define ACCEL38_CTRL_1_LP_MODE_MASK             0x03

/**
 * @brief Accel 38 CTRL_2 register setting.
 * @details Specified setting for CTRL_2 register of Accel 38 Click driver.
 */
#define ACCEL38_CTRL_2_BOOT                     0x80
#define ACCEL38_CTRL_2_SOFT_RESET               0x40
#define ACCEL38_CTRL_2_CS_PU_DISC               0x10
#define ACCEL38_CTRL_2_BDU                      0x08
#define ACCEL38_CTRL_2_IF_ADD_INC               0x04
#define ACCEL38_CTRL_2_I2C_DISABLE              0x02

/**
 * @brief Accel 38 CTRL_4 register setting.
 * @details Specified setting for CTRL_4 register of Accel 38 Click driver.
 */
#define ACCEL38_CTRL_4_INT0_6D                  0x80
#define ACCEL38_CTRL_4_INT0_SINGLE_TAP          0x40
#define ACCEL38_CTRL_4_INT0_WU                  0x20
#define ACCEL38_CTRL_4_INT0_FF                  0x10
#define ACCEL38_CTRL_4_INT0_TAP                 0x08
#define ACCEL38_CTRL_4_INT0_DIFF5               0x04
#define ACCEL38_CTRL_4_INT0_FTH                 0x02
#define ACCEL38_CTRL_4_INT0_DRDY                0x01

/**
 * @brief Accel 38 CTRL_6 register setting.
 * @details Specified setting for CTRL_6 register of Accel 38 Click driver.
 */
#define ACCEL38_CTRL_6_BW_FILT_ODR_2            0x00
#define ACCEL38_CTRL_6_BW_FILT_ODR_4            0x40
#define ACCEL38_CTRL_6_BW_FILT_ODR_10           0x80
#define ACCEL38_CTRL_6_BW_FILT_ODR_20           0xC0
#define ACCEL38_CTRL_6_BW_FILT_MASK             0xC0
#define ACCEL38_CTRL_6_FS_2G                    0x00
#define ACCEL38_CTRL_6_FS_4G                    0x10
#define ACCEL38_CTRL_6_FS_8G                    0x20
#define ACCEL38_CTRL_6_FS_16G                   0x30
#define ACCEL38_CTRL_6_FS_MASK                  0x30
#define ACCEL38_CTRL_6_FDS                      0x08
#define ACCEL38_CTRL_6_LOW_NOISE                0x04

/**
 * @brief Accel 38 device ID setting.
 * @details Specified setting for device ID of Accel 38 Click driver.
 */
#define ACCEL38_DEVICE_ID                       0x44

/**
 * @brief Accel 38 acceleration sensitivity setting.
 * @details Specified setting for acceleration sensitivity of Accel 38 Click driver.
 */
#define ACCEL38_ACCEL_SENS_2G                   0.061f
#define ACCEL38_ACCEL_SENS_4G                   0.122f
#define ACCEL38_ACCEL_SENS_8G                   0.244f
#define ACCEL38_ACCEL_SENS_16G                  0.488f
#define ACCEL38_MG_TO_G                         1000.0f

/**
 * @brief Accel 38 temperature calculation setting.
 * @details Specified setting for temperature calculation of Accel 38 Click driver.
 */
#define ACCEL38_TEMP_SENS                       256.0f
#define ACCEL38_TEMP_OFFSET                     25.0f

/**
 * @brief Accel 38 data length setting.
 * @details Specified setting for data length of Accel 38 Click driver.
 */
#define ACCEL38_ACCEL_DATA_LEN                  6
#define ACCEL38_TEMP_DATA_LEN                   2

/**
 * @brief Accel 38 timeout setting.
 * @details Specified setting for timeout of Accel 38 Click driver.
 */
#define ACCEL38_TIMEOUT_MS                      10

/**
 * @brief Accel 38 SPI read/write mask setting.
 * @details Specified setting for SPI read/write mask of Accel 38 Click driver.
 */
#define ACCEL38_SPI_READ_MASK                   0x80
#define ACCEL38_SPI_WRITE_MASK                  0x7F

/**
 * @brief Accel 38 device address setting.
 * @details Specified setting for device slave address selection of
 * Accel 38 Click driver.
 */
#define ACCEL38_DEVICE_ADDRESS_SA0_GND          0x18
#define ACCEL38_DEVICE_ADDRESS_SA0_VCC          0x19
#define ACCEL38_DEVICE_ADDRESS                  ACCEL38_DEVICE_ADDRESS_SA0_VCC

/**
 * @brief Data sample selection.
 * @details This macro sets data samples for SPI modules.
 * @note Available only on Microchip PIC family devices.
 * This macro will set data sampling for all SPI modules on MCU. 
 * Can be overwritten with @b accel38_init which will set
 * @b SET_SPI_DATA_SAMPLE_MIDDLE by default on the mapped mikrobus.
 */
#define ACCEL38_SET_DATA_SAMPLE_EDGE            SET_SPI_DATA_SAMPLE_EDGE
#define ACCEL38_SET_DATA_SAMPLE_MIDDLE          SET_SPI_DATA_SAMPLE_MIDDLE

/*! @} */ // accel38_set

/**
 * @defgroup accel38_map Accel 38 MikroBUS Map
 * @brief MikroBUS pin mapping of Accel 38 Click driver.
 */

/**
 * @addtogroup accel38_map
 * @{
 */

/**
 * @brief MikroBUS pin mapping.
 * @details Mapping pins of Accel 38 Click to the selected MikroBUS.
 */
#define ACCEL38_MAP_MIKROBUS( cfg, mikrobus ) \
    cfg.scl  = MIKROBUS( mikrobus, MIKROBUS_SCL ); \
    cfg.sda  = MIKROBUS( mikrobus, MIKROBUS_SDA ); \
    cfg.miso = MIKROBUS( mikrobus, MIKROBUS_MISO ); \
    cfg.mosi = MIKROBUS( mikrobus, MIKROBUS_MOSI ); \
    cfg.sck  = MIKROBUS( mikrobus, MIKROBUS_SCK ); \
    cfg.cs   = MIKROBUS( mikrobus, MIKROBUS_CS ); \
    cfg.it1  = MIKROBUS( mikrobus, MIKROBUS_PWM ); \
    cfg.it0  = MIKROBUS( mikrobus, MIKROBUS_INT )

/*! @} */ // accel38_map
/*! @} */ // accel38

/**
 * @brief Accel 38 Click driver selector.
 * @details Selects target driver interface of Accel 38 Click driver.
 */
typedef enum
{
    ACCEL38_DRV_SEL_SPI,                            /**< SPI driver descriptor. */
    ACCEL38_DRV_SEL_I2C                             /**< I2C driver descriptor. */

} accel38_drv_t;

/**
 * @brief Accel 38 Click driver interface.
 * @details Definition of driver interface of Accel 38 Click driver.
 */
struct accel38_s;
typedef err_t ( *accel38_master_io_t )( struct accel38_s*, uint8_t, uint8_t*, uint8_t ); /**< Driver serial interface. */

/**
 * @brief Accel 38 Click context object.
 * @details Context object definition of Accel 38 Click driver.
 */
typedef struct accel38_s
{

    digital_in_t it1;                               /**< INT_1 interrupt pin (active high). */
    digital_in_t it0;                               /**< INT_0 interrupt pin (active high). */

    i2c_master_t i2c;                               /**< I2C driver object. */
    spi_master_t spi;                               /**< SPI driver object. */

    uint8_t      slave_address;                     /**< Device slave address (used for I2C driver). */
    pin_name_t   chip_select;                       /**< Chip select pin descriptor (used for SPI driver). */
    accel38_drv_t drv_sel;                          /**< Master driver interface selector. */

    accel38_master_io_t write_f;                    /**< Master write function. */
    accel38_master_io_t read_f;                     /**< Master read function. */

    float accel_sens;                               /**< Acceleration sensitivity in mg/LSB. */

} accel38_t;

/**
 * @brief Accel 38 Click configuration object.
 * @details Configuration object definition of Accel 38 Click driver.
 */
typedef struct
{
    pin_name_t scl;                                 /**< Clock pin descriptor for I2C driver. */
    pin_name_t sda;                                 /**< Bidirectional data pin descriptor for I2C driver. */
    pin_name_t miso;                                /**< Master input - slave output pin descriptor for SPI driver. */
    pin_name_t mosi;                                /**< Master output - slave input pin descriptor for SPI driver. */
    pin_name_t sck;                                 /**< Clock pin descriptor for SPI driver. */
    pin_name_t cs;                                  /**< Chip select pin descriptor for SPI driver. */
    pin_name_t it1;                                 /**< INT_1 interrupt pin descriptor. */
    pin_name_t it0;                                 /**< INT_0 interrupt pin descriptor. */

    uint32_t   i2c_speed;                           /**< I2C serial speed. */
    uint8_t    i2c_address;                         /**< I2C slave address. */

    uint32_t                          spi_speed;    /**< SPI serial speed. */
    spi_master_mode_t                 spi_mode;     /**< SPI master mode. */
    spi_master_chip_select_polarity_t cs_polarity;  /**< Chip select pin polarity. */

    accel38_drv_t drv_sel;                          /**< Master driver interface selector. */

} accel38_cfg_t;

/**
 * @brief Accel 38 Click axes data structure.
 * @details Axes data object definition of Accel 38 Click driver.
 */
typedef struct
{
    float x;                                        /**< X axis. */
    float y;                                        /**< Y axis. */
    float z;                                        /**< Z axis. */

} accel38_axes_t;

/**
 * @brief Accel 38 Click return value data.
 * @details Predefined enum values for driver return values.
 */
typedef enum
{
    ACCEL38_OK = 0,
    ACCEL38_ERROR = -1

} accel38_return_value_t;

/*!
 * @addtogroup accel38 Accel 38 Click Driver
 * @brief API for configuring and manipulating Accel 38 Click driver.
 * @{
 */

/**
 * @brief Accel 38 configuration object setup function.
 * @details This function initializes Click configuration structure to initial
 * values.
 * @param[out] cfg : Click configuration structure.
 * See #accel38_cfg_t object definition for detailed explanation.
 * @return Nothing.
 * @note The all used pins will be set to unconnected state.
 */
void accel38_cfg_setup ( accel38_cfg_t *cfg );

/**
 * @brief Accel 38 driver interface setup function.
 * @details This function sets a serial driver interface which will be used
 * further in the Click driver.
 * @param[out] cfg : Click configuration structure.
 * See #accel38_cfg_t object definition for detailed explanation.
 * @param[in] drv_sel : Driver interface selection.
 * See #accel38_drv_t object definition for detailed explanation.
 * @return Nothing.
 * @note This driver selection should be called before init function to configure
 * the driver to work with the serial interface which is consistent with the
 * real state of the hardware. If this function is not called, the default
 * driver interface will be set.
 */
void accel38_drv_interface_sel ( accel38_cfg_t *cfg, accel38_drv_t drv_sel );

/**
 * @brief Accel 38 initialization function.
 * @details This function initializes all necessary pins and peripherals used
 * for this Click board.
 * @param[out] ctx : Click context object.
 * See #accel38_t object definition for detailed explanation.
 * @param[in] cfg : Click configuration structure.
 * See #accel38_cfg_t object definition for detailed explanation.
 * @return @li @c  0 - Success,
 *         @li @c -1 - Error.
 * See #err_t definition for detailed explanation.
 * @note None.
 */
err_t accel38_init ( accel38_t *ctx, accel38_cfg_t *cfg );

/**
 * @brief Accel 38 default configuration function.
 * @details This function executes a default configuration of Accel 38
 * Click board.
 * @param[in] ctx : Click context object.
 * See #accel38_t object definition for detailed explanation.
 * @return @li @c  0 - Success,
 *         @li @c -1 - Error.
 * See #err_t definition for detailed explanation.
 * @note This function can consist any necessary configuration or setting to put
 * device into operating mode.
 */
err_t accel38_default_cfg ( accel38_t *ctx );

/**
 * @brief Accel 38 write register function.
 * @details This function writes a single byte of data to the selected register.
 * @param[in] ctx : Click context object.
 * See #accel38_t object definition for detailed explanation.
 * @param[in] reg : Register address.
 * @param[in] data_in : Data to be written.
 * @return @li @c  0 - Success,
 *         @li @c -1 - Error.
 * See #err_t definition for detailed explanation.
 * @note The write is rejected if any of the addressed registers falls within the
 * reserved range 0x10 - 0x1F, since writing to them permanently damages the sensor.
 */
err_t accel38_write_reg ( accel38_t *ctx, uint8_t reg, uint8_t data_in );

/**
 * @brief Accel 38 write registers function.
 * @details This function writes a sequential block of data starting from the selected register.
 * @param[in] ctx : Click context object.
 * See #accel38_t object definition for detailed explanation.
 * @param[in] reg : Start register address.
 * @param[in] data_in : Pointer to the input data buffer.
 * @param[in] len : Number of bytes to be written.
 * @return @li @c  0 - Success,
 *         @li @c -1 - Error.
 * See #err_t definition for detailed explanation.
 * @note The write is rejected if any of the addressed registers falls within the
 * reserved range 0x10 - 0x1F, since writing to them permanently damages the sensor.
 */
err_t accel38_write_regs ( accel38_t *ctx, uint8_t reg, uint8_t *data_in, uint8_t len );

/**
 * @brief Accel 38 read register function.
 * @details This function reads a single byte of data from the selected register.
 * @param[in] ctx : Click context object.
 * See #accel38_t object definition for detailed explanation.
 * @param[in] reg : Register address.
 * @param[out] data_out : Pointer to the output data.
 * @return @li @c  0 - Success,
 *         @li @c -1 - Error.
 * See #err_t definition for detailed explanation.
 * @note None.
 */
err_t accel38_read_reg ( accel38_t *ctx, uint8_t reg, uint8_t *data_out );

/**
 * @brief Accel 38 read registers function.
 * @details This function reads a sequential block of data starting from the selected register.
 * @param[in] ctx : Click context object.
 * See #accel38_t object definition for detailed explanation.
 * @param[in] reg : Start register address.
 * @param[out] data_out : Pointer to the output data buffer.
 * @param[in] len : Number of bytes to be read.
 * @return @li @c  0 - Success,
 *         @li @c -1 - Error.
 * See #err_t definition for detailed explanation.
 * @note None.
 */
err_t accel38_read_regs ( accel38_t *ctx, uint8_t reg, uint8_t *data_out, uint8_t len );

/**
 * @brief Accel 38 check communication function.
 * @details This function checks communication by reading the Device_ID register
 * and comparing it with the expected fixed value.
 * @param[in] ctx : Click context object.
 * See #accel38_t object definition for detailed explanation.
 * @return @li @c  0 - Success,
 *         @li @c -1 - Error.
 * See #err_t definition for detailed explanation.
 * @note None.
 */
err_t accel38_check_communication ( accel38_t *ctx );

/**
 * @brief Accel 38 SW reset function.
 * @details This function performs a soft reset of the control registers followed
 * by a re-boot which reloads the trimming parameters from the NVM.
 * @param[in] ctx : Click context object.
 * See #accel38_t object definition for detailed explanation.
 * @return @li @c  0 - Success,
 *         @li @c -1 - Error.
 * See #err_t definition for detailed explanation.
 * @note None.
 */
err_t accel38_sw_reset ( accel38_t *ctx );

/**
 * @brief Accel 38 get accel function.
 * @details This function reads the X, Y and Z axis acceleration data and converts it to g.
 * @param[in] ctx : Click context object.
 * See #accel38_t object definition for detailed explanation.
 * @param[out] accel : X, Y and Z axis acceleration data in g.
 * See #accel38_axes_t object definition for detailed explanation.
 * @return @li @c  0 - Success,
 *         @li @c -1 - Error.
 * See #err_t definition for detailed explanation.
 * @note None.
 */
err_t accel38_get_accel ( accel38_t *ctx, accel38_axes_t *accel );

/**
 * @brief Accel 38 get temp function.
 * @details This function reads the internal temperature data and converts it to degrees Celsius.
 * @param[in] ctx : Click context object.
 * See #accel38_t object definition for detailed explanation.
 * @param[out] temp : Internal temperature in degrees Celsius.
 * @return @li @c  0 - Success,
 *         @li @c -1 - Error.
 * See #err_t definition for detailed explanation.
 * @note None.
 */
err_t accel38_get_temp ( accel38_t *ctx, float *temp );

/**
 * @brief Accel 38 get IT0 pin function.
 * @details This function returns the logic state of the IT0 pin.
 * @param[in] ctx : Click context object.
 * See #accel38_t object definition for detailed explanation.
 * @return IT0 pin logic state.
 * @note None.
 */
uint8_t accel38_get_it0_pin ( accel38_t *ctx );

/**
 * @brief Accel 38 get IT1 pin function.
 * @details This function returns the logic state of the IT1 pin.
 * @param[in] ctx : Click context object.
 * See #accel38_t object definition for detailed explanation.
 * @return IT1 pin logic state.
 * @note None.
 */
uint8_t accel38_get_it1_pin ( accel38_t *ctx );

#ifdef __cplusplus
}
#endif
#endif // ACCEL38_H

/*! @} */ // accel38

// ------------------------------------------------------------------------ END
