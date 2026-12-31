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
 * @file gnss30.c
 * @brief GNSS 30 Click Driver.
 */

#include "gnss30.h"
#include "generic_pointer.h"

void gnss30_cfg_setup ( gnss30_cfg_t *cfg ) 
{
    // Communication gpio pins
    cfg->rx_pin = HAL_PIN_NC;
    cfg->tx_pin = HAL_PIN_NC;

    // Additional gpio pins
    cfg->rst = HAL_PIN_NC;
    cfg->bt  = HAL_PIN_NC;
    cfg->pps = HAL_PIN_NC;

    cfg->baud_rate     = 115200;
    cfg->data_bit      = UART_DATA_BITS_DEFAULT;
    cfg->parity_bit    = UART_PARITY_DEFAULT;
    cfg->stop_bit      = UART_STOP_BITS_DEFAULT;
    cfg->uart_blocking = false;
}

err_t gnss30_init ( gnss30_t *ctx, gnss30_cfg_t *cfg ) 
{
    uart_config_t uart_cfg;

    // Default config
    uart_configure_default( &uart_cfg );

    // Ring buffer mapping
    ctx->uart.tx_ring_buffer = ctx->uart_tx_buffer;
    ctx->uart.rx_ring_buffer = ctx->uart_rx_buffer;

    // UART module config
    uart_cfg.rx_pin = cfg->rx_pin;  // UART RX pin.
    uart_cfg.tx_pin = cfg->tx_pin;  // UART TX pin.
    uart_cfg.tx_ring_size = sizeof( ctx->uart_tx_buffer );
    uart_cfg.rx_ring_size = sizeof( ctx->uart_rx_buffer );

    if ( UART_ERROR == uart_open( &ctx->uart, &uart_cfg ) ) 
    {
        return UART_ERROR;
    }
    uart_set_baud( &ctx->uart, cfg->baud_rate );
    uart_set_parity( &ctx->uart, cfg->parity_bit );
    uart_set_stop_bits( &ctx->uart, cfg->stop_bit );
    uart_set_data_bits( &ctx->uart, cfg->data_bit );

    uart_set_blocking( &ctx->uart, cfg->uart_blocking );

    digital_out_init( &ctx->rst, cfg->rst );
    digital_out_init( &ctx->bt, cfg->bt );
    digital_in_init( &ctx->pps, cfg->pps );

    /* Make sure reset and boot pins are in inactive states */
    digital_out_high( &ctx->rst );
    digital_out_low( &ctx->bt );

    return UART_SUCCESS;
}

err_t gnss30_default_cfg ( gnss30_t *ctx ) 
{
    err_t error_flag = GNSS30_OK;
    
    gnss30_reset_device( ctx );

    /*
     * Firmware revision number acquisition command: @VER<CR><LF>
     *
     * Argument: None
     * 
     * Response:
     *  - "[VER] Done"
     *  - "[VER] Err n"
     * 
     * This command is used to test if the module answers.
     */
    error_flag |= gnss30_send_cmd( ctx, ( uint8_t * ) GNSS30_CMD_GET_VERSION );

    /* 
     * Positioning stop command: @GSTP<CR><LF>
     *
     * Argument: None
     * 
     * Response:
     *  - "[GSTP] Done"
     *  - "[GSTP] Err n"
     * 
     * All configuration commands below must be issued in the Idle state.
     */
    error_flag |= gnss30_send_cmd( ctx, ( uint8_t * ) GNSS30_CMD_STOP_POSITIONING );

    /*
     * Positioning-use satellite setting command: @GNS <arg><CR><LF>
     *
     * Argument: bit[0] = 1 -> GPS used for positioning
     *           bit[2] = 1 -> SBAS used for positioning
     *           bit[7] = 1 -> Galileo used for positioning
     * 
     * Response:
     *  - "[GNS] Done"
     *  - "[GNS] Err n"
     * 
     * Factory default which uses GPS only changed to also use Galileo and SBAS.
     */
    error_flag |= gnss30_send_cmd( ctx, ( uint8_t * ) GNSS30_CMD_SAT_GPS_GALILEO_SBAS );

    /*
     * 1PPS output setting command: @GPPS <arg><CR><LF>
     *
     * Argument: 0 -> disable 1PPS output
     *           1 -> enable 1PPS output
     * 
     * Response:
     *  - "[GPPS] Done"
     *  - "[GPPS] Err n"
     * 
     * Enable 1PPS output which is disabled by default.
     */
    error_flag |= gnss30_send_cmd( ctx, ( uint8_t * ) GNSS30_CMD_PPS_ENABLE );

    /*
     * HOT start for TTFF command: @GSR<CR><LF>
     *
     * Argument: None
     * 
     * Response:
     *  - "[GSR] Done"
     *  - "[GSR] Err n"
     * 
     * Start positioning using a hot start, the TTFF ( "time to first fix" )  
     * is prioritized until first fix.
     */
    error_flag |= gnss30_send_cmd( ctx, ( uint8_t * ) GNSS30_CMD_HOT_START_TTFF );

    return error_flag;
}

err_t gnss30_generic_write ( gnss30_t *ctx, uint8_t *data_in, uint16_t len ) 
{
    return uart_write( &ctx->uart, data_in, len );
}

err_t gnss30_generic_read ( gnss30_t *ctx, uint8_t *data_out, uint16_t len ) 
{
    return uart_read( &ctx->uart, data_out, len );
}

err_t gnss30_send_cmd ( gnss30_t *ctx, uint8_t *cmd )
{
    uint8_t rsp_buf[ GNSS30_RSP_LINE_SIZE ] = { 0 };
    uint16_t rsp_len = 0;
    uint16_t timeout_cnt = GNSS30_CMD_TIMEOUT_MS;
    int32_t rx_size = 0;
    err_t error_flag = GNSS30_ERROR;

    /* Clear the response buffer before sending a command */
    do 
    {
        rx_size = gnss30_generic_read( ctx, rsp_buf, GNSS30_RSP_LINE_SIZE );
    }
    while ( 0 < rx_size );
    memset( rsp_buf, 0, GNSS30_RSP_LINE_SIZE );

    /* Command frame : @CMD | arg | CR | LF */
    gnss30_generic_write( ctx, cmd, strlen( ( char * ) cmd ) );
    gnss30_generic_write( ctx, ( uint8_t * ) GNSS30_RSP_END, strlen( GNSS30_RSP_END ) );

    /* Reply frame : 
     *  
     *  - [CMD] Done | CR | LF 
     *  - [CMD] Err n | CR | LF
     */
    while ( timeout_cnt )
    {
        /* Read received uart bytes one by one */
        rx_size = gnss30_generic_read( ctx, &rsp_buf[ rsp_len ], 1 );
        if ( 0 < rx_size )
        {
            rsp_len++;

            /* check if the response is complete ( "\r\n" ) */
            if ( strstr( rsp_buf, GNSS30_RSP_END ) )
            {
                /* Check whether the response was "Done" or "Err n" */
                if ( strstr( rsp_buf, GNSS30_RSP_DONE ) )
                {
                    error_flag = GNSS30_OK;
                    timeout_cnt = 0;
                }
                else if ( strstr( rsp_buf, GNSS30_RSP_ERR ) )
                {
                    error_flag = GNSS30_ERROR;
                    timeout_cnt = 0;
                }
                else
                {
                    /* Guard in case NMEA data was received instead of a reply */
                    rsp_len = 0;
                    memset( rsp_buf, 0, GNSS30_RSP_LINE_SIZE );
                }
            }
            else if ( GNSS30_RSP_LINE_SIZE <= ( rsp_len + 1 ) )
            {
                /* Response buffer overflow guard */
                rsp_len = 0;
                memset( rsp_buf, 0, GNSS30_RSP_LINE_SIZE );
            }
        }
        else
        {
            Delay_1ms( );
            timeout_cnt--;
        }
    }

    return error_flag;
}

void gnss30_set_rst_pin ( gnss30_t *ctx, uint8_t state )
{
    digital_out_write ( &ctx->rst, state );
}

void gnss30_set_bt_pin ( gnss30_t *ctx, uint8_t state )
{
    digital_out_write ( &ctx->bt, state );
}

uint8_t gnss30_get_pps_pin ( gnss30_t *ctx )
{
    return digital_in_read ( &ctx->pps );
}

void gnss30_reset_device ( gnss30_t *ctx )
{
    digital_out_low ( &ctx->rst );
    Delay_100ms( );
    digital_out_high ( &ctx->rst );
    Delay_1sec( );
}

err_t gnss30_parse_gga ( uint8_t *rsp_buf, uint8_t gga_element, uint8_t *element_data )
{
    /* Check if the targeted NMEA sentence element is valid */
    if ( GNSS30_GGA_ELEMENT_SIZE < gga_element )
    {
        return GNSS30_ERROR;
    }

    /* Look for the start of a NMEA sentence defined by &GGA */
    uint8_t *__generic_ptr start_ptr = strstr( rsp_buf, GNSS30_RSP_GGA );

    if ( start_ptr )
    {
        /* Look for the end of a NMEA sentence defined by \r\n */
        if ( strstr( start_ptr, ( char * ) GNSS30_RSP_END ) )
        {
            /* Shift start_ptr to the targeted element, elements are separated with "," */
            for ( uint8_t element_cnt = 0; element_cnt < gga_element; element_cnt++ )
            {
                start_ptr = strstr( start_ptr, GNSS30_RSP_DELIMITER );
                if ( start_ptr )
                {
                    start_ptr++;
                }
                else
                {
                    return GNSS30_ERROR;
                }                                
            }

            /* Find the last character of the targeted element */
            uint8_t *__generic_ptr end_ptr = strstr( start_ptr, GNSS30_RSP_DELIMITER );
            if ( end_ptr )
            {
                strncpy( element_data, start_ptr, end_ptr - start_ptr );
                return GNSS30_OK;
            }
        }
    }
    return GNSS30_ERROR;
}

// ------------------------------------------------------------------------- END
