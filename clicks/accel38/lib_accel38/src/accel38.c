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
 * @file accel38.c
 * @brief Accel 38 Click Driver.
 */

#include "accel38.h"

/**
 * @brief Dummy data.
 * @details Definition of dummy data.
 */
#define DUMMY             0x00

/**
 * @brief Accel 38 I2C writing function.
 * @details This function writes a desired number of data bytes starting from
 * the selected register by using I2C serial interface.
 * @param[in] ctx : Click context object.
 * See #accel38_t object definition for detailed explanation.
 * @param[in] reg : Start register address.
 * @param[in] data_in : Data to be written.
 * @param[in] len : Number of bytes to be written.
 * @return @li @c  0 - Success,
 *         @li @c -1 - Error.
 * See #err_t definition for detailed explanation.
 * @note None.
 */
static err_t accel38_i2c_write ( accel38_t *ctx, uint8_t reg, uint8_t *data_in, uint8_t len );

/**
 * @brief Accel 38 I2C reading function.
 * @details This function reads a desired number of data bytes starting from
 * the selected register by using I2C serial interface.
 * @param[in] ctx : Click context object.
 * See #accel38_t object definition for detailed explanation.
 * @param[in] reg : Start register address.
 * @param[out] data_out : Output read data.
 * @param[in] len : Number of bytes to be read.
 * @return @li @c  0 - Success,
 *         @li @c -1 - Error.
 * See #err_t definition for detailed explanation.
 * @note None.
 */
static err_t accel38_i2c_read ( accel38_t *ctx, uint8_t reg, uint8_t *data_out, uint8_t len );

/**
 * @brief Accel 38 SPI writing function.
 * @details This function writes a desired number of data bytes starting from
 * the selected register by using SPI serial interface.
 * @param[in] ctx : Click context object.
 * See #accel38_t object definition for detailed explanation.
 * @param[in] reg : Start register address.
 * @param[in] data_in : Data to be written.
 * @param[in] len : Number of bytes to be written.
 * @return @li @c  0 - Success,
 *         @li @c -1 - Error.
 * See #err_t definition for detailed explanation.
 * @note None.
 */
static err_t accel38_spi_write ( accel38_t *ctx, uint8_t reg, uint8_t *data_in, uint8_t len );

/**
 * @brief Accel 38 SPI reading function.
 * @details This function reads a desired number of data bytes starting from
 * the selected register by using SPI serial interface.
 * @param[in] ctx : Click context object.
 * See #accel38_t object definition for detailed explanation.
 * @param[in] reg : Start register address.
 * @param[out] data_out : Output read data.
 * @param[in] len : Number of bytes to be read.
 * @return @li @c  0 - Success,
 *         @li @c -1 - Error.
 * See #err_t definition for detailed explanation.
 * @note None.
 */
static err_t accel38_spi_read ( accel38_t *ctx, uint8_t reg, uint8_t *data_out, uint8_t len );

void accel38_cfg_setup ( accel38_cfg_t *cfg ) 
{
    cfg->scl  = HAL_PIN_NC;
    cfg->sda  = HAL_PIN_NC;
    cfg->sck  = HAL_PIN_NC;
    cfg->miso = HAL_PIN_NC;
    cfg->mosi = HAL_PIN_NC;
    cfg->cs   = HAL_PIN_NC;
    cfg->it1  = HAL_PIN_NC;
    cfg->it0  = HAL_PIN_NC;

    cfg->i2c_speed   = I2C_MASTER_SPEED_STANDARD;
    cfg->i2c_address = ACCEL38_DEVICE_ADDRESS;

    cfg->spi_speed   = 100000;
    cfg->spi_mode    = SPI_MASTER_MODE_3;
    cfg->cs_polarity = SPI_MASTER_CHIP_SELECT_POLARITY_ACTIVE_LOW;

    cfg->drv_sel = ACCEL38_DRV_SEL_I2C;
}

void accel38_drv_interface_sel ( accel38_cfg_t *cfg, accel38_drv_t drv_sel ) 
{
    cfg->drv_sel = drv_sel;
}

err_t accel38_init ( accel38_t *ctx, accel38_cfg_t *cfg ) 
{
    ctx->drv_sel = cfg->drv_sel;

    if ( ACCEL38_DRV_SEL_I2C == ctx->drv_sel ) 
    {
        i2c_master_config_t i2c_cfg;

        i2c_master_configure_default( &i2c_cfg );

        i2c_cfg.scl = cfg->scl;
        i2c_cfg.sda = cfg->sda;

        ctx->slave_address = cfg->i2c_address;

        if ( I2C_MASTER_ERROR == i2c_master_open( &ctx->i2c, &i2c_cfg ) ) 
        {
            return I2C_MASTER_ERROR;
        }

        if ( I2C_MASTER_ERROR == i2c_master_set_slave_address( &ctx->i2c, ctx->slave_address ) ) 
        {
            return I2C_MASTER_ERROR;
        }

        if ( I2C_MASTER_ERROR == i2c_master_set_speed( &ctx->i2c, cfg->i2c_speed ) ) 
        {
            return I2C_MASTER_ERROR;
        }

        ctx->read_f  = accel38_i2c_read;
        ctx->write_f = accel38_i2c_write;
    } 
    else 
    {
        spi_master_config_t spi_cfg;

        spi_master_configure_default( &spi_cfg );

        spi_cfg.sck  = cfg->sck;
        spi_cfg.miso = cfg->miso;
        spi_cfg.mosi = cfg->mosi;

        ctx->chip_select = cfg->cs;

        if ( SPI_MASTER_ERROR == spi_master_open( &ctx->spi, &spi_cfg ) ) 
        {
            return SPI_MASTER_ERROR;
        }

        if ( SPI_MASTER_ERROR == spi_master_set_default_write_data( &ctx->spi, DUMMY ) ) 
        {
            return SPI_MASTER_ERROR;
        }

        if ( SPI_MASTER_ERROR == spi_master_set_mode( &ctx->spi, cfg->spi_mode ) ) 
        {
            return SPI_MASTER_ERROR;
        }

        if ( SPI_MASTER_ERROR == spi_master_set_speed( &ctx->spi, cfg->spi_speed ) ) 
        {
            return SPI_MASTER_ERROR;
        }

        spi_master_set_chip_select_polarity( cfg->cs_polarity );
        spi_master_deselect_device( ctx->chip_select );

        ctx->read_f  = accel38_spi_read;
        ctx->write_f = accel38_spi_write;
    }

    digital_in_init( &ctx->it1, cfg->it1 );
    digital_in_init( &ctx->it0, cfg->it0 );

    Delay_100ms( );

    return ACCEL38_OK;
}

err_t accel38_default_cfg ( accel38_t *ctx ) 
{
    err_t error_flag = ACCEL38_OK;

    /* Check communication by reading the Device_ID register (0x0F) */
    if ( ACCEL38_ERROR == accel38_check_communication( ctx ) )
    {
        return ACCEL38_ERROR;
    }

    /* Perform software reset if communication is ok */
    if ( ACCEL38_ERROR == accel38_sw_reset( ctx ) )
    {
        return ACCEL38_ERROR;
    }

    /*
     * CTRL_2 register (0x21):
     *
     *  - bit[3] = 1 -> Output registers are not updated until both MSB and LSB are read.
     *  - bit[2] = 1 -> Enable register address automatic increment.
     */
    error_flag |= accel38_write_reg( ctx, ACCEL38_REG_CTRL_2,
                                          ACCEL38_CTRL_2_BDU |
                                          ACCEL38_CTRL_2_IF_ADD_INC );

    /*
     * CTRL_6 register (0x25):
     *
     *  - bits[7:6] = 00 -> Bandwidth set to ODR/2.
     *  - bits[5:4] = 00 -> Full scale set to +/-2g.
     *  - bit[3]    = 0  -> Low-pass filter path selected.
     *  - bit[2]    = 1  -> Low noise configuration enabled.
     */
    error_flag |= accel38_write_reg( ctx, ACCEL38_REG_CTRL_6,
                                          ACCEL38_CTRL_6_BW_FILT_ODR_2 |
                                          ACCEL38_CTRL_6_FS_2G |
                                          ACCEL38_CTRL_6_LOW_NOISE );

    /* Update cached sensitivity for +/-2g full scale => 0.061 mg/LSB */
    ctx->accel_sens = ACCEL38_ACCEL_SENS_2G;

    /*
     * CTRL_4 register (0x23):
     *
     *  - bit[0] = 1 -> Data-ready signal routed to the INT_0 pin (IT0).
     */
    error_flag |= accel38_write_reg( ctx, ACCEL38_REG_CTRL_4, ACCEL38_CTRL_4_INT0_DRDY );

    /*
     * CTRL_1 register (0x20):
     *
     *  - bits[7:4] = 0100 -> Output data rate set to 50 Hz.
     *  - bits[3:2] = 01   -> High performance mode (14-bit resolution).
     *  - bits[1:0] = 00   -> LP_MODE, applies only to normal/low power mode selection.
     *
     * Written last since it takes the device out of power-down mode and starts the measurement.
     */
    error_flag |= accel38_write_reg( ctx, ACCEL38_REG_CTRL_1,
                                          ACCEL38_CTRL_1_ODR_50HZ |
                                          ACCEL38_CTRL_1_MODE_HIGH_PERF );

    return error_flag;
}

err_t accel38_write_reg ( accel38_t *ctx, uint8_t reg, uint8_t data_in ) 
{
    return accel38_write_regs( ctx, reg, &data_in, 1 );
}

err_t accel38_write_regs ( accel38_t *ctx, uint8_t reg, uint8_t *data_in, uint8_t len ) 
{
    /*
     * Writing to reserved registers (0x10 - 0x1F) is not allowed, it will 
     * casue permanent damage to the sensor (user manual page 65).
     */
    if ( ( ACCEL38_REG_RESERVED_END >= reg ) && ( ACCEL38_REG_RESERVED_START <= ( reg + len - 1 ) ) )
    {
        return ACCEL38_ERROR;
    }
    return ctx->write_f( ctx, reg, data_in, len );
}

err_t accel38_read_reg ( accel38_t *ctx, uint8_t reg, uint8_t *data_out ) 
{
    return accel38_read_regs( ctx, reg, data_out, 1 );
}

err_t accel38_read_regs ( accel38_t *ctx, uint8_t reg, uint8_t *data_out, uint8_t len ) 
{
    return ctx->read_f( ctx, reg, data_out, len );
}

err_t accel38_check_communication ( accel38_t *ctx )
{
    uint8_t device_id = 0;

    /* Device_ID register (0x0F) holds the fixed value 0x44 */
    if ( ACCEL38_OK == accel38_read_reg( ctx, ACCEL38_REG_DEVICE_ID, &device_id ) )
    {
        if ( ACCEL38_DEVICE_ID == device_id )
        {
            return ACCEL38_OK;
        }
    }
    return ACCEL38_ERROR;
}

err_t accel38_sw_reset ( accel38_t *ctx )
{
    err_t error_flag = ACCEL38_OK;
    uint8_t reg_data = 0;
    uint8_t timeout_cnt = ACCEL38_TIMEOUT_MS;

    /* CTRL_2 bit[6] = 1 -> Reset all control registers to their default values */
    error_flag |= accel38_write_reg( ctx, ACCEL38_REG_CTRL_2, ACCEL38_CTRL_2_SOFT_RESET );
    Delay_1ms( );

    /* Wait until the SOFT_RESET bit is cleared by the device */
    do
    {
        error_flag |= accel38_read_reg( ctx, ACCEL38_REG_CTRL_2, &reg_data );
        Delay_1ms( );
        timeout_cnt--;
    }
    while ( ( reg_data & ACCEL38_CTRL_2_SOFT_RESET ) && ( timeout_cnt ) );

    if ( ( ACCEL38_OK != error_flag ) || ( reg_data & ACCEL38_CTRL_2_SOFT_RESET ) )
    {
        return ACCEL38_ERROR;
    }

    /*
     * CTRL_2 register (0x21):
     *
     *  - bit[7] = 1 -> Re-boot, trimming parameters are reloaded from non-volatile memory.
     *  - bit[2] = 1 -> Enable automatic register address increment.
     */
    error_flag |= accel38_write_reg( ctx, ACCEL38_REG_CTRL_2,
                                          ACCEL38_CTRL_2_BOOT |
                                          ACCEL38_CTRL_2_IF_ADD_INC );
    Delay_100ms( );

    /* Wait until the BOOT bit is cleared by the device */
    timeout_cnt = ACCEL38_TIMEOUT_MS;
    do
    {
        error_flag |= accel38_read_reg( ctx, ACCEL38_REG_CTRL_2, &reg_data );
        Delay_1ms( );
        timeout_cnt--;
    }
    while ( ( reg_data & ACCEL38_CTRL_2_BOOT ) && ( timeout_cnt ) );

    if ( ( ACCEL38_OK != error_flag ) || ( reg_data & ACCEL38_CTRL_2_BOOT ) )
    {
        return ACCEL38_ERROR;
    }

    return ACCEL38_OK;
}

err_t accel38_get_accel ( accel38_t *ctx, accel38_axes_t *accel )
{
    err_t error_flag = ACCEL38_OK;
    uint8_t data_buf[ ACCEL38_ACCEL_DATA_LEN ] = { 0 };
    int16_t raw_data = 0;

    if ( NULL == accel )
    {
        return ACCEL38_ERROR;
    }

    /*
     * Burst read bytes:
     *
     *  - data_buf[ 0 ] = X_OUT_L (0x28)
     *  - data_buf[ 1 ] = X_OUT_H (0x29)
     *  - data_buf[ 2 ] = Y_OUT_L (0x2A)
     *  - data_buf[ 3 ] = Y_OUT_H (0x2B)
     *  - data_buf[ 4 ] = Z_OUT_L (0x2C)
     *  - data_buf[ 5 ] = Z_OUT_H (0x2D)
     * 
     * Output data is a 16-bit left-aligned two's complement value:
     *  - Data[13:6] = MSB_reg[7:0]
     *  - Data[5:0]  = LSB_reg[7:2]
     * 
     * Reading the output registers clears the data-ready signal.
     */
    error_flag = accel38_read_regs( ctx, ACCEL38_REG_X_OUT_L, data_buf, ACCEL38_ACCEL_DATA_LEN );
    if ( ACCEL38_OK == error_flag )
    {
        /* X axis */
        raw_data = ( int16_t ) ( ( ( uint16_t ) data_buf[ 1 ] << 8 ) | data_buf[ 0 ] );
        accel->x = ( float ) raw_data * ctx->accel_sens / ACCEL38_MG_TO_G;

        /* Y axis */
        raw_data = ( int16_t ) ( ( ( uint16_t ) data_buf[ 3 ] << 8 ) | data_buf[ 2 ] );
        accel->y = ( float ) raw_data * ctx->accel_sens / ACCEL38_MG_TO_G;

        /* Z axis */
        raw_data = ( int16_t ) ( ( ( uint16_t ) data_buf[ 5 ] << 8 ) | data_buf[ 4 ] );
        accel->z = ( float ) raw_data * ctx->accel_sens / ACCEL38_MG_TO_G;
    }

    return error_flag;
}

err_t accel38_get_temp ( accel38_t *ctx, float *temp )
{
    err_t error_flag = ACCEL38_OK;
    uint8_t data_buf[ ACCEL38_TEMP_DATA_LEN ] = { 0 };
    int16_t raw_data = 0;

    if ( NULL == temp )
    {
        return ACCEL38_ERROR;
    }

    /*
     * Burst read 2 bytes:
     *
     * 12-bit left-aligned two's complement value, 1/16 degC/LSB, 0 LSB at 25 degC
     * (user manual page 13).
     *  - data_buf[ 0 ] = T_OUT_L (0x0D)
     *  - data_buf[ 1 ] = T_OUT_H (0x0E)
     */
    error_flag = accel38_read_regs( ctx, ACCEL38_REG_T_OUT_L, data_buf, ACCEL38_TEMP_DATA_LEN );
    if ( ACCEL38_OK == error_flag )
    {

        raw_data = ( int16_t ) ( ( ( uint16_t ) data_buf[ 1 ] << 8 ) | data_buf[ 0 ] );
        *temp = ( float ) raw_data / ACCEL38_TEMP_SENS + ACCEL38_TEMP_OFFSET;
    }

    return error_flag;
}

uint8_t accel38_get_it0_pin ( accel38_t *ctx )
{
    return digital_in_read( &ctx->it0 );
}

uint8_t accel38_get_it1_pin ( accel38_t *ctx )
{
    return digital_in_read( &ctx->it1 );
}

static err_t accel38_i2c_write ( accel38_t *ctx, uint8_t reg, uint8_t *data_in, uint8_t len ) 
{
    /* Write frame : S | sl_addr + W | A | reg | A | data0 | A | ... dataN | A | P */
    uint8_t data_buf[ 256 ] = { 0 };
    data_buf[ 0 ] = reg;
    for ( uint8_t cnt = 0; cnt < len; cnt++ ) 
    {
        data_buf[ cnt + 1 ] = data_in[ cnt ];
    }
    return i2c_master_write( &ctx->i2c, data_buf, len + 1 );
}

static err_t accel38_i2c_read ( accel38_t *ctx, uint8_t reg, uint8_t *data_out, uint8_t len ) 
{
    /* Read frame : S | sl_addr + W | A | reg | A | Sr | sl_addr + R | A | data0 | A | ... dataN | NA | P */
    return i2c_master_write_then_read( &ctx->i2c, &reg, 1, data_out, len );
}

static err_t accel38_spi_write ( accel38_t *ctx, uint8_t reg, uint8_t *data_in, uint8_t len ) 
{
    /* Write frame : CS low | 0 + A[6:0] | data0 | ... dataN | CS high */
    uint8_t data_buf[ 256 ] = { 0 };
    data_buf[ 0 ] = reg & ACCEL38_SPI_WRITE_MASK;
    for ( uint8_t cnt = 0; cnt < len; cnt++ )
    {
        data_buf[ cnt + 1 ] = data_in[ cnt ];
    }
    spi_master_select_device( ctx->chip_select );
    err_t error_flag = spi_master_write( &ctx->spi, data_buf, len + 1 );
    spi_master_deselect_device( ctx->chip_select );
    return error_flag;
}

static err_t accel38_spi_read ( accel38_t *ctx, uint8_t reg, uint8_t *data_out, uint8_t len ) 
{
    /* Read frame : CS low | 1 + A[6:0] | data0 | ... dataN | CS high */
    uint8_t reg_adr = reg | ACCEL38_SPI_READ_MASK;
    spi_master_select_device( ctx->chip_select );
    err_t error_flag = spi_master_write_then_read( &ctx->spi, &reg_adr, 1, data_out, len );
    spi_master_deselect_device( ctx->chip_select );
    return error_flag;
}

// ------------------------------------------------------------------------ END
