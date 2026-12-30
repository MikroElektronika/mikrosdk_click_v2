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
 * @file optoencoder7.c
 * @brief Opto Encoder 7 Click Driver.
 */

#include "optoencoder7.h"

void optoencoder7_cfg_setup ( optoencoder7_cfg_t *cfg )
{
    cfg->an  = HAL_PIN_NC;
    cfg->scl = HAL_PIN_NC;
    cfg->sda = HAL_PIN_NC;
    cfg->pwm = HAL_PIN_NC;

    cfg->resolution  = ANALOG_IN_RESOLUTION_DEFAULT; /*< Should leave this by default for portability purposes. 
                                                         Different MCU's have different resolutions. 
                                                         Change only if necessary.*/
    cfg->i2c_speed   = I2C_MASTER_SPEED_FULL;
    cfg->i2c_address = OPTOENCODER7_DEVICE_ADDRESS;
    cfg->vref        = OPTOENCODER7_VREF;
    cfg->drv_sel     = OPTOENCODER7_DRV_SEL_I2C;
}

void optoencoder7_drv_interface_sel ( optoencoder7_cfg_t *cfg, optoencoder7_drv_t drv_sel ) 
{
    cfg->drv_sel = drv_sel;
}

err_t optoencoder7_init ( optoencoder7_t *ctx, optoencoder7_cfg_t *cfg ) 
{
    ctx->drv_sel = cfg->drv_sel;
    ctx->vref = cfg->vref;

    if ( OPTOENCODER7_DRV_SEL_I2C == ctx->drv_sel ) 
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
    }
    else
    {
        analog_in_config_t adc_cfg;

        analog_in_configure_default( &adc_cfg );

        adc_cfg.input_pin = cfg->an;

        if ( ADC_ERROR == analog_in_open( &ctx->adc, &adc_cfg ) ) 
        {
            return ADC_ERROR;
        }

        if ( ADC_ERROR == analog_in_set_vref_value( &ctx->adc, cfg->vref ) ) 
        {
            return ADC_ERROR;
        }

        if ( ADC_ERROR == analog_in_set_resolution( &ctx->adc, cfg->resolution ) ) 
        {
            return ADC_ERROR;
        }
    }

    digital_out_init( &ctx->pwm, cfg->pwm );

    return OPTOENCODER7_OK;
}

err_t optoencoder7_default_cfg ( optoencoder7_t *ctx ) 
{
    err_t error_flag = OPTOENCODER7_OK;
    uint16_t raw_adc = 0;
    
    // Keep the emitter off while the interface and ADC conversion are checked.
    optoencoder7_disable_emitter( ctx );
    if ( ( ( OPTOENCODER7_DRV_SEL_I2C != ctx->drv_sel ) && ( OPTOENCODER7_DRV_SEL_ADC != ctx->drv_sel ) ) ||
         !( ( ctx->vref > 0.0f ) && ( ctx->vref <= OPTOENCODER7_VREF_MAX ) ) )
    {
        error_flag = OPTOENCODER7_ERROR;
    }
    if ( OPTOENCODER7_OK == error_flag )
    {
        // The MCP3221 has no registers to configure; verify a conversion read instead.
        error_flag = optoencoder7_read_raw_adc( ctx, &raw_adc );
    }

    return error_flag;
}

void optoencoder7_enable_emitter ( optoencoder7_t *ctx )
{
    digital_out_high( &ctx->pwm );
}

void optoencoder7_disable_emitter ( optoencoder7_t *ctx )
{
    digital_out_low( &ctx->pwm );
}

err_t optoencoder7_read_raw_adc ( optoencoder7_t *ctx, uint16_t *raw_adc ) 
{
    if ( OPTOENCODER7_DRV_SEL_I2C == ctx->drv_sel ) 
    {
        uint8_t rx_buf[ 2 ] = { 0 };
        err_t err_flag = i2c_master_read( &ctx->i2c, rx_buf, 2 );
        *raw_adc = ( ( ( uint16_t ) rx_buf[ 0 ] << 8 ) | ( rx_buf[ 1 ] & 0xFF ) ) & OPTOENCODER7_ADC_RESOLUTION;
        return err_flag;
    }
    else
    {
        return analog_in_read( &ctx->adc, raw_adc );
    }
}

err_t optoencoder7_read_voltage ( optoencoder7_t *ctx, float *voltage ) 
{
    if ( OPTOENCODER7_DRV_SEL_I2C == ctx->drv_sel ) 
    {
        uint16_t raw_adc = 0;
        err_t err_flag = optoencoder7_read_raw_adc( ctx, &raw_adc );
        *voltage = ( float ) raw_adc * ( ctx->vref / ( float ) OPTOENCODER7_ADC_RESOLUTION );
        return err_flag;
    }
    else
    {
        return analog_in_read_voltage( &ctx->adc, voltage );
    }
}

err_t optoencoder7_read_reflection ( optoencoder7_t *ctx, float *reflection )
{
    err_t error_flag = OPTOENCODER7_ERROR;
    float voltage_off = 0.0f;
    float voltage_on = 0.0f;

    if ( 0 != reflection )
    {
        optoencoder7_disable_emitter( ctx );
        // Let the C2-coupled output return to its baseline before each pulse.
        Delay_1ms( );
        error_flag = optoencoder7_read_voltage( ctx, &voltage_off );
        if ( OPTOENCODER7_OK == error_flag )
        {
            optoencoder7_enable_emitter( ctx );
            // Sample the reflected-light transient before the AC-coupled signal decays.
            Delay_50us( );
            error_flag = optoencoder7_read_voltage( ctx, &voltage_on );
        }
    }

    // Always attempt to turn the emitter off, including after an ADC read error.
    optoencoder7_disable_emitter( ctx );
    if ( OPTOENCODER7_OK == error_flag )
    {
        if ( voltage_on > voltage_off )
        {
            *reflection = voltage_on - voltage_off;
        }
        else
        {
            *reflection = 0.0f;
        }
    }

    return error_flag;
}

err_t optoencoder7_set_vref ( optoencoder7_t *ctx, float vref ) 
{
    ctx->vref = vref;
    if ( OPTOENCODER7_DRV_SEL_I2C == ctx->drv_sel ) 
    {
        return OPTOENCODER7_OK;
    }
    else
    {
        return analog_in_set_vref_value( &ctx->adc, vref );
    }
}

// ------------------------------------------------------------------------- END
