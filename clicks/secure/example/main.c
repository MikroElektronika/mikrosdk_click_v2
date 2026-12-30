/*!
 * @file main.c
 * @brief Secure Click example
 *
 * # Description
 * This example demonstrates the use of Secure Click board by calculating the SHA-256 hash of a
 * message, and by signing the hash with a private key that never leaves the ATECC508A chip.
 *
 * The demo application is composed of two sections :
 *
 * ## Application Init
 * Initializes the driver, and displays the chip revision, serial number and lock status. If the
 * chip has a private key, it also displays the public key that belongs to it.
 *
 * ## Application Task
 * Calculates and displays the hash of the message every 2 seconds. If the chip has a private key,
 * it also displays a random number, signs the hash, and checks the signature twice: with the same
 * hash, and with a changed hash, for which the signature must not be valid.
 *
 * ## Additional Function
 * - static void secure_log_buf_hex ( uint8_t *buf, uint8_t len )
 * - static void secure_log_yes_no ( uint8_t state )
 * - static err_t secure_sign_and_check ( uint8_t *hash )
 * - static err_t secure_prepare_chip ( void )
 *
 * @note
 * The random number and the signature need a chip with a locked configuration zone and a private
 * key, which a new chip does not have. The lock can never be undone, so by default the example
 * does not lock the chip, and displays only the hash. To see all steps, set the DEMO_PREPARE_CHIP
 * macro to 1. The example then permanently locks the configuration zone with its current settings,
 * and creates a private key in slot 0. If the zone is already locked, the example creates the key
 * only if the slot does not have one. A real product must also lock the data zone, because the
 * access settings of the slots do not apply before that. The example does not do this.
 *
 * @author Stefan Filipovic
 *
 */

#include "board.h"
#include "log.h"
#include "secure.h"

#ifndef MIKROBUS_POSITION_SECURE
    #define MIKROBUS_POSITION_SECURE MIKROBUS_1
#endif

// Set to 1 to permanently lock the configuration zone and create a private key. The lock can never be undone.
#define DEMO_PREPARE_CHIP 0

// Slot of the private key.
#define DEMO_KEY_SLOT 0U

static secure_t secure;
static log_t logger;

// Private key status (1 if the slot has a private key), and the public key that belongs to it.
static uint8_t key_ready = 0;
static uint8_t public_key[ SECURE_PUBLIC_KEY_SIZE ] = { 0 };

/**
 * @brief Secure log buffer hex function.
 * @details This function displays the bytes from the buffer as hexadecimal values on the USB UART.
 * @param[in] buf : Buffer to display.
 * @param[in] len : Number of bytes.
 * @return None.
 * @note None.
 */
static void secure_log_buf_hex ( uint8_t *buf, uint8_t len );

/**
 * @brief Secure log yes or no function.
 * @details This function displays "yes" or "no" on the USB UART.
 * @param[in] state : 1 for "yes", 0 for "no".
 * @return None.
 * @note None.
 */
static void secure_log_yes_no ( uint8_t state );

/**
 * @brief Secure sign and check function.
 * @details This function reads a random number, signs the hash, checks the signature with the same
 * hash and with a changed hash, and displays the results on the USB UART.
 * @param[in,out] hash : SHA-256 hash (32 bytes). This function changes one bit of it.
 * @return @li @c  0 - Success,
 *         @li @c -1 - Error.
 * See #err_t definition for detailed explanation.
 * @note None.
 */
static err_t secure_sign_and_check ( uint8_t *hash );

#if ( 1 == DEMO_PREPARE_CHIP )
/**
 * @brief Secure prepare chip function.
 * @details This function permanently locks the configuration zone, and creates a private key. If
 * the zone is already locked, it creates the key only if the slot does not have one.
 * @return @li @c  0 - Success,
 *         @li @c -1 - Error.
 * See #err_t definition for detailed explanation.
 * @note The lock can never be undone.
 */
static err_t secure_prepare_chip ( void );
#endif

static void application_init ( void )
{
    log_cfg_t log_cfg;  /**< Logger config object. */
    secure_cfg_t secure_cfg;  /**< Click config object. */
    uint8_t revision[ SECURE_REVISION_SIZE ] = { 0 };
    uint8_t serial_num[ SECURE_SERIAL_NUM_SIZE ] = { 0 };
    uint8_t config_locked = 0;
    uint8_t data_locked = 0;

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
    secure_cfg_setup( &secure_cfg );
    SECURE_MAP_MIKROBUS( secure_cfg, MIKROBUS_POSITION_SECURE );
    if ( I2C_MASTER_ERROR == secure_init( &secure, &secure_cfg ) )
    {
        log_error( &logger, " Communication init." );
        for ( ; ; ) { }
    }

    if ( SECURE_ERROR == secure_get_revision( &secure, revision ) )
    {
        log_error( &logger, " Read revision." );
        for ( ; ; ) { }
    }
    log_printf( &logger, " Revision: " );
    secure_log_buf_hex( revision, SECURE_REVISION_SIZE );

    if ( SECURE_ERROR == secure_get_serial_num( &secure, serial_num ) )
    {
        log_error( &logger, " Read serial number." );
        for ( ; ; ) { }
    }
    log_printf( &logger, " Serial number: " );
    secure_log_buf_hex( serial_num, SECURE_SERIAL_NUM_SIZE );

    #if ( 1 == DEMO_PREPARE_CHIP )
    if ( SECURE_ERROR == secure_prepare_chip( ) )
    {
        log_error( &logger, " Prepare chip (status: 0x%.2X).", ( uint16_t ) secure.status );
        for ( ; ; ) { }
    }
    #endif

    if ( SECURE_ERROR == secure_get_lock_status( &secure, &config_locked, &data_locked ) )
    {
        log_error( &logger, " Read lock status." );
        for ( ; ; ) { }
    }
    log_printf( &logger, " Configuration zone locked: " );
    secure_log_yes_no( config_locked );
    log_printf( &logger, " Data zone locked: " );
    secure_log_yes_no( data_locked );

    // The chip can have a private key only if the configuration zone is locked.
    if ( 1U == config_locked )
    {
        if ( SECURE_ERROR == secure_check_key( &secure, DEMO_KEY_SLOT, &key_ready ) )
        {
            log_error( &logger, " Check private key." );
            for ( ; ; ) { }
        }
    }
    log_printf( &logger, " Private key in slot %u: ", ( uint16_t ) DEMO_KEY_SLOT );
    secure_log_yes_no( key_ready );

    if ( 1U == key_ready )
    {
        if ( SECURE_ERROR == secure_get_public_key( &secure, DEMO_KEY_SLOT, public_key ) )
        {
            log_error( &logger, " Read public key." );
            for ( ; ; ) { }
        }
        log_printf( &logger, " Public key: " );
        secure_log_buf_hex( public_key, SECURE_PUBLIC_KEY_SIZE );
    }
    else
    {
        log_printf( &logger, " Only the hash is displayed, see the note in main.c\r\n" );
    }

    log_info( &logger, " Application Task " );
}

static void application_task ( void )
{
    static const char text[ ] = "MIKROE - Secure Click";
    char message[ sizeof ( text ) ] = { 0 };
    uint8_t hash[ SECURE_HASH_SIZE ] = { 0 };
    err_t error_flag;

    ( void ) memcpy( message, text, sizeof ( text ) );

    // The zero byte at the end of the text is not a part of the message.
    error_flag = secure_calculate_sha256( &secure, ( uint8_t * ) message, ( uint16_t ) sizeof ( message ) - 1U, hash );
    if ( SECURE_OK == error_flag )
    {
        log_printf( &logger, " Message: %s\r\n", message );
        log_printf( &logger, " SHA-256 hash: " );
        secure_log_buf_hex( hash, SECURE_HASH_SIZE );
    }
    if ( ( SECURE_OK == error_flag ) && ( 1U == key_ready ) )
    {
        error_flag = secure_sign_and_check( hash );
    }
    if ( SECURE_OK != error_flag )
    {
        log_error( &logger, " Command failed (status: 0x%.2X).", ( uint16_t ) secure.status );
    }
    log_printf( &logger, "\r\n" );
    Delay_ms ( 1000 );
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

static void secure_log_buf_hex ( uint8_t *buf, uint8_t len )
{
    for ( uint8_t cnt = 0; cnt < len; cnt++ )
    {
        log_printf( &logger, "%.2X", ( uint16_t ) buf[ cnt ] );
    }
    log_printf( &logger, "\r\n" );
}

static void secure_log_yes_no ( uint8_t state )
{
    if ( 0U != state )
    {
        log_printf( &logger, "yes\r\n" );
    }
    else
    {
        log_printf( &logger, "no\r\n" );
    }
}

static err_t secure_sign_and_check ( uint8_t *hash )
{
    uint8_t random_num[ SECURE_RANDOM_NUM_SIZE ] = { 0 };
    uint8_t signature[ SECURE_SIGNATURE_SIZE ] = { 0 };
    uint8_t is_valid = 0;
    err_t error_flag = secure_get_random_num( &secure, random_num );

    if ( SECURE_OK == error_flag )
    {
        log_printf( &logger, " Random number: " );
        secure_log_buf_hex( random_num, SECURE_RANDOM_NUM_SIZE );
        error_flag = secure_sign_hash( &secure, DEMO_KEY_SLOT, hash, signature );
    }
    if ( SECURE_OK == error_flag )
    {
        log_printf( &logger, " Signature: " );
        secure_log_buf_hex( signature, SECURE_SIGNATURE_SIZE );
        error_flag = secure_verify_signature( &secure, hash, signature, public_key, &is_valid );
    }
    if ( SECURE_OK == error_flag )
    {
        log_printf( &logger, " Signature is valid for the hash: " );
        secure_log_yes_no( is_valid );

        // A change of one bit is enough to make the signature not valid.
        hash[ 0 ] ^= 0x01U;
        error_flag = secure_verify_signature( &secure, hash, signature, public_key, &is_valid );
    }
    if ( SECURE_OK == error_flag )
    {
        log_printf( &logger, " Signature is valid for a changed hash: " );
        secure_log_yes_no( is_valid );
    }
    return error_flag;
}

#if ( 1 == DEMO_PREPARE_CHIP )
static err_t secure_prepare_chip ( void )
{
    uint8_t config_locked = 0;
    uint8_t data_locked = 0;
    uint8_t is_valid = 0;
    err_t error_flag = secure_get_lock_status( &secure, &config_locked, &data_locked );

    if ( SECURE_OK == error_flag )
    {
        if ( 0U == config_locked )
        {
            // The slots of a new chip hold factory test data, so always create a key after the lock.
            log_printf( &logger, " Locking the configuration zone\r\n" );
            error_flag = secure_lock_config( &secure );
        }
        else
        {
            error_flag = secure_check_key( &secure, DEMO_KEY_SLOT, &is_valid );
        }
    }
    if ( ( SECURE_OK == error_flag ) && ( 0U == is_valid ) )
    {
        log_printf( &logger, " Creating a private key\r\n" );
        error_flag = secure_create_key( &secure, DEMO_KEY_SLOT, public_key );
    }
    return error_flag;
}
#endif

// ------------------------------------------------------------------------ END
