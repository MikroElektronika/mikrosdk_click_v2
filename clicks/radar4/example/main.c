/*!
 * @file main.c
 * @brief Radar 4 Click Example.
 *
 * # Description
 * This example demonstrates the use of Radar 4 Click board by detecting macro
 * motion with the BGT60TR13C 60 GHz radar sensor.
 *
 * The demo application is composed of two sections :
 *
 * ## Application Init
 * Initializes the logger and Click driver, applies the macro-motion profile,
 * and starts radar frame generation.
 *
 * ## Application Task
 * Reads complete radar frames and reports the motion state and peak relative
 * activity when the state changes and once per second. Activity is accumulated
 * from valid frames since the previous log.
 *
 * @note
 * Keep the board fixed and adjust the motion threshold for the environment.
 * The logged activity is a relative, uncalibrated ADC-change value.
 *
 * @author Stefan Filipovic
 *
 */

#include "board.h"
#include "log.h"
#include "radar4.h"

#ifndef MIKROBUS_POSITION_RADAR4
    #define MIKROBUS_POSITION_RADAR4 MIKROBUS_1
#endif

/** Motion activity threshold in relative ADC-change units. */
#define APP_MOTION_THRESHOLD                   30

/** Motion detected-state hold time in milliseconds. */
#define APP_MOTION_HOLD_TIME_MS                3000

/** Periodic application log interval in milliseconds. */
#define APP_LOG_INTERVAL_MS                    1000

/** Maximum frame-ready interrupt wait time in milliseconds. */
#define APP_IRQ_TIMEOUT_MS                     1000

static radar4_t radar4;  /**< Radar 4 Click driver object. */
static log_t logger;  /**< Logger object. */
static uint16_t app_frame[ RADAR4_PRESENCE_FRAME_SAMPLES ] = { 0 };  /**< Current radar frame. */
static uint16_t app_previous_chirp[ RADAR4_PRESENCE_SAMPLES_PER_CHIRP ] = { 0 };  /**< Previous chirp-averaged frame. */
static uint8_t app_previous_frame_valid = 0;  /**< Previous-frame validity flag. */

/**
 * @brief Calculates the mean frame-to-frame ADC difference.
 * @details Corresponding samples are averaged across all chirps before being
 * compared with the previous frame to reduce ADC noise.
 * @param[in] frame : Pointer to the complete radar frame.
 * @return Mean absolute ADC difference between consecutive frames.
 * @note None.
 */
static uint16_t radar4_get_motion_level ( uint16_t *frame );

void application_init ( void )
{
    log_cfg_t log_cfg;  /**< Logger config object. */
    radar4_cfg_t radar4_cfg;  /**< Click config object. */

    /** 
     * Logger initialization.
     * Default baud rate: 115200
     * Default log level: LOG_LEVEL_DEBUG
     * @note If USB_UART_RX and USB_UART_TX 
     * are defined as HAL_PIN_NC, you will 
     * need to define them manually for log to work. 
     * See @b LOG_MAP_USB_UART macro definition for detailed explanation.
     */
    LOG_MAP_USB_UART( log_cfg );
    log_init( &logger, &log_cfg );
    log_info( &logger, " Application Init " );

    // Click initialization.
    radar4_cfg_setup( &radar4_cfg );
    RADAR4_MAP_MIKROBUS( radar4_cfg, MIKROBUS_POSITION_RADAR4 );
    if ( RADAR4_OK != radar4_init( &radar4, &radar4_cfg ) )
    {
        log_error( &logger, " Communication init." );
        for ( ; ; );
    }
    
    if ( RADAR4_ERROR == radar4_default_cfg( &radar4 ) )
    {
        log_error( &logger, " Default configuration." );
        for ( ; ; );
    }

    log_info( &logger, " Application Task " );
}

void application_task ( void )
{
    static uint16_t motion_hold_time_ms = 0;
    static uint16_t motion_peak = 0;
    static uint16_t log_elapsed_time_ms = 0;
    static uint16_t irq_wait_count = 0;
    uint16_t motion_level = 0;

    if ( 0 == radar4_get_irq( &radar4 ) )
    {
        Delay_1ms( );
        irq_wait_count++;
        if ( APP_IRQ_TIMEOUT_MS <= irq_wait_count )
        {
            log_error( &logger, " Radar frame timeout." );
            irq_wait_count = 0;
        }
        return;
    }
    irq_wait_count = 0;

    if ( RADAR4_OK != radar4_read_fifo( &radar4, app_frame, RADAR4_PRESENCE_FRAME_SAMPLES ) )
    {
        log_error( &logger, " Radar frame read." );
        app_previous_frame_valid = 0;
        motion_hold_time_ms = 0;
        motion_peak = 0;
        log_elapsed_time_ms = 0;

        // Restart acquisition after clearing a FIFO transfer fault.
        if ( ( RADAR4_OK != radar4_reset_fifo( &radar4 ) ) ||
             ( RADAR4_OK != radar4_start_frame( &radar4 ) ) )
        {
            log_error( &logger, " Radar recovery." );
        }
        Delay_ms( 100 );
        return;
    }

    motion_level = radar4_get_motion_level( app_frame );

    // Track every valid sample so both motion states report peak activity.
    if ( motion_peak < motion_level )
    {
        motion_peak = motion_level;
    }

    // Hold the detected state briefly so intermittent motion remains visible.
    if ( APP_MOTION_THRESHOLD <= motion_level )
    {
        if ( 0 == motion_hold_time_ms )
        {
            log_elapsed_time_ms = APP_LOG_INTERVAL_MS;
        }
        motion_hold_time_ms = APP_MOTION_HOLD_TIME_MS;
    }
    else if ( RADAR4_PRESENCE_FRAME_PERIOD_MS < motion_hold_time_ms )
    {
        motion_hold_time_ms -= RADAR4_PRESENCE_FRAME_PERIOD_MS;
    }
    else
    {
        if ( 0 < motion_hold_time_ms )
        {
            // Begin the idle peak with the sample that ended the held event.
            motion_peak = motion_level;
            log_elapsed_time_ms = APP_LOG_INTERVAL_MS;
        }
        motion_hold_time_ms = 0;
    }

    if ( APP_LOG_INTERVAL_MS > log_elapsed_time_ms )
    {
        log_elapsed_time_ms += RADAR4_PRESENCE_FRAME_PERIOD_MS;
    }

    if ( APP_LOG_INTERVAL_MS <= log_elapsed_time_ms )
    {
        if ( 0 < motion_hold_time_ms )
        {
            log_printf( &logger, " Motion: Detected | Activity: %u\r\n", motion_peak );
        }
        else
        {
            log_printf( &logger, " Motion: Not detected | Activity: %u\r\n", motion_peak );
        }
        motion_peak = 0;
        log_elapsed_time_ms = 0;
    }
}

int main ( void ) 
{
    /* Do not remove this line or clock might not be set correctly. */
    #ifdef PREINIT_SUPPORTED
    preinit();
    #endif
    
    application_init( );
    
    for ( ; ; ) 
    {
        application_task( );
    }

    return 0;
}

static uint16_t radar4_get_motion_level ( uint16_t *frame )
{
    uint16_t sample_index = 0;
    uint8_t chirp_index = 0;
    uint16_t average_sample = 0;
    uint32_t sample_sum = 0;
    uint32_t motion_sum = 0;

    // Average corresponding samples across all chirps to reduce ADC noise.
    for ( sample_index = 0;
          sample_index < RADAR4_PRESENCE_SAMPLES_PER_CHIRP;
          sample_index++ )
    {
        sample_sum = 0;
        for ( chirp_index = 0;
              chirp_index < RADAR4_PRESENCE_CHIRPS_PER_FRAME;
              chirp_index++ )
        {
            sample_sum += frame[ ( chirp_index * RADAR4_PRESENCE_SAMPLES_PER_CHIRP ) + sample_index ];
        }
        average_sample = ( uint16_t ) ( sample_sum / RADAR4_PRESENCE_CHIRPS_PER_FRAME );

        if ( 0 != app_previous_frame_valid )
        {
            if ( average_sample >= app_previous_chirp[ sample_index ] )
            {
                motion_sum += average_sample - app_previous_chirp[ sample_index ];
            }
            else
            {
                motion_sum += app_previous_chirp[ sample_index ] - average_sample;
            }
        }
        app_previous_chirp[ sample_index ] = average_sample;
    }

    if ( 0 == app_previous_frame_valid )
    {
        app_previous_frame_valid = 1;
        return 0;
    }

    return ( uint16_t ) ( motion_sum / RADAR4_PRESENCE_SAMPLES_PER_CHIRP );
}

// ------------------------------------------------------------------------ END
