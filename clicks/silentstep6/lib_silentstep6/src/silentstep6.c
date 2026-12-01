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
 * @file silentstep6.c
 * @brief Silent Step 6 Click Driver.
 */

#include "silentstep6.h"

/**
 * @brief Dummy data.
 * @details Definition of dummy data.
 */
#define DUMMY             0x00

/**
 * @brief Silent Step 6 expander output update function.
 * @details This function changes selected output bits while preserving other pins.
 * @param[in] ctx : Click context object.
 * See #silentstep6_t object definition for detailed explanation.
 * @param[in] mask : Output bits to update.
 * @param[in] value : New levels in the selected bit positions.
 * @return @li @c  0 - Success,
 *         @li @c -1 - Error.
 * See #err_t definition for detailed explanation.
 * @note Configuration changes require the bridge to be disabled.
 */
static err_t silentstep6_update_exp ( silentstep6_t *ctx, uint8_t mask, uint8_t value );

/**
 * @brief Set delay for controlling motor speed.
 * @details This function sets a delay between toggling the step pin.
 * @param[in] speed_macro : Speed macro for selecting the delay length.
 * @return Nothing.
 * @note Fixed delay functions keep timing compatible with mikroC targets.
 */
static void silentstep6_speed_delay ( uint8_t speed_macro );

void silentstep6_cfg_setup ( silentstep6_cfg_t *cfg ) 
{
    cfg->scl  = HAL_PIN_NC;
    cfg->sda  = HAL_PIN_NC;
    cfg->sck  = HAL_PIN_NC;
    cfg->miso = HAL_PIN_NC;
    cfg->mosi = HAL_PIN_NC;
    cfg->cs   = HAL_PIN_NC;
    cfg->dir  = HAL_PIN_NC;
    cfg->rst  = HAL_PIN_NC;
    cfg->step = HAL_PIN_NC;
    cfg->int_pin = HAL_PIN_NC;

    cfg->i2c_speed   = I2C_MASTER_SPEED_STANDARD;
    cfg->i2c_address = SILENTSTEP6_DEVICE_ADDRESS_A1A0_11;

    cfg->spi_speed   = 1000000;
    cfg->spi_mode    = SPI_MASTER_MODE_0;
    cfg->cs_polarity = SPI_MASTER_CHIP_SELECT_POLARITY_ACTIVE_LOW;
}

err_t silentstep6_init ( silentstep6_t *ctx, silentstep6_cfg_t *cfg ) 
{
    i2c_master_config_t i2c_cfg;
    spi_master_config_t spi_cfg;
    err_t error_flag = SILENTSTEP6_OK;

    i2c_master_configure_default( &i2c_cfg );

    i2c_cfg.scl = cfg->scl;
    i2c_cfg.sda = cfg->sda;

    ctx->slave_address = cfg->i2c_address;

    if ( I2C_MASTER_ERROR == i2c_master_open( &ctx->i2c, &i2c_cfg ) )
    {
        error_flag = SILENTSTEP6_ERROR;
    }
    if ( SILENTSTEP6_OK == error_flag )
    {
        if ( I2C_MASTER_ERROR == i2c_master_set_slave_address( &ctx->i2c, ctx->slave_address ) )
        {
            error_flag = SILENTSTEP6_ERROR;
        }
    }
    if ( SILENTSTEP6_OK == error_flag )
    {
        if ( I2C_MASTER_ERROR == i2c_master_set_speed( &ctx->i2c, cfg->i2c_speed ) )
        {
            error_flag = SILENTSTEP6_ERROR;
        }
    }

    spi_master_configure_default( &spi_cfg );

    spi_cfg.sck  = cfg->sck;
    spi_cfg.miso = cfg->miso;
    spi_cfg.mosi = cfg->mosi;

    ctx->chip_select = cfg->cs;

    if ( SILENTSTEP6_OK == error_flag )
    {
        if ( SPI_MASTER_ERROR == spi_master_open( &ctx->spi, &spi_cfg ) )
        {
            error_flag = SILENTSTEP6_ERROR;
        }
    }
    if ( SILENTSTEP6_OK == error_flag )
    {
        if ( SPI_MASTER_ERROR == spi_master_set_default_write_data( &ctx->spi, DUMMY ) )
        {
            error_flag = SILENTSTEP6_ERROR;
        }
    }
    if ( SILENTSTEP6_OK == error_flag )
    {
        if ( SPI_MASTER_ERROR == spi_master_set_mode( &ctx->spi, cfg->spi_mode ) )
        {
            error_flag = SILENTSTEP6_ERROR;
        }
    }
    if ( SILENTSTEP6_OK == error_flag )
    {
        if ( SPI_MASTER_ERROR == spi_master_set_speed( &ctx->spi, cfg->spi_speed ) )
        {
            error_flag = SILENTSTEP6_ERROR;
        }
    }
    if ( SILENTSTEP6_OK == error_flag )
    {
        spi_master_set_chip_select_polarity( cfg->cs_polarity );
        spi_master_deselect_device( ctx->chip_select );

        error_flag = digital_out_init( &ctx->dir, cfg->dir );
    }
    if ( SILENTSTEP6_OK == error_flag )
    {
        digital_out_low( &ctx->dir );
        error_flag = digital_out_init( &ctx->rst, cfg->rst );
    }
    if ( SILENTSTEP6_OK == error_flag )
    {
        // Keep the expander out of reset after GPIO initialization.
        digital_out_high( &ctx->rst );
        error_flag = digital_out_init( &ctx->step, cfg->step );
    }
    if ( SILENTSTEP6_OK == error_flag )
    {
        digital_out_low( &ctx->step );
        error_flag = digital_in_init( &ctx->int_pin, cfg->int_pin );
    }

    return error_flag;
}

err_t silentstep6_default_cfg ( silentstep6_t *ctx )
{
    err_t error_flag;

    silentstep6_reset_exp( ctx );
    silentstep6_set_direction( ctx, SILENTSTEP6_DIR_CW );
    silentstep6_set_step_pin( ctx, SILENTSTEP6_PIN_STATE_LOW );

    // Configure port expander and GPIO pins with the motor disabled and asleep.
    error_flag = silentstep6_write_exp_reg( ctx, SILENTSTEP6_EXP_REG_OUTPUT,
                                            SILENTSTEP6_EXP_DEFAULT_OUTPUT );
    if ( SILENTSTEP6_OK == error_flag )
    {
        error_flag = silentstep6_write_exp_reg( ctx, SILENTSTEP6_EXP_REG_POLARITY, 0 );
    }
    if ( SILENTSTEP6_OK == error_flag )
    {
        error_flag = silentstep6_write_exp_reg( ctx, SILENTSTEP6_EXP_REG_CONFIG,
                                                SILENTSTEP6_EXP_DEFAULT_CONFIG );
    }
    if ( SILENTSTEP6_OK == error_flag )
    {
        // Apply the current range before the TMC2211 reads its settings at wake-up.
        error_flag = silentstep6_set_run_current ( ctx, SILENTSTEP6_IRUN_DEFAULT );
    }
    if ( SILENTSTEP6_OK == error_flag )
    {
        // Connect the rheostat terminals; the single-channel part ignores upper bits.
        error_flag = silentstep6_write_reg( ctx, SILENTSTEP6_REG_TCON, SILENTSTEP6_TCON_DEFAULT );
    }
    if ( SILENTSTEP6_OK == error_flag )
    {
        // Readback in set_wiper checks the SPI path before the motor can be enabled.
        error_flag = silentstep6_set_wiper( ctx, SILENTSTEP6_WIPER_DEFAULT );
    }
    if ( SILENTSTEP6_OK == error_flag )
    {
        error_flag = silentstep6_set_chopper_mode( ctx, SILENTSTEP6_CHOPPER_STEALTHCHOP );
    }
    if ( SILENTSTEP6_OK == error_flag )
    {
        error_flag = silentstep6_set_sleep_pin( ctx, SILENTSTEP6_PIN_STATE_HIGH );   
    }
    if ( SILENTSTEP6_OK != error_flag )
    {
        // Reset releases nEN to the TMC2211 pullup if configuration could not finish.
        silentstep6_reset_exp( ctx );
    }

    return error_flag;
}

err_t silentstep6_write_reg ( silentstep6_t *ctx, uint8_t reg, uint16_t data_in )
{
    uint8_t tx_buf[ 2 ];
    uint8_t rx_buf[ 2 ];
    err_t error_flag = SILENTSTEP6_ERROR;

    if ( ( ( SILENTSTEP6_REG_WIPER == reg ) && ( data_in <= SILENTSTEP6_WIPER_MAX ) ) ||
         ( ( SILENTSTEP6_REG_TCON == reg ) && ( data_in <= 0xFF ) ) )
    {
        // The ninth data bit shares the command byte; keep CS low for all 16 clocks.
        tx_buf[ 0 ] = ( reg << SILENTSTEP6_SPI_ADDRESS_SHIFT ) | SILENTSTEP6_SPI_CMD_WRITE |
                       ( uint8_t ) ( data_in >> 8 );
        tx_buf[ 1 ] = ( uint8_t ) data_in;
        spi_master_select_device( ctx->chip_select );
        error_flag = spi_master_transfer( &ctx->spi, tx_buf, rx_buf, 2 );
        spi_master_deselect_device( ctx->chip_select );
        if ( ( SILENTSTEP6_OK == error_flag ) && !( rx_buf[ 0 ] & SILENTSTEP6_SPI_CMD_VALID ) )
        {
            error_flag = SILENTSTEP6_ERROR;
        }
    }

    return error_flag;
}

err_t silentstep6_read_reg ( silentstep6_t *ctx, uint8_t reg, uint16_t *data_out )
{
    uint8_t tx_buf[ 2 ];
    uint8_t rx_buf[ 2 ];
    err_t error_flag = SILENTSTEP6_ERROR;

    if ( data_out && ( ( SILENTSTEP6_REG_WIPER == reg ) ||
                      ( SILENTSTEP6_REG_TCON == reg ) || ( SILENTSTEP6_REG_STATUS == reg ) ) )
    {
        tx_buf[ 0 ] = ( reg << SILENTSTEP6_SPI_ADDRESS_SHIFT ) | SILENTSTEP6_SPI_CMD_READ;
        tx_buf[ 1 ] = DUMMY;
        spi_master_select_device( ctx->chip_select );
        error_flag = spi_master_transfer( &ctx->spi, tx_buf, rx_buf, 2 );
        spi_master_deselect_device( ctx->chip_select );
        if ( SILENTSTEP6_OK == error_flag )
        {
            if ( rx_buf[ 0 ] & SILENTSTEP6_SPI_CMD_VALID )
            {
                // D8 arrives during the command byte, so a separate read would lose it.
                *data_out = ( ( ( uint16_t ) rx_buf[ 0 ] << 8 ) | rx_buf[ 1 ] ) &
                              SILENTSTEP6_SPI_DATA_MASK;
            }
            else
            {
                error_flag = SILENTSTEP6_ERROR;
            }
        }
    }

    return error_flag;
}

err_t silentstep6_write_exp_reg ( silentstep6_t *ctx, uint8_t reg, uint8_t data_in )
{
    uint8_t data_buf[ 2 ];
    err_t error_flag = SILENTSTEP6_ERROR;

    if ( ( reg >= SILENTSTEP6_EXP_REG_OUTPUT ) && ( reg <= SILENTSTEP6_EXP_REG_CONFIG ) )
    {
        data_buf[ 0 ] = reg;
        data_buf[ 1 ] = data_in;
        error_flag = i2c_master_write( &ctx->i2c, data_buf, 2 );
    }

    return error_flag;
}

err_t silentstep6_read_exp_reg ( silentstep6_t *ctx, uint8_t reg, uint8_t *data_out )
{
    err_t error_flag = SILENTSTEP6_ERROR;

    if ( data_out && ( reg <= SILENTSTEP6_EXP_REG_CONFIG ) )
    {
        error_flag = i2c_master_write_then_read( &ctx->i2c, &reg, 1, data_out, 1 );
    }

    return error_flag;
}

err_t silentstep6_get_sleep_pin ( silentstep6_t *ctx, uint8_t *state )
{
    uint8_t reg_data;
    err_t error_flag = SILENTSTEP6_ERROR;

    if ( state )
    {
        error_flag = silentstep6_read_exp_reg( ctx, SILENTSTEP6_EXP_REG_OUTPUT, &reg_data );
        if ( SILENTSTEP6_OK == error_flag )
        {
            *state = ( reg_data & SILENTSTEP6_EXP_PIN_SLEEP ) >> SILENTSTEP6_SLEEP_SHIFT;
        }
    }

    return error_flag;
}

err_t silentstep6_set_sleep_pin ( silentstep6_t *ctx, uint8_t state )
{
    err_t error_flag = SILENTSTEP6_ERROR;

    if ( state <= SILENTSTEP6_PIN_STATE_HIGH )
    {
        error_flag = silentstep6_disable_device( ctx );
        if ( SILENTSTEP6_OK == error_flag )
        {
            error_flag = silentstep6_update_exp( ctx, SILENTSTEP6_EXP_PIN_SLEEP,
                                                 state << SILENTSTEP6_SLEEP_SHIFT );
        }
        if ( SILENTSTEP6_OK == error_flag )
        {
            if ( SILENTSTEP6_PIN_STATE_HIGH == state )
            {
                // The specified wake-up time is 2.5 ms; allow supply startup to complete.
                Delay_10ms( );
            }
            else
            {
                // Hold SLEEPN low longer than the 30 us reset pulse requirement.
                Delay_1ms( );
            }
        }
    }

    return error_flag;
}

err_t silentstep6_get_drv_en_pin ( silentstep6_t *ctx, uint8_t *state )
{
    uint8_t reg_data;
    err_t error_flag = SILENTSTEP6_ERROR;

    if ( state )
    {
        error_flag = silentstep6_read_exp_reg( ctx, SILENTSTEP6_EXP_REG_OUTPUT, &reg_data );
        if ( SILENTSTEP6_OK == error_flag )
        {
            *state = ( reg_data & SILENTSTEP6_EXP_PIN_DRV_EN ) >> SILENTSTEP6_DRV_EN_SHIFT;
        }
    }

    return error_flag;
}

err_t silentstep6_set_drv_en_pin ( silentstep6_t *ctx, uint8_t state )
{
    err_t error_flag = SILENTSTEP6_ERROR;

    if ( state <= SILENTSTEP6_PIN_STATE_HIGH )
    {
        error_flag = silentstep6_update_exp( ctx, SILENTSTEP6_EXP_PIN_DRV_EN,
                                             state << SILENTSTEP6_DRV_EN_SHIFT );
    }

    return error_flag;
}

err_t silentstep6_enable_device ( silentstep6_t *ctx )
{
    uint8_t state;
    err_t error_flag = silentstep6_get_sleep_pin ( ctx, &state );

    if ( SILENTSTEP6_OK == error_flag )
    {
        if ( SILENTSTEP6_PIN_STATE_HIGH == state )
        {
            error_flag = silentstep6_set_drv_en_pin ( ctx, SILENTSTEP6_PIN_STATE_LOW );
            if ( SILENTSTEP6_OK == error_flag )
            {
                // Energize the stationary motor before the first StealthChop2 step.
                Delay_100ms ( );
            }
        }
        else
        {
            error_flag = SILENTSTEP6_ERROR;
        }
    }

    if ( SILENTSTEP6_OK != error_flag )
    {
        // Release the motor if an enable transaction fails.
        if ( SILENTSTEP6_OK != silentstep6_disable_device( ctx ) )
        {
            silentstep6_reset_exp( ctx );
        }
    }

    return error_flag;
}

err_t silentstep6_disable_device ( silentstep6_t *ctx )
{
    return silentstep6_set_drv_en_pin( ctx, SILENTSTEP6_PIN_STATE_HIGH );
}

void silentstep6_set_direction ( silentstep6_t *ctx, uint8_t dir )
{
    digital_out_write( &ctx->dir, dir );
    Delay_1us( );
}

void silentstep6_switch_direction ( silentstep6_t *ctx )
{
    digital_out_toggle( &ctx->dir );
    Delay_1us( );
}

void silentstep6_reset_exp ( silentstep6_t *ctx )
{
    digital_out_low( &ctx->step );
    digital_out_low( &ctx->rst );
    Delay_1ms( );
    digital_out_high( &ctx->rst );
    Delay_1ms( );
}

void silentstep6_set_rst_pin ( silentstep6_t *ctx, uint8_t state )
{
    digital_out_write( &ctx->rst, state );
}

uint8_t silentstep6_get_int_pin ( silentstep6_t *ctx )
{
    return digital_in_read( &ctx->int_pin );
}

void silentstep6_set_step_pin ( silentstep6_t *ctx, uint8_t state )
{
    digital_out_write( &ctx->step, state );
}

err_t silentstep6_set_step_res ( silentstep6_t *ctx, uint8_t mres )
{
    err_t error_flag = SILENTSTEP6_ERROR;

    if ( mres <= SILENTSTEP6_MRES_64 )
    {
        error_flag = silentstep6_update_exp( ctx, SILENTSTEP6_MRES_MASK, mres );
    }

    return error_flag;
}

err_t silentstep6_set_run_current ( silentstep6_t *ctx, uint8_t irun )
{
    err_t error_flag = SILENTSTEP6_ERROR;

    if ( irun <= SILENTSTEP6_IRUN_3A )
    {
        error_flag = silentstep6_update_exp( ctx, SILENTSTEP6_IRUN_MASK,
                                             irun << SILENTSTEP6_IRUN_SHIFT );
    }

    return error_flag;
}

err_t silentstep6_set_chopper_mode ( silentstep6_t *ctx, uint8_t mode )
{
    err_t error_flag = SILENTSTEP6_ERROR;

    if ( mode <= SILENTSTEP6_CHOPPER_STEALTHCHOP )
    {
        error_flag = silentstep6_update_exp( ctx, SILENTSTEP6_EXP_PIN_CFG5,
                                             mode << SILENTSTEP6_CHOPPER_SHIFT );
    }

    return error_flag;
}

err_t silentstep6_set_wiper ( silentstep6_t *ctx, uint16_t wiper )
{
    uint8_t state;
    uint16_t read_back;
    err_t error_flag = SILENTSTEP6_ERROR;

    if ( wiper <= SILENTSTEP6_WIPER_MAX )
    {
        error_flag = silentstep6_get_drv_en_pin( ctx, &state );
        if ( ( SILENTSTEP6_OK == error_flag ) && ( SILENTSTEP6_PIN_STATE_LOW == state ) )
        {
            error_flag = SILENTSTEP6_ERROR;
        }
        if ( SILENTSTEP6_OK == error_flag )
        {
            error_flag = silentstep6_write_reg( ctx, SILENTSTEP6_REG_WIPER, wiper );
        }
        if ( SILENTSTEP6_OK == error_flag )
        {
            error_flag = silentstep6_get_wiper( ctx, &read_back );
        }
        if ( ( SILENTSTEP6_OK == error_flag ) && ( read_back != wiper ) )
        {
            error_flag = SILENTSTEP6_ERROR;
        }
    }

    return error_flag;
}

err_t silentstep6_get_wiper ( silentstep6_t *ctx, uint16_t *wiper )
{
    return silentstep6_read_reg( ctx, SILENTSTEP6_REG_WIPER, wiper );
}

err_t silentstep6_drive_motor ( silentstep6_t *ctx, uint32_t steps, uint8_t speed )
{
    uint32_t cnt;
    err_t error_flag = SILENTSTEP6_ERROR;

    if ( steps && ( speed <= SILENTSTEP6_SPEED_VERY_FAST ) )
    {
        silentstep6_set_step_pin( ctx, SILENTSTEP6_PIN_STATE_LOW );
        error_flag = silentstep6_enable_device( ctx );
        if ( SILENTSTEP6_OK == error_flag )
        {
            // One rising STEP edge commands one microstep at the selected resolution.
            for ( cnt = 0; cnt < steps; cnt++ )
            {
                silentstep6_set_step_pin( ctx, SILENTSTEP6_PIN_STATE_HIGH );
                silentstep6_speed_delay( speed );
                silentstep6_set_step_pin( ctx, SILENTSTEP6_PIN_STATE_LOW );
                silentstep6_speed_delay( speed );
            }
            error_flag = silentstep6_disable_device( ctx );
            if ( SILENTSTEP6_OK != error_flag )
            {
                // Reset releases the bridge even if I2C cannot disable it.
                silentstep6_reset_exp( ctx );
            }
        }
    }

    return error_flag;
}

static err_t silentstep6_update_exp ( silentstep6_t *ctx, uint8_t mask, uint8_t value )
{
    uint8_t reg_data;
    err_t error_flag = silentstep6_read_exp_reg( ctx, SILENTSTEP6_EXP_REG_OUTPUT, &reg_data );

    if ( SILENTSTEP6_OK == error_flag )
    {
        // Configuration pins must not change while the bridge is driving the motor.
        if ( ( mask & SILENTSTEP6_EXP_CFG_MASK ) && !( reg_data & SILENTSTEP6_EXP_PIN_DRV_EN ) )
        {
            error_flag = SILENTSTEP6_ERROR;
        }
        else if ( ( reg_data & mask ) != ( value & mask ) )
        {
            // Preserve unrelated outputs and skip writes when the setting is unchanged.
            reg_data = ( reg_data & ~mask ) | ( value & mask );
            error_flag = silentstep6_write_exp_reg( ctx, SILENTSTEP6_EXP_REG_OUTPUT, reg_data );
        }
    }

    return error_flag;
}

static void silentstep6_speed_delay ( uint8_t speed_macro )
{
    switch ( speed_macro )
    {
        case SILENTSTEP6_SPEED_VERY_SLOW:
        {
            Delay_5ms( );
            break;
        }
        case SILENTSTEP6_SPEED_SLOW:
        {
            Delay_1ms( );
            Delay_1ms( );
            Delay_500us( );
            break;
        }
        case SILENTSTEP6_SPEED_MEDIUM:
        {
            Delay_1ms( );
            break;
        }
        case SILENTSTEP6_SPEED_FAST:
        {
            Delay_500us( );
            break;
        }
        case SILENTSTEP6_SPEED_VERY_FAST:
        {
            Delay_50us( );
            Delay_50us( );
            Delay_50us( );
            Delay_50us( );
            Delay_50us( );
            break;
        }
        default:
        {
            Delay_1ms( );
            break;
        }
    }
}

// ------------------------------------------------------------------------ END
