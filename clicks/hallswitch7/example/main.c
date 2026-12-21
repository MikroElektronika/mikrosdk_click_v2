/*!
 * @file main.c
 * @brief Hall Switch 7 Click Example.
 *
 * # Description
 * This example demonstrates the use of the Hall Switch 7 Click board by
 * detecting which magnetic flux density direction is present near the TMAG5133 sensor
 * and logging the result via UART. 
 *
 * The demo application is composed of two sections :
 *
 * ## Application Init
 * Initializes the logger and the Hall Switch 7 Click driver.
 *
 * ## Application Task
 * Reads both sensor outputs every 100 ms and logs the detected magnetic
 * flux density direction. A message is logged only when the state changes.
 *
 * @author Milan Ivancic
 *
 */

#include "board.h"
#include "log.h"
#include "hallswitch7.h"

#ifndef MIKROBUS_POSITION_HALLSWITCH7
    #define MIKROBUS_POSITION_HALLSWITCH7 MIKROBUS_1
#endif

static hallswitch7_t hallswitch7;   /**< Hall Switch 7 Click driver object. */
static log_t logger;    /**< Logger object. */

void application_init ( void ) 
{
    log_cfg_t log_cfg;  /**< Logger config object. */
    hallswitch7_cfg_t hallswitch7_cfg;  /**< Click config object. */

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
    hallswitch7_cfg_setup( &hallswitch7_cfg );
    HALLSWITCH7_MAP_MIKROBUS( hallswitch7_cfg, MIKROBUS_POSITION_HALLSWITCH7 );
    if ( DIGITAL_OUT_UNSUPPORTED_PIN == hallswitch7_init( &hallswitch7, &hallswitch7_cfg ) ) 
    {
        log_error( &logger, " Communication init." );
        for ( ; ; );
    }
    
    log_info( &logger, " Application Task " );
}

void application_task ( void ) 
{
    static uint8_t flux_old = HALLSWITCH7_FLUX_UNINIT;
    uint8_t flux = hallswitch7_get_flux( &hallswitch7 );

    if ( flux != flux_old )
    {
        flux_old = flux;
        switch ( flux )
        {
            case HALLSWITCH7_POSITIVE_FLUX:
            {
                log_printf( &logger, " Magnetic flux density: positive\r\n" );
                break;
            }
            case HALLSWITCH7_NEGATIVE_FLUX:
            {
                log_printf( &logger, " Magnetic flux density: negative\r\n" );
                break;
            }
            case HALLSWITCH7_NO_FIELD:
            {
                log_printf( &logger, " No magnet detected\r\n" );
                break;
            }
            default:
            {
                log_printf( &logger, " Unknown state\r\n" );
                break;
            }
        }
    }

    Delay_ms ( 100 );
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
