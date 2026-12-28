/*!
 * @file main.c
 * @brief Line Follower 2 Click Example.
 *
 * # Description
 * This example demonstrates the use of Line Follower 2 Click board by reading
 * the state of all five sensors and decoding the position of the
 * line below the sensor array into a movement direction.
 *
 * The demo application is composed of two sections :
 *
 * ## Application Init
 * Initializes the logger and the Line Follower 2 Click driver.
 *
 * ## Application Task
 * Reads the state of all five sensors and the decoded movement direction, and
 * displays the results on the USB UART. The results are displayed only when the
 * sensor state changes.
 *
 * @note
 * The OT1 sensor shares the CS pin with the ClickID interface through an
 * on-board SW1 switch which must be set to the correct position to
 * select the OT1 sensor branch.
 *
 * @author Milan Ivancic
 *
 */

#include "board.h"
#include "log.h"
#include "linefollower2.h"

#ifndef MIKROBUS_POSITION_LINEFOLLOWER2
    #define MIKROBUS_POSITION_LINEFOLLOWER2 MIKROBUS_1
#endif

static linefollower2_t linefollower2;   /**< Line Follower 2 Click driver object. */
static log_t logger;    /**< Logger object. */

/* Previous sensor state */
static uint8_t sensors_old = LINEFOLLOWER2_SENSOR_STATE_INVALID;

/**
 * @brief Line Follower 2 log direction function.
 * @details This function displays the decoded movement direction on the USB UART.
 * @param[in] direction : Decoded movement direction.
 * @return Nothing.
 * @note None.
 */
static void linefollower2_log_direction ( uint8_t direction );

void application_init ( void ) 
{
    log_cfg_t log_cfg;  /**< Logger config object. */
    linefollower2_cfg_t linefollower2_cfg;  /**< Click config object. */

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
    linefollower2_cfg_setup( &linefollower2_cfg );
    LINEFOLLOWER2_MAP_MIKROBUS( linefollower2_cfg, MIKROBUS_POSITION_LINEFOLLOWER2 );
    if ( DIGITAL_OUT_UNSUPPORTED_PIN == linefollower2_init( &linefollower2, &linefollower2_cfg ) ) 
    {
        log_error( &logger, " Communication init." );
        for ( ; ; );
    }
    
    log_info( &logger, " Application Task " );
}

void application_task ( void ) 
{
    uint8_t sensors = LINEFOLLOWER2_SENSOR_NONE;
    uint8_t direction = LINEFOLLOWER2_DIR_TRACKING_LOST;

    sensors = linefollower2_read_sensors( &linefollower2 );
    if ( sensors_old != sensors )
    {
        sensors_old = sensors;
        direction = linefollower2_get_direction( &linefollower2 );
        log_printf( &logger, " OT1-OT5: " );
        for ( uint8_t cnt = 0; LINEFOLLOWER2_SENSOR_NUM > cnt; cnt++ )
        {
            if ( sensors & ( LINEFOLLOWER2_SENSOR_OT1 << cnt ) )
            {
                log_printf( &logger, "1 " );
            }
            else
            {
                log_printf( &logger, "0 " );
            }
        }
        log_printf( &logger, "\r\nDirection: " );
        linefollower2_log_direction ( direction );
    }
    Delay_10ms( );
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

static void linefollower2_log_direction ( uint8_t direction )
{
    switch ( direction )
    {
        case LINEFOLLOWER2_DIR_STRAIGHT:
        {
            log_printf( &logger, "STRAIGHT\r\n" );
            break;
        }
        case LINEFOLLOWER2_DIR_LEFT:
        {
            log_printf( &logger, "LEFT\r\n" );
            break;
        }
        case LINEFOLLOWER2_DIR_RIGHT:
        {
            log_printf( &logger, "RIGHT\r\n" );
            break;
        }
        case LINEFOLLOWER2_DIR_SHARP_LEFT:
        {
            log_printf( &logger, "SHARP LEFT\r\n" );
            break;
        }
        case LINEFOLLOWER2_DIR_SHARP_RIGHT:
        {
            log_printf( &logger, "SHARP RIGHT\r\n" );
            break;
        }
        default:
        {
            log_printf( &logger, "TRACKING LOST\r\n" );
            break;
        }
    }
}

// ------------------------------------------------------------------------ END
