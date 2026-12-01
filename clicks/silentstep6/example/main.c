/*!
 * @file main.c
 * @brief Silent Step 6 Click example
 *
 * # Description
 * This example demonstrates the use of the Silent Step 6 Click board by driving the
 * motor in both directions for a desired number of steps.
 *
 * The demo application is composed of two sections :
 *
 * ## Application Init
 * Initializes the driver and performs the Click default configuration.
 *
 * ## Application Task
 * Drives the motor clockwise for 800 microsteps at 1/8 resolution, then
 * counter-clockwise for 800 microsteps at 1/16 and 1600 microsteps at 1/32,
 * with 2 seconds delay on driving mode change. All data is being logged on
 * the USB UART where you can track the program flow.
 *
 * @note
 * Connect each motor winding to its own output terminal pair and supply VIN.
 * Match the current range, wiper, and board jumpers to the motor, and match
 * VCC SEL and the I2C address to the MCU and application configuration.
 * The movements are one half revolution followed by two quarter revolutions
 * for a 200-step motor. The bridge is disabled between movements.
 *
 * @author Stefan Filipovic
 *
 */

#include "board.h"
#include "log.h"
#include "silentstep6.h"

#ifndef MIKROBUS_POSITION_SILENTSTEP6
    #define MIKROBUS_POSITION_SILENTSTEP6 MIKROBUS_1
#endif

static silentstep6_t silentstep6;  /**< Click context object. */
static log_t logger;               /**< Logger context object. */

void application_init ( void )
{
    log_cfg_t log_cfg;  /**< Logger config object. */
    silentstep6_cfg_t silentstep6_cfg;  /**< Click config object. */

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
    silentstep6_cfg_setup( &silentstep6_cfg );
    SILENTSTEP6_MAP_MIKROBUS( silentstep6_cfg, MIKROBUS_POSITION_SILENTSTEP6 );
    err_t init_flag = silentstep6_init( &silentstep6, &silentstep6_cfg );
    if ( SILENTSTEP6_OK != init_flag )
    {
        log_error( &logger, " Communication init." );
        for ( ; ; );
    }
    
    if ( SILENTSTEP6_ERROR == silentstep6_default_cfg ( &silentstep6 ) )
    {
        log_error( &logger, " Default configuration." );
        for ( ; ; );
    }

    log_info( &logger, " Application Task " );
}

void application_task ( void )
{
    err_t error_flag;

    // 800 pulses at 1/8 resolution equal 100 full motor steps.
    log_printf ( &logger, " Move 800 microsteps clockwise, resolution: 1/8, speed: slow\r\n\n" );
    silentstep6_set_direction ( &silentstep6, SILENTSTEP6_DIR_CW );
    error_flag = silentstep6_set_step_res ( &silentstep6, SILENTSTEP6_MRES_8 );
    if ( SILENTSTEP6_OK == error_flag )
    {
        error_flag = silentstep6_drive_motor ( &silentstep6, 800, SILENTSTEP6_SPEED_SLOW );
        Delay_ms ( 1000 );
        Delay_ms ( 1000 );
    }

    if ( SILENTSTEP6_OK == error_flag )
    {
        // 800 pulses at 1/16 resolution equal 50 full motor steps.
        log_printf ( &logger, " Move 800 microsteps counter-clockwise, resolution: 1/16, speed: medium\r\n\n" );
        silentstep6_set_direction ( &silentstep6, SILENTSTEP6_DIR_CCW );
        error_flag = silentstep6_set_step_res ( &silentstep6, SILENTSTEP6_MRES_16 );
        if ( SILENTSTEP6_OK == error_flag )
        {
            error_flag = silentstep6_drive_motor ( &silentstep6, 800, SILENTSTEP6_SPEED_MEDIUM );
            Delay_ms ( 1000 );
            Delay_ms ( 1000 );
        }
    }

    if ( SILENTSTEP6_OK == error_flag )
    {
        // 1600 pulses at 1/32 resolution equal 50 full motor steps.
        log_printf ( &logger, " Move 1600 microsteps counter-clockwise, resolution: 1/32, speed: fast\r\n\n" );
        silentstep6_set_direction ( &silentstep6, SILENTSTEP6_DIR_CCW );
        error_flag = silentstep6_set_step_res ( &silentstep6, SILENTSTEP6_MRES_32 );
        if ( SILENTSTEP6_OK == error_flag )
        {
            error_flag = silentstep6_drive_motor ( &silentstep6, 1600, SILENTSTEP6_SPEED_FAST );
            Delay_ms ( 1000 );
            Delay_ms ( 1000 );
        }
    }

    if ( SILENTSTEP6_OK != error_flag )
    {
        // Release the bridge through the reset pin even if I2C communication failed.
        silentstep6_reset_exp( &silentstep6 );
        log_error( &logger, " Motor communication." );
        for ( ; ; );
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

// ------------------------------------------------------------------------ END
