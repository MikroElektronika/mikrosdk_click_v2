/*!
 * @file main.c
 * @brief EtherCAT Click example
 *
 * # Description
 * This example demonstrates the use of EtherCAT Click board by exchanging two values, Trigger and
 * Counter, with an EtherCAT MainDevice (master), such as a PC with TwinCAT. The MainDevice writes
 * Trigger to start or stop the counting, and reads the count from Counter. Both values are in the
 * User RAM, a small memory in the LAN9252 that the MCU and the MainDevice share.
 *
 * The demo application is composed of two sections :
 *
 * ## Application Init
 * Initializes the driver and performs the Click default configuration, which checks that the EEPROM
 * on the Click board selects SPI. After that, it displays the LAN9252 revision, and sets Trigger
 * and Counter to 0.
 *
 * ## Application Task
 * Reads Trigger every second. While Trigger is 1, it increases Counter by 1, writes it to the
 * User RAM and displays it on the USB UART.
 *
 * @note
 * The EEPROM on the Click board must hold a configuration that selects SPI. Otherwise, the
 * application init reports an error.
 * Connect the MainDevice to port A with a direct cable, not over a router or a network switch.
 * The example does not include an EtherCAT protocol stack, so the Click stays in the INIT state.
 * This is expected, and Trigger and Counter work in this state.
 * To run the counter from TwinCAT:
 * 1. Scan for devices. TwinCAT adds an EtherCAT device, and the Click is the box below it.
 * 2. Select the EtherCAT device, open its Online tab, right-click the box, and select Advanced Settings.
 * 3. Open ESC Access > Memory.
 * 4. Set Start Offset to 0F80 and Length to 0004, leave Compact View off, and click Reload.
 * 5. Change the value at 0F80 (Trigger) to 1, and click Write.
 * 6. Turn on Auto Reload to see the value at 0F82 (Counter) increase every second.
 * 7. To pause the counter, turn off Auto Reload, change the value at 0F80 back to 0, and click Write.
 *
 * @author Stefan Filipovic
 *
 */

#include "board.h"
#include "log.h"
#include "ethercat.h"

#ifndef MIKROBUS_POSITION_ETHERCAT
    #define MIKROBUS_POSITION_ETHERCAT MIKROBUS_1
#endif

// Trigger (0x0F80) and Counter (0x0F82) locations in the LAN9252 User RAM.
#define APP_TRIGGER_REG                 ETHERCAT_CSR_USER_RAM
#define APP_COUNTER_REG                 ( ETHERCAT_CSR_USER_RAM + 2U )
#define APP_REGISTER_SIZE               2
#define APP_TRIGGER_START               1U

static ethercat_t ethercat;
static log_t logger;

static void application_init ( void )
{
    log_cfg_t log_cfg;  /**< Logger config object. */
    ethercat_cfg_t ethercat_cfg;  /**< Click config object. */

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
    if ( LOG_ERROR == log_init( &logger, &log_cfg ) )
    {
        for ( ; ; ) { }
    }
    log_info( &logger, " Application Init " );

    // Click initialization.
    ethercat_cfg_setup( &ethercat_cfg );
    ETHERCAT_MAP_MIKROBUS( ethercat_cfg, MIKROBUS_POSITION_ETHERCAT );
    if ( SPI_MASTER_ERROR == ethercat_init( &ethercat, &ethercat_cfg ) )
    {
        log_error( &logger, " Communication init." );
        for ( ; ; ) { }
    }
    
    if ( ETHERCAT_ERROR == ethercat_default_cfg ( &ethercat ) )
    {
        log_error( &logger, " Default configuration." );
        for ( ; ; ) { }
    }

    uint16_t version = 0;
    if ( ETHERCAT_ERROR == ethercat_get_version( &ethercat, &version ) )
    {
        log_error( &logger, " Could not read the LAN9252 revision." );
        for ( ; ; ) { }
    }
    log_printf( &logger, "LAN9252 revision: 0x%.4X\r\n", version );

    // The User RAM content is undefined after a reset.
    err_t error_flag = ethercat_write_csr( &ethercat, APP_TRIGGER_REG, 0U, APP_REGISTER_SIZE );
    if ( ETHERCAT_OK == error_flag )
    {
        error_flag = ethercat_write_csr( &ethercat, APP_COUNTER_REG, 0U, APP_REGISTER_SIZE );
    }
    if ( ETHERCAT_OK != error_flag )
    {
        log_error( &logger, " Could not initialize LAN9252 User RAM." );
        for ( ; ; ) { }
    }
    log_printf( &logger, "Write 1 to Trigger at 0x%.4X and read Counter at 0x%.4X.\r\n",
                ( uint16_t ) APP_TRIGGER_REG, ( uint16_t ) APP_COUNTER_REG );
    log_info( &logger, " Application Task " );
}

static void application_task ( void )
{
    uint32_t trigger = 0;
    err_t error_flag = ethercat_read_csr( &ethercat, APP_TRIGGER_REG, &trigger, APP_REGISTER_SIZE );

    if ( ( ETHERCAT_OK == error_flag ) && ( APP_TRIGGER_START == trigger ) )
    {
        static uint16_t counter = 0;

        counter++;
        error_flag = ethercat_write_csr( &ethercat, APP_COUNTER_REG, counter, APP_REGISTER_SIZE );
        if ( ETHERCAT_OK == error_flag )
        {
            log_printf( &logger, "Counter: %u\r\n", counter );
        }
    }
    if ( ETHERCAT_OK != error_flag )
    {
        log_error( &logger, " Could not access the LAN9252 User RAM." );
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
