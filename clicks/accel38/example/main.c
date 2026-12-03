/*!
 * @file main.c
 * @brief Accel 38 Click example
 *
 * # Description
 * This example demonstrates the use of Accel 38 Click board by reading and
 * displaying the accelerometer data (X, Y, and Z axis) and the internal
 * temperature measurement in degrees Celsius.
 *
 * The demo application is composed of two sections :
 *
 * ## Application Init
 * Initializes the driver and performs the Click default configuration.
 *
 * ## Application Task
 * Waits for the data-ready signal on the IT0 pin, then reads the accelerometer
 * and temperature measurements and displays the results on the USB UART
 * approximately every 100 ms.
 *
 * @author Milan Ivancic
 *
 */

#include "board.h"
#include "log.h"
#include "accel38.h"

#ifndef MIKROBUS_POSITION_ACCEL38
    #define MIKROBUS_POSITION_ACCEL38 MIKROBUS_1
#endif

static accel38_t accel38;
static log_t logger;

void application_init ( void )
{
    log_cfg_t log_cfg;  /**< Logger config object. */
    accel38_cfg_t accel38_cfg;  /**< Click config object. */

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
    accel38_cfg_setup( &accel38_cfg );
    ACCEL38_MAP_MIKROBUS( accel38_cfg, MIKROBUS_POSITION_ACCEL38 );
    err_t init_flag = accel38_init( &accel38, &accel38_cfg );
    if ( ( I2C_MASTER_ERROR == init_flag ) || ( SPI_MASTER_ERROR == init_flag ) )
    {
        log_error( &logger, " Communication init." );
        for ( ; ; );
    }
    
    if ( ACCEL38_ERROR == accel38_default_cfg ( &accel38 ) )
    {
        log_error( &logger, " Default configuration." );
        for ( ; ; );
    }
    
    log_info( &logger, " Application Task " );
}

void application_task ( void )
{
    accel38_axes_t accel;
    float temperature = 0;

    if ( accel38_get_it0_pin( &accel38 ) )
    {
        if ( ACCEL38_OK == accel38_get_accel( &accel38, &accel ) )
        {
            log_printf( &logger, " Accel X: %.3f g\r\n", accel.x );
            log_printf( &logger, " Accel Y: %.3f g\r\n", accel.y );
            log_printf( &logger, " Accel Z: %.3f g\r\n", accel.z );
        }
        else
        {
            log_error( &logger, " Failed to get accel data" );
        }

        if ( ACCEL38_OK == accel38_get_temp( &accel38, &temperature ) )
        {
            log_printf( &logger, " Temperature: %.1f degC\r\n\n", temperature );
        }
        else
        {
            log_error( &logger, " Failed to get temperature" );
        }
        log_printf( &logger, " ----------------- \r\n" );

        Delay_ms( 100 );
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
