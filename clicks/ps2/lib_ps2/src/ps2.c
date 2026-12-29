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
 * @file ps2.c
 * @brief PS 2 Click Driver.
 */

#include "ps2.h"

/**
 * @brief PS 2 polling settings.
 * @details Maximum number of line checks with a delay of 1 us after each of them. The device has at least
 * 20 ms to start a byte, and at least 150 us to change a line level within a byte.
 */
#define PS2_START_POLLS            20000U
#define PS2_EDGE_POLLS             150U

/**
 * @brief PS 2 command setting.
 * @details Maximum number of attempts to send a command.
 */
#define PS2_CMD_ATTEMPTS           10U

/**
 * @brief PS 2 line level settings.
 * @details The lines are open-drain, so only the pull-up resistors set a high level.
 */
#define PS2_LINE_LOW               0U
#define PS2_LINE_HIGH              1U

/**
 * @brief PS 2 frame settings.
 * @details Bit masks of a received frame, which includes the start bit, and the stop bit mask of a sent frame,
 * where the start bit is set separately. The parity bit of a sent frame follows the bits of the byte.
 */
#define PS2_START_MASK             0x0001U
#define PS2_PARITY_MASK            0x0200U
#define PS2_PARITY_SHIFT           9
#define PS2_STOP_MASK              0x0400U
#define PS2_HOST_STOP_MASK         0x0200U
#define PS2_BYTE_BITS              8

/**
 * @brief PS 2 send command function.
 * @details This function sends a command until the device replies with #PS2_REPLY_ACK, up to 10 times.
 * @param[in] ctx : Click context object.
 * See #ps2_t object definition for detailed explanation.
 * @param[in] cmd : Command byte.
 * @return @li @c  0 - Success,
 *         @li @c -1 - Error.
 * See #err_t definition for detailed explanation.
 * @note None.
 */
static err_t ps2_send_cmd ( ps2_t *ctx, uint8_t cmd );

/**
 * @brief PS 2 set line function.
 * @details This function pulls a PS/2 line low by setting its pin as a low output, or releases the line
 * by setting its pin as an input.
 * @param[in] line : PS/2 line object.
 * See #ps2_line_t object definition for detailed explanation.
 * @param[in] level : Line level.
 * @li @c 0 - Pulled low,
 * @li @c 1 - Released.
 * @return Nothing.
 * @note On PIC and AVR, digital_in_init and digital_out_init can take most of the shortest clock phase of 30 us
 * or even longer. So the pin is initialized once, and then only its direction bit is changed. The mikroSDK port
 * table holds the address of the direction register (TRIS or DDR) after the address of the output register
 * (LAT or PORT). A digital output object with the base moved by the size of one address therefore accesses
 * the direction register.
 */
static void ps2_set_line ( ps2_line_t *line, uint8_t level );

/**
 * @brief PS 2 read line function.
 * @details This function reads the level of a PS/2 line.
 * @param[in] line : PS/2 line object.
 * See #ps2_line_t object definition for detailed explanation.
 * @return @li @c 0 - Low level,
 *         @li @c 1 - High level.
 * @note None.
 */
static uint8_t ps2_read_line ( ps2_line_t *line );

/**
 * @brief PS 2 inhibit function.
 * @details This function pulls the clock line low and releases the data line for at least 100 us, so the device
 * does not send until the clock line is released.
 * @param[in] ctx : Click context object.
 * See #ps2_t object definition for detailed explanation.
 * @return Nothing.
 * @note None.
 */
static void ps2_inhibit ( ps2_t *ctx );

/**
 * @brief PS 2 wait level function.
 * @details This function waits until a PS/2 line reaches the selected level.
 * @param[in] line : PS/2 line object.
 * See #ps2_line_t object definition for detailed explanation.
 * @param[in] level : Expected line level (0 or 1).
 * @param[in] polls : Maximum number of line checks with a delay of 1 us after each of them.
 * @return @li @c  0 - Success,
 *         @li @c -2 - Timeout.
 * See #err_t definition for detailed explanation.
 * @note None.
 */
static err_t ps2_wait_level ( ps2_line_t *line, uint8_t level, uint16_t polls );

/**
 * @brief PS 2 next clock function.
 * @details This function waits for the end of the current low clock phase, and then for the next falling edge.
 * @param[in] ctx : Click context object.
 * See #ps2_t object definition for detailed explanation.
 * @return @li @c  0 - Success,
 *         @li @c -2 - Timeout.
 * See #err_t definition for detailed explanation.
 * @note None.
 */
static err_t ps2_next_clock ( ps2_t *ctx );

/**
 * @brief PS 2 odd parity function.
 * @details This function calculates the odd parity bit of a byte.
 * @param[in] value : Byte value.
 * @return @li @c 0 - Odd number of ones in the byte,
 *         @li @c 1 - Even number of ones in the byte.
 * @note None.
 */
static uint8_t ps2_odd_parity ( uint8_t value );

void ps2_cfg_setup ( ps2_cfg_t *cfg )
{
    cfg->dat = HAL_PIN_NC;
    cfg->clk = HAL_PIN_NC;
}

err_t ps2_init ( ps2_t *ctx, ps2_cfg_t *cfg )
{
    err_t error_flag;

    ctx->dat.pin = cfg->dat;
    ctx->clk.pin = cfg->clk;

    error_flag = digital_in_init( &ctx->dat.pin_in, ctx->dat.pin );
    if ( DIGITAL_IN_UNSUPPORTED_PIN != error_flag )
    {
        error_flag = digital_in_init( &ctx->clk.pin_in, ctx->clk.pin );
    }
    if ( DIGITAL_IN_UNSUPPORTED_PIN != error_flag )
    {
        ps2_inhibit( ctx );
    }

    return error_flag;
}

err_t ps2_default_cfg ( ps2_t *ctx )
{
    return ps2_send_cmd( ctx, PS2_CMD_ENABLE );
}

err_t ps2_generic_write ( ps2_t *ctx, uint8_t data_in )
{
    uint16_t frame = ( uint16_t ) data_in | ( ( uint16_t ) ps2_odd_parity( data_in ) << PS2_BYTE_BITS ) |
                     PS2_HOST_STOP_MASK;
    err_t error_flag = ps2_wait_level( &ctx->dat, PS2_LINE_HIGH, PS2_EDGE_POLLS );

    if ( PS2_OK == error_flag )
    {
        // CLK is inhibited on entry. Assert the start bit before releasing CLK.
        ps2_set_line( &ctx->dat, PS2_LINE_LOW );
        Delay_10us( );
        ps2_set_line( &ctx->clk, PS2_LINE_HIGH );
        error_flag = ps2_wait_level( &ctx->clk, PS2_LINE_HIGH, PS2_EDGE_POLLS );
        if ( PS2_OK == error_flag )
        {
            error_flag = ps2_wait_level( &ctx->clk, PS2_LINE_LOW, PS2_START_POLLS );
        }
    }

    // Change DAT while CLK is low. The device reads it while CLK is high.
    while ( ( 0U != frame ) && ( PS2_OK == error_flag ) )
    {
        ps2_set_line( &ctx->dat, ( uint8_t ) ( frame & 1U ) );
        error_flag = ps2_next_clock( ctx );
        frame >>= 1;
    }

    if ( PS2_OK == error_flag )
    {
        // DAT was released for the stop bit. The device owns DAT on the ACK clock.
        if ( PS2_LINE_LOW != ps2_read_line( &ctx->dat ) )
        {
            error_flag = PS2_ERROR_FRAME;
        }
        else
        {
            error_flag = ps2_wait_level( &ctx->clk, PS2_LINE_HIGH, PS2_EDGE_POLLS );
        }
    }
    if ( PS2_OK == error_flag )
    {
        error_flag = ps2_wait_level( &ctx->dat, PS2_LINE_HIGH, PS2_EDGE_POLLS );
    }
    ps2_inhibit( ctx );

    return error_flag;
}

err_t ps2_generic_read ( ps2_t *ctx, uint8_t *data_out )
{
    err_t error_flag;
    uint16_t frame = 0;
    uint16_t mask = PS2_START_MASK;

    ps2_set_line( &ctx->clk, PS2_LINE_HIGH );
    error_flag = ps2_wait_level( &ctx->clk, PS2_LINE_HIGH, PS2_EDGE_POLLS );
    if ( PS2_OK == error_flag )
    {
        error_flag = ps2_wait_level( &ctx->clk, PS2_LINE_LOW, PS2_START_POLLS );
        if ( PS2_ERROR_TIMEOUT == error_flag )
        {
            if ( PS2_LINE_HIGH == ps2_read_line( &ctx->dat ) )
            {
                error_flag = PS2_NO_DATA;
            }
        }
    }

    while ( ( mask <= PS2_STOP_MASK ) && ( PS2_OK == error_flag ) )
    {
        if ( PS2_LINE_HIGH == ps2_read_line( &ctx->dat ) )
        {
            frame |= mask;
        }
        if ( mask < PS2_STOP_MASK )
        {
            error_flag = ps2_next_clock( ctx );
        }
        mask <<= 1;
    }
    if ( PS2_OK == error_flag )
    {
        error_flag = ps2_wait_level( &ctx->clk, PS2_LINE_HIGH, PS2_EDGE_POLLS );
    }
    ps2_inhibit( ctx );

    if ( PS2_OK == error_flag )
    {
        uint8_t received = ( uint8_t ) ( frame >> 1 );
        uint8_t parity = ( uint8_t ) ( ( frame & PS2_PARITY_MASK ) >> PS2_PARITY_SHIFT );

        if ( ( 0U != ( frame & PS2_START_MASK ) ) || ( 0U == ( frame & PS2_STOP_MASK ) ) ||
             ( ps2_odd_parity( received ) != parity ) )
        {
            error_flag = PS2_ERROR_FRAME;
        }
        else
        {
            *data_out = received;
        }
    }

    return error_flag;
}

err_t ps2_read_id ( ps2_t *ctx, uint8_t *device_id )
{
    err_t error_flag = ps2_send_cmd( ctx, PS2_CMD_READ_ID );

    if ( PS2_OK == error_flag )
    {
        error_flag = ps2_generic_read( ctx, device_id );
    }
    if ( ( PS2_OK == error_flag ) && ( PS2_ID_KEYBOARD == *device_id ) )
    {
        uint8_t second_id;

        // Read the second ID byte of a keyboard, so it is not taken for a key.
        error_flag = ps2_generic_read( ctx, &second_id );
    }

    return error_flag;
}

static err_t ps2_send_cmd ( ps2_t *ctx, uint8_t cmd )
{
    err_t error_flag = PS2_ERROR;
    uint8_t reply = 0;
    uint8_t attempts = 0;

    // Send the command again after a failed transfer or any other reply.
    while ( ( PS2_REPLY_ACK != reply ) && ( attempts < PS2_CMD_ATTEMPTS ) )
    {
        error_flag = ps2_generic_write( ctx, cmd );
        if ( PS2_OK == error_flag )
        {
            error_flag = ps2_generic_read( ctx, &reply );
        }
        attempts++;
    }

    if ( PS2_REPLY_ACK != reply )
    {
        error_flag = PS2_ERROR;
    }

    return error_flag;
}

static void ps2_set_line ( ps2_line_t *line, uint8_t level )
{
#if defined(__MIKROC_AI_FOR_PIC__) || defined(__MIKROC_AI_FOR_DSPIC__) || defined(__MIKROC_AI_FOR_PIC32__) || \
    defined(__MIKROC_AI_FOR_AVR__) || defined(__XC16__) || defined(__XC32__)
    digital_out_t pin_dir;
#ifdef __MIKROC_AI_FOR_AVR__
    // A DDR bit is 0 for an input and 1 for an output.
    uint8_t dir_bit = ( uint8_t ) ( PS2_LINE_HIGH - level );
#else
    // A TRIS bit is 1 for an input and 0 for an output.
    uint8_t dir_bit = level;
#endif

    pin_dir.pin.base = line->pin_in.pin.base + sizeof( hal_ll_base_addr_t );
    pin_dir.pin.mask = line->pin_in.pin.mask;
    line->pin_out.pin = line->pin_in.pin;
    // Clear the output level before the pin becomes an output.
    ( void ) digital_out_low( &line->pin_out );
    ( void ) digital_out_write( &pin_dir, dir_bit );
#else
    if ( PS2_LINE_HIGH == level )
    {
        ( void ) digital_in_init( &line->pin_in, line->pin );
    }
    else
    {
        ( void ) digital_out_init( &line->pin_out, line->pin );
        ( void ) digital_out_low( &line->pin_out );
    }
#endif
}

static uint8_t ps2_read_line ( ps2_line_t *line )
{
    uint8_t level = PS2_LINE_LOW;

    if ( 0U != digital_in_read( &line->pin_in ) )
    {
        level = PS2_LINE_HIGH;
    }

    return level;
}

static void ps2_inhibit ( ps2_t *ctx )
{
    ps2_set_line( &ctx->clk, PS2_LINE_LOW );
    ps2_set_line( &ctx->dat, PS2_LINE_HIGH );
    Delay_50us( );
    Delay_50us( );
}

static err_t ps2_wait_level ( ps2_line_t *line, uint8_t level, uint16_t polls )
{
    err_t error_flag = PS2_ERROR_TIMEOUT;
    uint16_t count = 0;

    while ( ( PS2_OK != error_flag ) && ( count < polls ) )
    {
        if ( level == ps2_read_line( line ) )
        {
            error_flag = PS2_OK;
        }
        else
        {
            Delay_1us( );
            count++;
        }
    }

    return error_flag;
}

static err_t ps2_next_clock ( ps2_t *ctx )
{
    err_t error_flag = ps2_wait_level( &ctx->clk, PS2_LINE_HIGH, PS2_EDGE_POLLS );

    if ( PS2_OK == error_flag )
    {
        error_flag = ps2_wait_level( &ctx->clk, PS2_LINE_LOW, PS2_EDGE_POLLS );
    }

    return error_flag;
}

static uint8_t ps2_odd_parity ( uint8_t value )
{
    uint8_t parity = 1;
    uint8_t bits = value;

    while ( 0U != bits )
    {
        parity ^= bits & 1U;
        bits >>= 1;
    }

    return parity;
}

// ------------------------------------------------------------------------- END
