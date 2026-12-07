/*!
 * @file main.c
 * @brief LED Driver 23 Click example
 *
 * # Description
 * This example demonstrates the use of LED Driver 23 Click board by changing
 * the LEDs dimming level and monitoring the FAIL indication pin.
 *
 * The demo application is composed of two sections :
 *
 * ## Application Init
 * Initializes the driver and performs the Click default configuration.
 *
 * ## Application Task
 * Changes the LEDs dimming level by setting the PWM duty cycle every 500ms.
 * The duty cycle percentage will be displayed on the USB UART. It also checks
 * the FAIL indication pin and displays it accordingly.
 *
 * @note
 * Each unused LED channel must be pulled down to GND with a 10 kOhm
 * resistor, otherwise the FAIL indication pin will be active
 * (datasheet page 19).
 *
 * @author Milan Ivancic
 *
 */

#include "board.h"
#include "log.h"
#include "leddriver23.h"

#ifndef MIKROBUS_POSITION_LEDDRIVER23
    #define MIKROBUS_POSITION_LEDDRIVER23 MIKROBUS_1
#endif

// Application demo macros
#define DUTY_CNT_MAX        10      /**< Number of duty cycle steps. */
#define DUTY_PCT_MAX        100     /**< Maximum duty cycle in percents. */

static leddriver23_t leddriver23;
static log_t logger;

void application_init ( void ) 
{
    log_cfg_t log_cfg;  /**< Logger config object. */
    leddriver23_cfg_t leddriver23_cfg;  /**< Click config object. */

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
    leddriver23_cfg_setup( &leddriver23_cfg );
    LEDDRIVER23_MAP_MIKROBUS( leddriver23_cfg, MIKROBUS_POSITION_LEDDRIVER23 );
    if ( PWM_ERROR == leddriver23_init( &leddriver23, &leddriver23_cfg ) )
    {
        log_error( &logger, " Communication init." );
        for ( ; ; );
    }
    
    if ( LEDDRIVER23_ERROR == leddriver23_default_cfg ( &leddriver23 ) )
    {
        log_error( &logger, " Default configuration." );
        for ( ; ; );
    }
    
    log_info( &logger, " Application Task " );
}

void application_task ( void ) 
{
    static int8_t duty_cnt = 1;
    static int8_t duty_inc = 1;
    float duty = duty_cnt / ( float ) DUTY_CNT_MAX;

    if ( LEDDRIVER23_PIN_STATE_LOW == leddriver23_get_fail_pin( &leddriver23 ) )
    {
        log_printf( &logger, " FAIL detected!\r\n" );
    }
    leddriver23_set_duty_cycle( &leddriver23, duty );
    log_printf( &logger, " Duty: %d%%\r\n", ( uint16_t ) ( duty_cnt * DUTY_PCT_MAX / DUTY_CNT_MAX ) );
    
    Delay_ms( 500 );
    
    if ( DUTY_CNT_MAX == duty_cnt ) 
    {
        duty_inc = -1;
    }
    else if ( 0 == duty_cnt ) 
    {
        duty_inc = 1;
    }
    duty_cnt += duty_inc;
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
