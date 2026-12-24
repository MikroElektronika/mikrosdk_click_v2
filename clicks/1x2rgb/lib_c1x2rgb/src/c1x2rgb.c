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
 * @file c1x2rgb.c
 * @brief 1x2 RGB Click Driver.
 */

#include "c1x2rgb.h"

void c1x2rgb_cfg_setup ( c1x2rgb_cfg_t *cfg ) 
{
    // Communication gpio pins
    cfg->scl = HAL_PIN_NC;
    cfg->sda = HAL_PIN_NC;

    // Additional gpio pins
    cfg->sdb = HAL_PIN_NC;
    cfg->clk = HAL_PIN_NC;
    cfg->vbm = HAL_PIN_NC;

    cfg->i2c_speed   = I2C_MASTER_SPEED_STANDARD;
    cfg->i2c_address = C1X2RGB_DEVICE_ADDRESS;
}

err_t c1x2rgb_init ( c1x2rgb_t *ctx, c1x2rgb_cfg_t *cfg ) 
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

    digital_out_init( &ctx->sdb, cfg->sdb );
    digital_out_init( &ctx->clk, cfg->clk );

    digital_in_init( &ctx->vbm, cfg->vbm );

    /* Release device from shutdown mode */
    digital_out_high( &ctx->sdb );
    Delay_100ms( );

    return I2C_MASTER_SUCCESS;
}

err_t c1x2rgb_default_cfg ( c1x2rgb_t *ctx ) 
{
    err_t error_flag = C1X2RGB_OK;
    uint8_t data_buf[ C1X2RGB_PWM_REG_NUM ] = { 0 };

    /* Reset device by writing 0xC5 to the reset register(9Fh) */
    error_flag |= c1x2rgb_write_reg( ctx, C1X2RGB_REG_RESET, C1X2RGB_RESET_KEY );
    Delay_10ms( );

    /*
     * Shutdown Control Register (0x01):
     *
     *  - bit[0]   = 1   -> Normal operation
     *  - bit[1]   = 0   -> Sleep mode disabled
     *  - bits[3:2] = 00 -> 220Hz PWM frequency
     *  - bit[4]   = 0   -> Synchronization clock disabled, CLK pin Hi-Z
     *  - bit[5]   = 1   -> master mode, CLK pin Hi-Z
     *  - bit[6]   = 0   -> 30mA full scale output current
     *  - bit[7]   = 1   -> output current divided by three => improved low current accuracy
     *
     * LCAI limits the full scale current to 10 mA per channel, which is well below
     * the absolute maximum forward current of the green and blue die of the
     * CLV1A-FKB LED (25 mA, LED datasheet page 2).
     */
    error_flag |= c1x2rgb_write_reg( ctx, C1X2RGB_REG_SHUTDOWN_CTRL, 
                                          C1X2RGB_LCAI_ENABLE | 
                                          C1X2RGB_IMAX_30_MA | 
                                          C1X2RGB_MS_MASTER | 
                                          C1X2RGB_SYNC_DISABLE | 
                                          C1X2RGB_PFS_220_HZ | 
                                          C1X2RGB_SLE_DISABLE | 
                                          C1X2RGB_SSD_NORMAL );

    /* Operation Configure Registers (0x04, 0x05):
     *  
     * all six outputs are set to PWM mode.
     */
    error_flag |= c1x2rgb_write_reg( ctx, C1X2RGB_REG_OP_CFG_1, C1X2RGB_OP_CFG_PWM_MODE );
    error_flag |= c1x2rgb_write_reg( ctx, C1X2RGB_REG_OP_CFG_2, C1X2RGB_OP_CFG_PWM_MODE );

    /* Global Current Control Register (0x07):
     *
     * Sets the global current for all six channels:
     *  - IOUT = 30 mA * ( GCC / 64 ) * ( CL / 256 )  peak current
     *  - ILED = IOUT * ( PWM / 4096 )                average current
     * 
     * The 30 mA base is divided by three because LCAI is enabled in 0x01, so the
     * full scale peak current of a channel is 10 mA.
     */
    error_flag |= c1x2rgb_write_reg( ctx, C1X2RGB_REG_GLOBAL_CURRENT, C1X2RGB_GLOBAL_CURRENT_MAX );

    /* OUT1~OUT6 Current Level Registers (0x10-0x15): 
     *
     * Peak current of all six channels is set to the maximum level.
     */
    for ( uint8_t cnt = 0; cnt < C1X2RGB_CL_REG_NUM; cnt++ )
    {
        data_buf[ cnt ] = C1X2RGB_CURRENT_LEVEL_MAX;
    }
    error_flag |= c1x2rgb_write_regs( ctx, C1X2RGB_REG_CL_LED1_GREEN, data_buf, C1X2RGB_CL_REG_NUM );

    /* Color Update Register (0x99):
     *
     * Writing 0xC5 updates the data of current level and color setting registers.
     */
    error_flag |= c1x2rgb_write_reg( ctx, C1X2RGB_REG_COLOR_UPDATE, C1X2RGB_UPDATE_KEY );

    /* PWM Registers (0x40-0x4B): 
     *
     * All channels start at zero duty cycle.
     */
    for ( uint8_t cnt = 0; cnt < C1X2RGB_PWM_REG_NUM; cnt++ )
    {
        data_buf[ cnt ] = 0;
    }
    error_flag |= c1x2rgb_write_regs( ctx, C1X2RGB_REG_PWM_LED1_GREEN_L, data_buf, C1X2RGB_PWM_REG_NUM );                                      

    /* PWM Update Register (0x9A): 
     *
     * Writing 0xC5 updates the data of PWM registers.
     */
    error_flag |= c1x2rgb_write_reg( ctx, C1X2RGB_REG_PWM_UPDATE, C1X2RGB_UPDATE_KEY );

    return error_flag;
}

err_t c1x2rgb_write_reg ( c1x2rgb_t *ctx, uint8_t reg, uint8_t data_in ) 
{
    return c1x2rgb_write_regs( ctx, reg, &data_in, 1 );
}

err_t c1x2rgb_write_regs ( c1x2rgb_t *ctx, uint8_t reg, uint8_t *data_in, uint8_t len ) 
{
    /* S | sl_addr + W | A | reg_addr | A | Data_0 | A | ... | Data_N | A | P */
    uint8_t data_buf[ 256 ] = { 0 };
    data_buf[ 0 ] = reg;
    for ( uint8_t cnt = 0; cnt < len; cnt++ )
    {
        data_buf[ cnt + 1 ] = data_in[ cnt ];
    }
    return i2c_master_write( &ctx->i2c, data_buf, len + 1 );
}

err_t c1x2rgb_read_reg ( c1x2rgb_t *ctx, uint8_t reg, uint8_t *data_out ) 
{
    return c1x2rgb_read_regs( ctx, reg, data_out, 1 );
}

err_t c1x2rgb_read_regs ( c1x2rgb_t *ctx, uint8_t reg, uint8_t *data_out, uint8_t len ) 
{
    /* S | sl_addr + W | A | reg_addr | A | RS | sl_addr + R | A | Data_0 | ... | A | Data_N | NACK | P */
    return i2c_master_write_then_read( &ctx->i2c, &reg, 1, data_out, len );
}

err_t c1x2rgb_set_led_color ( c1x2rgb_t *ctx, uint8_t led_sel, uint16_t red, uint16_t green, uint16_t blue ) 
{
    err_t error_flag = C1X2RGB_OK;
    uint8_t data_buf[ C1X2RGB_PWM_REG_NUM_PER_LED ] = { 0 };
    uint8_t reg = 0;

    if ( ( C1X2RGB_LED_2 < led_sel ) || ( C1X2RGB_PWM_MAX < red ) || 
         ( C1X2RGB_PWM_MAX < green ) || ( C1X2RGB_PWM_MAX < blue ) )
    {
        return C1X2RGB_ERROR;
    }

    /* 
     * LED 1 occupies PWM registers 0x40-0x45
     * LED 2 occupies PWM register 0x46-0x4B
     * 
     * Channel order in each LED : green -> red -> blue
     * Each channel uses two registers, LSB->PWM[7:0] and MSB->PWM[11:8]
     */
    reg = C1X2RGB_REG_PWM_LED1_GREEN_L + ( led_sel * C1X2RGB_PWM_REG_NUM_PER_LED );

    data_buf[ 0 ] = ( uint8_t ) green;
    data_buf[ 1 ] = ( uint8_t ) ( green >> 8 );
    data_buf[ 2 ] = ( uint8_t ) red;
    data_buf[ 3 ] = ( uint8_t ) ( red >> 8 );
    data_buf[ 4 ] = ( uint8_t ) blue;
    data_buf[ 5 ] = ( uint8_t ) ( blue >> 8 );
    error_flag |= c1x2rgb_write_regs( ctx, reg, data_buf, C1X2RGB_PWM_REG_NUM_PER_LED );

    /* PWM Update Register (0x9A): 
     *
     * Writing 0xC5 updates the data of PWM registers and the new duty cycle takes effect.
     */
    error_flag |= c1x2rgb_write_reg( ctx, C1X2RGB_REG_PWM_UPDATE, C1X2RGB_UPDATE_KEY );

    return error_flag;
}

void c1x2rgb_set_clk ( c1x2rgb_t *ctx, uint8_t state )
{
    if ( C1X2RGB_CLK_HIGH == state )
    {
        digital_out_high( &ctx->clk );
    }
    else
    {
        digital_out_low( &ctx->clk );
    }
}

uint8_t c1x2rgb_get_vbm ( c1x2rgb_t *ctx )
{
    return digital_in_read( &ctx->vbm );
}

// ------------------------------------------------------------------------- END
