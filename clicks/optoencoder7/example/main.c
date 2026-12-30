/*!
 * @file main.c
 * @brief Opto Encoder 7 Click Example.
 *
 * # Description
 * This example demonstrates the use of Opto Encoder 7 Click board by pulsing
 * the emitter, measuring the reflected signal, and counting optical transitions.
 *
 * The demo application is composed of two sections :
 *
 * ## Application Init
 * Initializes the logger and driver and verifies communication with the ADC.
 *
 * ## Application Task
 * Samples the emitter-off and turn-on voltages and counts reflected-signal
 * transitions above the high threshold. A low threshold rearms detection.
 * Reports only the pulse count every APP_LOG_SAMPLES successful reads,
 * including when no pulses are detected.
 *
 * @note
 * Set VOUT SEL to I2C, and EMI SEL to OP. Place a white paper target close
 * to U2 and adjust the thresholds for its reflectivity.
 *
 * @author Stefan Filipovic
 *
 */

#include "board.h"
#include "log.h"
#include "optoencoder7.h"

#ifndef MIKROBUS_POSITION_OPTOENCODER7
    #define MIKROBUS_POSITION_OPTOENCODER7 MIKROBUS_1
#endif

// Hysteresis thresholds for the emitter-on minus emitter-off signal [V].
#define APP_THRESHOLD_HIGH                    0.5f
#define APP_THRESHOLD_LOW                     0.35f
#define APP_LOG_SAMPLES                       100

static optoencoder7_t optoencoder7;   /**< Opto Encoder 7 Click driver object. */
static log_t logger;    /**< Logger object. */

void application_init ( void )
{
    log_cfg_t log_cfg;  /**< Logger config object. */
    optoencoder7_cfg_t optoencoder7_cfg;  /**< Click config object. */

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
    optoencoder7_cfg_setup( &optoencoder7_cfg );
    OPTOENCODER7_MAP_MIKROBUS( optoencoder7_cfg, MIKROBUS_POSITION_OPTOENCODER7 );
    err_t init_flag = optoencoder7_init( &optoencoder7, &optoencoder7_cfg );
    if ( ( ADC_ERROR == init_flag ) || ( I2C_MASTER_ERROR == init_flag ) )
    {
        log_error( &logger, " Communication init." );
        for ( ; ; );
    }
    
    if ( OPTOENCODER7_ERROR == optoencoder7_default_cfg ( &optoencoder7 ) )
    {
        log_error( &logger, " Default configuration." );
        for ( ; ; );
    }
    
    log_info( &logger, " Application Task " );
}

void application_task ( void ) 
{
    static uint32_t pulse_cnt = 0;
    static uint8_t pulse_active = 1;
    static uint16_t sample_cnt = 0;
    float reflection = 0.0f;

    if ( OPTOENCODER7_OK == optoencoder7_read_reflection( &optoencoder7, &reflection ) )
    {
        // Count changes in reflection, not the individual emitter drive pulses.
        if ( reflection <= APP_THRESHOLD_LOW )
        {
            // Require a low sample before the first pulse and after each detection.
            pulse_active = 0;
        }
        else if ( ( 0 == pulse_active ) && ( reflection >= APP_THRESHOLD_HIGH ) )
        {
            pulse_active = 1;
            pulse_cnt++;
        }

        sample_cnt++;
        if ( sample_cnt >= APP_LOG_SAMPLES )
        {
            log_printf( &logger, " Pulses: %lu\r\n", pulse_cnt );
            sample_cnt = 0;
        }
    }
    else
    {
        // Discard an uncertain edge after a failed sample and wait for a valid low level.
        pulse_active = 1;
        sample_cnt = 0;
        log_error( &logger, " Reflection read." );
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
