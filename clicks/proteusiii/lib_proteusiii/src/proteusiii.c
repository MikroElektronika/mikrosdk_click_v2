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
 * @file proteusiii.c
 * @brief Proteus-III Click Driver.
 */

#include "proteusiii.h"

/**
 * @brief Proteus-III SPI idle byte.
 * @details Value transmitted while clocking an event from Proteus-III Click.
 */
#define PROTEUSIII_SPI_DUMMY                     0xFF

/**
 * @brief Proteus-III packet header size.
 * @details Number of bytes preceding the payload of a Proteus-III Click packet.
 */
#define PROTEUSIII_HEADER_SIZE                   4

/**
 * @brief Proteus-III packet transfer function.
 * @details This function transfers a command and/or event under one chip select.
 * @param[in] ctx : Click context object.
 * See #proteusiii_t object definition for detailed explanation.
 * @param[in] send_cmd : Send the command packet when nonzero; otherwise read only.
 * @return @li @c 0 - Transfer completed,
 *         @li @c -1 - SPI or packet error.
 * @note A valid event received during a write is retained for the next read.
 * The caller must consume any previously retained event before another transfer.
 */
static err_t proteusiii_transfer ( proteusiii_t *ctx, uint8_t send_cmd );

void proteusiii_cfg_setup ( proteusiii_cfg_t *cfg )
{
    // Communication gpio pins
    cfg->sck  = HAL_PIN_NC;
    cfg->miso = HAL_PIN_NC;
    cfg->mosi = HAL_PIN_NC;
    cfg->cs   = HAL_PIN_NC;

    // Additional gpio pins
    cfg->boot = HAL_PIN_NC;
    cfg->rst = HAL_PIN_NC;
    cfg->int_pin = HAL_PIN_NC;

    cfg->spi_speed   = 100000;
    cfg->spi_mode    = SPI_MASTER_MODE_2;
    cfg->cs_polarity = SPI_MASTER_CHIP_SELECT_POLARITY_ACTIVE_LOW;
}

err_t proteusiii_init ( proteusiii_t *ctx, proteusiii_cfg_t *cfg )
{
    spi_master_config_t spi_cfg;
    err_t error_flag = SPI_MASTER_SUCCESS;

    // Default config
    spi_master_configure_default( &spi_cfg );

    // SPI module config
    spi_cfg.sck  = cfg->sck;
    spi_cfg.miso = cfg->miso;
    spi_cfg.mosi = cfg->mosi;

    ctx->chip_select = cfg->cs;
    ctx->interrupt_pin = cfg->int_pin;

    if ( SPI_MASTER_ERROR == spi_master_open( &ctx->spi, &spi_cfg ) )
    {
        error_flag = SPI_MASTER_ERROR;
    }
    else
    {
        spi_master_set_chip_select_polarity( cfg->cs_polarity );
        spi_master_deselect_device( ctx->chip_select );

        if ( ( SPI_MASTER_ERROR == spi_master_set_default_write_data( &ctx->spi, PROTEUSIII_SPI_DUMMY ) ) ||
             ( SPI_MASTER_ERROR == spi_master_set_mode( &ctx->spi, cfg->spi_mode ) ) ||
             ( SPI_MASTER_ERROR == spi_master_set_speed( &ctx->spi, cfg->spi_speed ) ) )
        {
            error_flag = SPI_MASTER_ERROR;
        }
        else
        {
            // Hold reset until the application is ready to read the startup event.
            digital_out_init( &ctx->rst, cfg->rst );
            digital_out_low( &ctx->rst );
            digital_out_init( &ctx->boot, cfg->boot );
            digital_out_high( &ctx->boot );

            // JP1 selects INT (1-2); the module drives this shared pin while awake.
            digital_in_init( &ctx->int_pin, cfg->int_pin );
            proteusiii_clear_buffers( ctx );
            memset( &ctx->cmd_pkt, 0, sizeof( ctx->cmd_pkt ) );
        }
    }
    return error_flag;
}

void proteusiii_set_rst_pin ( proteusiii_t *ctx, uint8_t state )
{
    digital_out_write ( &ctx->rst, state );
}

void proteusiii_set_boot_pin ( proteusiii_t *ctx, uint8_t state )
{
    digital_out_write ( &ctx->boot, state );
}

uint8_t proteusiii_get_int_pin ( proteusiii_t *ctx )
{
    return digital_in_read ( &ctx->int_pin );
}

err_t proteusiii_reset_device ( proteusiii_t *ctx )
{
    err_t error_flag;
    
    spi_master_deselect_device( ctx->chip_select );
    digital_out_low( &ctx->rst );
    digital_out_high( &ctx->boot );
    digital_in_init( &ctx->int_pin, ctx->interrupt_pin );
    Delay_10ms( );
    proteusiii_clear_buffers( ctx );
    digital_out_high( &ctx->rst );

    // INT and GET_STATE_CNF indicate readiness; no fixed startup delay is needed.
    error_flag = proteusiii_wait_for_event( ctx, PROTEUSIII_CMD_CNF_GET_STATE, PROTEUSIII_WAIT_TIME_1S );
    if ( ctx->evt_pkt.payload_len < 2 )
    {
        error_flag = PROTEUSIII_ERROR;
    }
    return error_flag;
}

err_t proteusiii_wake_up ( proteusiii_t *ctx )
{
    // Only drive the shared line after the module has entered sleep.
    spi_master_deselect_device( ctx->chip_select );
    digital_out_init( &ctx->wup, ctx->interrupt_pin );
    digital_out_low( &ctx->wup );
    Delay_1ms( );
    digital_out_high( &ctx->wup );
    Delay_10ms( ); // The active-high wake pulse must last at least 5 ms.
    digital_out_low( &ctx->wup );

    // Release the line before the restarted module uses it as an output.
    digital_in_init( &ctx->int_pin, ctx->interrupt_pin );
    proteusiii_clear_buffers( ctx );
    return proteusiii_wait_for_event( ctx, PROTEUSIII_CMD_CNF_GET_STATE, PROTEUSIII_WAIT_TIME_1S );
}

err_t proteusiii_send_cmd ( proteusiii_t *ctx )
{
    err_t error_flag = PROTEUSIII_BUSY;

    // Do not overwrite an event captured during the previous command write.
    if ( !ctx->evt_pending )
    {
        error_flag = proteusiii_transfer( ctx, 1 );
    }
    return error_flag;
}

err_t proteusiii_read_event ( proteusiii_t *ctx )
{
    uint16_t timeout_cnt = 0;
    err_t error_flag = PROTEUSIII_ERROR;

    if ( ctx->evt_pending )
    {
        ctx->evt_pending = 0;
        error_flag = PROTEUSIII_OK;
    }
    else
    {
        proteusiii_clear_buffers( ctx );
        while ( ( !proteusiii_get_int_pin( ctx ) ) &&
                ( timeout_cnt < PROTEUSIII_RSP_TIMEOUT_1000MS ) )
        {
            Delay_1ms( );
            timeout_cnt++;
        }
        if ( proteusiii_get_int_pin( ctx ) )
        {
            error_flag = proteusiii_transfer( ctx, 0 );
            ctx->evt_pending = 0;
        }
    }
    return error_flag;
}

err_t proteusiii_wait_for_event ( proteusiii_t *ctx, uint8_t cmd, uint8_t max_time_s )
{
    err_t error_flag = PROTEUSIII_ERROR;
    uint32_t timeout_cnt = ( uint32_t ) max_time_s * PROTEUSIII_RSP_TIMEOUT_1000MS;

    // Unrelated events must not make a one-second wait end after its first packet.
    while ( timeout_cnt )
    {
        if ( ctx->evt_pending || proteusiii_get_int_pin( ctx ) )
        {
            if ( ( PROTEUSIII_OK == proteusiii_read_event( ctx ) ) && ( ctx->evt_pkt.cmd == cmd ) )
            {
                error_flag = PROTEUSIII_OK;
                break;
            }
        }
        Delay_1ms( );
        timeout_cnt--;
    }
    return error_flag;
}

void proteusiii_clear_buffers ( proteusiii_t *ctx )
{
    ctx->evt_pending = 0;
    memset( &ctx->evt_pkt, 0, sizeof( ctx->evt_pkt ) );
}

err_t proteusiii_set_user_setting ( proteusiii_t *ctx, uint8_t set_idx, uint8_t *data_in, uint8_t len )
{
    err_t error_flag = PROTEUSIII_ERROR;

    if ( len < 255 )
    {
        ctx->cmd_pkt.cmd = PROTEUSIII_CMD_REQ_SET;
        ctx->cmd_pkt.payload_len = len + 1;
        ctx->cmd_pkt.payload[ 0 ] = set_idx;
        memcpy( &ctx->cmd_pkt.payload[ 1 ], data_in, len );
        error_flag = proteusiii_send_cmd( ctx );
        if ( PROTEUSIII_OK == error_flag )
        {
            error_flag = proteusiii_wait_for_event( ctx, PROTEUSIII_CMD_CNF_SET, PROTEUSIII_WAIT_TIME_1S );
            // A successful SET confirmation contains exactly one zero status byte.
            if ( ( 1 != ctx->evt_pkt.payload_len ) || ctx->evt_pkt.payload[ 0 ] )
            {
                error_flag = PROTEUSIII_ERROR;
            }
        }
    }
    return error_flag;
}

err_t proteusiii_get_user_setting ( proteusiii_t *ctx, uint8_t set_idx )
{
    err_t error_flag;

    ctx->cmd_pkt.cmd = PROTEUSIII_CMD_REQ_GET;
    ctx->cmd_pkt.payload_len = 1;
    ctx->cmd_pkt.payload[ 0 ] = set_idx;
    error_flag = proteusiii_send_cmd( ctx );
    if ( PROTEUSIII_OK == error_flag )
    {
        error_flag = proteusiii_wait_for_event( ctx, PROTEUSIII_CMD_CNF_GET, PROTEUSIII_WAIT_TIME_1S );
        // GET returns a status byte followed by at least one setting byte.
        if ( ( ctx->evt_pkt.payload_len <= 1 ) || ctx->evt_pkt.payload[ 0 ] )
        {
            error_flag = PROTEUSIII_ERROR;
        }
    }
    return error_flag;
}

static err_t proteusiii_transfer ( proteusiii_t *ctx, uint8_t send_cmd )
{
    uint8_t cmd_buf[ PROTEUSIII_HEADER_SIZE ];
    uint8_t rsp_buf[ PROTEUSIII_HEADER_SIZE ];
    uint8_t tx_buf[ PROTEUSIII_PAYLOAD_BUFFER_SIZE ];
    uint8_t rx_buf[ PROTEUSIII_PAYLOAD_BUFFER_SIZE ];
    uint16_t tx_len = 0;
    uint16_t rx_len = 0;
    uint16_t cnt;
    uint8_t checksum = 0;
    err_t error_flag;

    memset( cmd_buf, PROTEUSIII_SPI_DUMMY, sizeof( cmd_buf ) );
    memset( tx_buf, PROTEUSIII_SPI_DUMMY, sizeof( tx_buf ) );
    if ( send_cmd )
    {
        cmd_buf[ 0 ] = PROTEUSIII_START_BYTE;
        cmd_buf[ 1 ] = ctx->cmd_pkt.cmd;
        cmd_buf[ 2 ] = ctx->cmd_pkt.payload_len;
        cmd_buf[ 3 ] = 0; // Standard mode payloads fit in the low length byte.
        checksum = cmd_buf[ 0 ] ^ cmd_buf[ 1 ] ^ cmd_buf[ 2 ] ^ cmd_buf[ 3 ];
        for ( cnt = 0; cnt < ctx->cmd_pkt.payload_len; cnt++ )
        {
            tx_buf[ cnt ] = ctx->cmd_pkt.payload[ cnt ];
            checksum ^= tx_buf[ cnt ];
        }
        tx_buf[ cnt ] = checksum;
        tx_len = cnt + 1;
    }

    spi_master_select_device( ctx->chip_select );
    Delay_10us( ); // CS setup: at least 3.5 us before the first clock.
    error_flag = spi_master_transfer( &ctx->spi, cmd_buf, rsp_buf, PROTEUSIII_HEADER_SIZE );
    if ( SPI_MASTER_ERROR != error_flag )
    {
        if ( ( PROTEUSIII_START_BYTE == rsp_buf[ 0 ] ) && !rsp_buf[ 3 ] )
        {
            rx_len = ( uint16_t ) rsp_buf[ 2 ] + 1;
        }
        else if ( ( !send_cmd ) || ( PROTEUSIII_SPI_DUMMY != rsp_buf[ 0 ] ) )
        {
            // Releasing CS discards a malformed or unsupported oversized frame.
            error_flag = PROTEUSIII_ERROR;
        }

        if ( PROTEUSIII_OK == error_flag )
        {
            // Both directions share CS: clock the longer payload, including checksum.
            if ( rx_len > tx_len )
            {
                tx_len = rx_len;
            }
            error_flag = spi_master_transfer( &ctx->spi, tx_buf, rx_buf, tx_len );
        }
    }
    spi_master_deselect_device( ctx->chip_select );
    Delay_1ms( ); // Covers the 150 us minimum guard interval and INT update time.

    if ( ( PROTEUSIII_OK == error_flag ) && rx_len )
    {
        checksum = rsp_buf[ 0 ] ^ rsp_buf[ 1 ] ^ rsp_buf[ 2 ] ^ rsp_buf[ 3 ];
        for ( cnt = 0; cnt < rx_len; cnt++ )
        {
            checksum ^= rx_buf[ cnt ];
        }
        if ( checksum )
        {
            error_flag = PROTEUSIII_ERROR;
        }
        else
        {
            ctx->evt_pkt.cmd = rsp_buf[ 1 ];
            ctx->evt_pkt.payload_len = rsp_buf[ 2 ];
            memcpy( ctx->evt_pkt.payload, rx_buf, rsp_buf[ 2 ] );
            ctx->evt_pkt.payload[ rsp_buf[ 2 ] ] = 0;
            ctx->evt_pending = 1;
        }
    }
    return error_flag;
}

// ------------------------------------------------------------------------- END
