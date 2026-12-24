/*!
 * @file main.c
 * @brief 1x2 RGB Click example
 *
 * # Description
 * This example demonstrates the use of the 1x2 RGB Click board by cycling both
 * RGB LEDs through a set of predefined colors.
 *
 * The demo application is composed of two sections :
 *
 * ## Application Init
 * Initializes the driver and performs the Click default configuration.
 *
 * ## Application Task
 * Sets a new color on both RGB LEDs once per second and displays the selected
 * colors on the USB UART. The two LEDs are driven one step apart in the color
 * sequence, so that they always show two different colors at the same time.
 *
 * @author Milan Ivancic
 *
 */

#include "board.h"
#include "log.h"
#include "c1x2rgb.h"

#ifndef MIKROBUS_POSITION_1X2RGB
    #define MIKROBUS_POSITION_1X2RGB MIKROBUS_1
#endif

// Application Demo makros
#define DEMO_CHANNEL_NUM    3
#define DEMO_COLOR_NUM      7
#define DEMO_NAME_LEN       8
#define DEMO_PWM_OFF        0x0000
#define DEMO_PWM_ON         0x0FFF

static c1x2rgb_t c1x2rgb;
static log_t logger;

// Application Demo color table
static uint16_t demo_color[ DEMO_COLOR_NUM ][ DEMO_CHANNEL_NUM ] = 
{
    { DEMO_PWM_ON,  DEMO_PWM_OFF, DEMO_PWM_OFF },   // RED
    { DEMO_PWM_OFF, DEMO_PWM_ON,  DEMO_PWM_OFF },   // GREEN
    { DEMO_PWM_OFF, DEMO_PWM_OFF, DEMO_PWM_ON  },   // BLUE 
    { DEMO_PWM_ON,  DEMO_PWM_ON,  DEMO_PWM_OFF },   // YELLOW
    { DEMO_PWM_OFF, DEMO_PWM_ON,  DEMO_PWM_ON  },   // CYAN
    { DEMO_PWM_ON,  DEMO_PWM_OFF, DEMO_PWM_ON  },   // MAGENTA
    { DEMO_PWM_ON,  DEMO_PWM_ON,  DEMO_PWM_ON  }    // WHITE
};

// Application Demo color names used for logging
static char demo_color_name[ DEMO_COLOR_NUM ][ DEMO_NAME_LEN ] = 
{
    "RED", "GREEN", "BLUE", "YELLOW", "CYAN", "MAGENTA", "WHITE"
};
 
void application_init ( void ) 
{
    log_cfg_t log_cfg;  /**< Logger config object. */
    c1x2rgb_cfg_t c1x2rgb_cfg;  /**< Click config object. */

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
    c1x2rgb_cfg_setup( &c1x2rgb_cfg );
    C1X2RGB_MAP_MIKROBUS( c1x2rgb_cfg, MIKROBUS_POSITION_1X2RGB );
    if ( I2C_MASTER_ERROR == c1x2rgb_init( &c1x2rgb, &c1x2rgb_cfg ) ) 
    {
        log_error( &logger, " Communication init." );
        for ( ; ; );
    }
    
    if ( C1X2RGB_ERROR == c1x2rgb_default_cfg ( &c1x2rgb ) )
    {
        log_error( &logger, " Default configuration." );
        for ( ; ; );
    }
    
    log_info( &logger, " Application Task " );
}

void application_task ( void ) 
{
    /* Loop through all 7 Demo colors */
    for ( uint8_t ld2_color_cnt = 0; ld2_color_cnt < DEMO_COLOR_NUM; ld2_color_cnt++ )
    {
        /* Keep LD3 color counter one above LD2 color counter */
        uint8_t ld3_color_cnt = ( ld2_color_cnt + 1 ) % DEMO_COLOR_NUM;
        err_t error_flag = C1X2RGB_OK;

        error_flag |= c1x2rgb_set_led_color ( &c1x2rgb, C1X2RGB_LED_1, 
                                              demo_color[ ld2_color_cnt ][ 0 ], 
                                              demo_color[ ld2_color_cnt ][ 1 ], 
                                              demo_color[ ld2_color_cnt ][ 2 ] );
        error_flag |= c1x2rgb_set_led_color ( &c1x2rgb, C1X2RGB_LED_2, 
                                              demo_color[ ld3_color_cnt ][ 0 ], 
                                              demo_color[ ld3_color_cnt ][ 1 ], 
                                              demo_color[ ld3_color_cnt ][ 2 ] );

        if ( C1X2RGB_OK == error_flag )
        {
            log_printf( &logger, " LED 1: %s\r\n", demo_color_name[ ld2_color_cnt ] );
            log_printf( &logger, " LED 2: %s\r\n\n", demo_color_name[ ld3_color_cnt ] );
        }
        else
        {
            log_error( &logger, " Set LED color." );
        }
        Delay_ms( 1000 );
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
