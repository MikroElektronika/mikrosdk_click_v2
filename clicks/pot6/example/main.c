/*!
 * @file main.c
 * @brief POT 6 Click Example.
 *
 * # Description
 * This example demonstrates the use of POT 6 Click board by reading and displaying
 * the potentiometer wiper voltage.
 *
 * The demo application is composed of two sections :
 *
 * ## Application Init
 * Initializes the driver and logger.
 *
 * ## Application Task
 * Reads the potentiometer wiper voltage and displays the result 
 * on the USB UART once per second.
 * 
 * @note
 * The on-board potentiometer has a logarithmic taper, therefore the wiper voltage
 * does not follow the shaft angle linearly.
 *
 * @author Milan Ivancic
 *
 */

#include "board.h"
#include "log.h"
#include "pot6.h"

#ifndef MIKROBUS_POSITION_POT6
    #define MIKROBUS_POSITION_POT6 MIKROBUS_1
#endif

static pot6_t pot6;   /**< POT 6 Click driver object. */
static log_t logger;    /**< Logger object. */

void application_init ( void )
{
    log_cfg_t log_cfg;  /**< Logger config object. */
    pot6_cfg_t pot6_cfg;  /**< Click config object. */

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
    pot6_cfg_setup( &pot6_cfg );
    POT6_MAP_MIKROBUS( pot6_cfg, MIKROBUS_POSITION_POT6 );
    err_t init_flag = pot6_init( &pot6, &pot6_cfg );
    if ( ( ADC_ERROR == init_flag ) || ( I2C_MASTER_ERROR == init_flag ) )
    {
        log_error( &logger, " Communication init." );
        for ( ; ; );
    }
    
    log_info( &logger, " Application Task " );
}

void application_task ( void ) 
{
    float voltage = 0;
    if ( POT6_OK == pot6_read_voltage_avg ( &pot6, POT6_NUM_CONVERSIONS, &voltage ) ) 
    {
        log_printf( &logger, " AN Voltage : %.3f[V]\r\n\n", voltage );
    }
    else
    {
        log_error( &logger, " Failed to read voltage." );
    }
    Delay_ms ( 1000 );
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
