/*!
 * @file main.c
 * @brief Smart UPS Click Example.
 *
 * # Description
 * This example demonstrates the use of the Smart UPS Click board by charging the
 * on-board super capacitor from an external supply, reporting the operating mode,
 * the charging stage and the fault flags, and measuring the internal resistance
 * of the super capacitor once the charging is done.
 *
 * The demo application is composed of two sections :
 *
 * ## Application Init
 * Initializes the driver and performs the Click default configuration.
 *
 * ## Application Task
 * Reads the operating mode, the charging stage, the fault flags and the super
 * capacitor voltage once per second and displays the results on the USB UART.
 * After the charging is done, a single health measurement is performed and the
 * internal resistance of the super capacitor is displayed.
 *
 * @note
 * An external supply must be connected to the VABT (CN1) and GND (CN4) terminals,
 * otherwise the device does not respond over I2C. The charger runs only while the
 * supply stays above the boost wake-up threshold, which the default configuration 
 * sets to 10.3V.
 *
 * @author Milan Ivancic
 *
 */

#include "board.h"
#include "log.h"
#include "smartups.h"

#ifndef MIKROBUS_POSITION_SMARTUPS
    #define MIKROBUS_POSITION_SMARTUPS MIKROBUS_1
#endif

static smartups_t smartups;   /**< Smart UPS Click driver object. */
static log_t logger;    /**< Logger object. */
static uint8_t esr_done = 0;    /**< Health measurement flag. */

/**
 * @brief Smart UPS log status function.
 * @details This function displays the operating mode, the charging stage and all
 * asserted fault flags on the USB UART.
 * @param[in] ctrl_status : Content of the control status register.
 * @param[in] chgr_status : Content of the charger status register.
 * @param[in] fault_cond : Content of the fault condition register.
 * @return Nothing.
 * @note None.
 */
static void smartups_log_status ( uint8_t ctrl_status, uint8_t chgr_status, uint8_t fault_cond );

void application_init ( void )
{
    log_cfg_t log_cfg;  /**< Logger config object. */
    smartups_cfg_t smartups_cfg;  /**< Click config object. */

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
    smartups_cfg_setup( &smartups_cfg );
    SMARTUPS_MAP_MIKROBUS( smartups_cfg, MIKROBUS_POSITION_SMARTUPS );
    err_t init_flag = smartups_init( &smartups, &smartups_cfg );
    if ( ( ADC_ERROR == init_flag ) || ( I2C_MASTER_ERROR == init_flag ) )
    {
        log_error( &logger, " Communication init." );
        for ( ; ; );
    }
    
    if ( SMARTUPS_ERROR == smartups_default_cfg ( &smartups ) )
    {
        log_error( &logger, " Default configuration." );
        for ( ; ; );
    }
    
    log_info( &logger, " Application Task " );
}

void application_task ( void ) 
{
    uint8_t ctrl_status = 0;
    uint8_t chgr_status = 0;
    uint8_t fault_cond = 0;
    float voltage = 0;
    float esr = 0;
    err_t error_flag = SMARTUPS_OK;

    error_flag |= smartups_read_reg( &smartups, SMARTUPS_REG_CONTROL_STATUS, &ctrl_status );
    error_flag |= smartups_read_reg( &smartups, SMARTUPS_REG_CHGR_STATUS, &chgr_status );
    error_flag |= smartups_read_reg( &smartups, SMARTUPS_REG_FAULT_CONDITION, &fault_cond );
    error_flag |= smartups_read_voltage( &smartups, &voltage );

    if ( SMARTUPS_OK == error_flag ) 
    {
        smartups_log_status( ctrl_status, chgr_status, fault_cond );
        log_printf( &logger, " Capacitor voltage : %.3f[V]\r\n\n", voltage );

        if ( ( chgr_status & SMARTUPS_CHGR_STATUS_MODE_DONE ) && ( 0 == esr_done ) )
        {
            if ( SMARTUPS_OK == smartups_measure_esr( &smartups, &esr ) )
            {
                log_printf( &logger, " Internal resistance : %.1f[mOhm]\r\n\n", esr );
            }
            else
            {
                log_error( &logger, " Health measurement." );
            }
            esr_done = 1;
        }
    }
    else
    {
        log_error( &logger, " Communication." );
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

static void smartups_log_status ( uint8_t ctrl_status, uint8_t chgr_status, uint8_t fault_cond ) 
{
    if ( ctrl_status & SMARTUPS_STATUS_BST_ACTIVE )
    {
        log_printf( &logger, " Mode : boost\r\n" );
    }
    if ( ctrl_status & SMARTUPS_STATUS_CHGR_ACTIVE )
    {
        log_printf( &logger, " Mode : charger\r\n" );
    }
    if ( ctrl_status & SMARTUPS_STATUS_SOH_ACTIVE )
    {
        log_printf( &logger, " Mode : health detection\r\n" );
    }
    if ( ctrl_status & SMARTUPS_STATUS_STANDBY_ACTIVE )
    {
        log_printf( &logger, " Mode : standby\r\n" );
    }

    if ( chgr_status & SMARTUPS_CHGR_STATUS_MODE_CC )
    {
        log_printf( &logger, " Charging stage : constant current\r\n" );
    }
    if ( chgr_status & SMARTUPS_CHGR_STATUS_MODE_CV )
    {
        log_printf( &logger, " Charging stage : constant voltage\r\n" );
    }
    if ( chgr_status & SMARTUPS_CHGR_STATUS_MODE_DONE )
    {
        log_printf( &logger, " Charging stage : done\r\n" );
    }

    if ( fault_cond & SMARTUPS_FAULT_SYSTEM_OVP )
    {
        log_printf( &logger, " Fault : output overvoltage\r\n" );
    }
    if ( fault_cond & SMARTUPS_FAULT_TS_FAULT )
    {
        log_printf( &logger, " Fault : temperature out of range\r\n" );
    }
    if ( fault_cond & SMARTUPS_FAULT_TIMER_FAULT )
    {
        log_printf( &logger, " Fault : safety timer expired\r\n" );
    }
    if ( fault_cond & SMARTUPS_FAULT_BUB_OVP )
    {
        log_printf( &logger, " Fault : capacitor overvoltage\r\n" );
    }
    if ( fault_cond & SMARTUPS_FAULT_THRM_SD )
    {
        log_printf( &logger, " Fault : thermal shutdown\r\n" );
    }
}

// ------------------------------------------------------------------------ END
