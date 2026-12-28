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
 * @file linefollower2.c
 * @brief Line Follower 2 Click Driver.
 */

#include "linefollower2.h"

void linefollower2_cfg_setup ( linefollower2_cfg_t *cfg ) 
{
    cfg->ot3 = HAL_PIN_NC;
    cfg->ot2 = HAL_PIN_NC;
    cfg->ot1 = HAL_PIN_NC;
    cfg->ot4 = HAL_PIN_NC;
    cfg->ot5 = HAL_PIN_NC;
}

err_t linefollower2_init ( linefollower2_t *ctx, linefollower2_cfg_t *cfg ) 
{
    err_t error_flag = LINEFOLLOWER2_OK;

    error_flag |= digital_in_init( &ctx->ot3, cfg->ot3 );
    error_flag |= digital_in_init( &ctx->ot2, cfg->ot2 );
    error_flag |= digital_in_init( &ctx->ot1, cfg->ot1 );
    error_flag |= digital_in_init( &ctx->ot4, cfg->ot4 );
    error_flag |= digital_in_init( &ctx->ot5, cfg->ot5 );

    return error_flag;
}

uint8_t linefollower2_read_sensors ( linefollower2_t *ctx ) 
{
    uint8_t sensors = LINEFOLLOWER2_SENSOR_NONE;

    sensors |= digital_in_read( &ctx->ot1 );
    sensors |= ( uint8_t ) ( digital_in_read( &ctx->ot2 ) << 1 );
    sensors |= ( uint8_t ) ( digital_in_read( &ctx->ot3 ) << 2 );
    sensors |= ( uint8_t ) ( digital_in_read( &ctx->ot4 ) << 3 );
    sensors |= ( uint8_t ) ( digital_in_read( &ctx->ot5 ) << 4 );

    return sensors;
}

uint8_t linefollower2_get_direction ( linefollower2_t *ctx ) 
{
    uint8_t sensors = LINEFOLLOWER2_SENSOR_NONE;
    uint8_t sensor_num = 0;
    uint8_t pos_sum = 0;
    int8_t pos_dev = 0;
    uint8_t direction = LINEFOLLOWER2_DIR_TRACKING_LOST;

    sensors = linefollower2_read_sensors( ctx );

    /* If not a single sensor sees the line, the track has been lost */
    if ( LINEFOLLOWER2_SENSOR_NONE == sensors )
    {
        return LINEFOLLOWER2_DIR_TRACKING_LOST;
    }

    /* 
     * Calculate how many sensors have detected a line and sum up their positions:
     *  - Position:     0     1     2     3     4
     *  - Sensor:      OT5   OT4   OT3   OT2   OT1
     */
    for ( uint8_t cnt = 0; LINEFOLLOWER2_SENSOR_NUM > cnt; cnt++ )
    {
        if ( sensors & ( LINEFOLLOWER2_SENSOR_OT1 << cnt ) )
        {
            pos_sum += cnt;
            sensor_num++;
        }
    }

    /* 
     * Deviation from the center = ( pos_sum / sensor_num ) - center_position
     * Float solution: [ ( pos_sum / sensor_num ) - center_position ] * sensor_num
     *  -> deviation = pos_sum - ( center_position * sensor_num )
     */
    pos_dev = ( int8_t ) ( pos_sum - ( LINEFOLLOWER2_SENSOR_CENTER_POS * sensor_num ) );

    /* Sensor array as seen from the vehicle, OT1 sits on the right-hand side */
    if ( 0 > pos_dev )
    {
        /* 
         * pos value:    4     3     2     1     0
         * Sensor:      OT5   OT4   OT3   OT2   OT1
         * line pos:                       I           => right 
         */
        direction = LINEFOLLOWER2_DIR_RIGHT;

        /* Reverse sign for comparison purposes */
        pos_dev = -pos_dev;

        /* 
         * Sharp turn threshold of 1.5 positions from the center, scaled by the
         * number of active sensors to avoid any division:
         *  - pos_dev / sensor_num >= 3 / 2  ->  2 * pos_dev >= 3 * sensor_num
         * 
         * pos value:    4     3     2     1     0
         * Sensor:      OT5   OT4   OT3   OT2   OT1
         * line pos:                             I     => sharp right 
         */
        if ( ( LINEFOLLOWER2_POS_DEV_SHARP_DEN * pos_dev ) >= ( LINEFOLLOWER2_POS_DEV_SHARP_NUM * sensor_num ) )
        {
            direction = LINEFOLLOWER2_DIR_SHARP_RIGHT;
        }
    }
    else if ( 0 < pos_dev )
    {
        /* 
         * pos value:    4     3     2     1     0
         * Sensor:      OT5   OT4   OT3   OT2   OT1
         * line pos:           I                       => left 
         */
        direction = LINEFOLLOWER2_DIR_LEFT;

        /* 
         * Sharp turn threshold of 1.5 positions from the center, scaled by the
         * number of active sensors to avoid any division:
         *  - pos_dev / sensor_num >= 3 / 2  ->  2 * pos_dev >= 3 * sensor_num
         * 
         * pos value:    4     3     2     1     0
         * Sensor:      OT5   OT4   OT3   OT2   OT1
         * line pos:     I                             => sharp left 
         */
        if ( ( LINEFOLLOWER2_POS_DEV_SHARP_DEN * pos_dev ) >= ( LINEFOLLOWER2_POS_DEV_SHARP_NUM * sensor_num ) )
        {
            direction = LINEFOLLOWER2_DIR_SHARP_LEFT;
        }
    }
    else
    {
        /* Line is centered below the array, no correction is needed */
        direction = LINEFOLLOWER2_DIR_STRAIGHT;
    }

    return direction;
}

// ------------------------------------------------------------------------- END
