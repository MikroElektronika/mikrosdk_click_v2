
---
# Secure Click

> [Secure Click](https://www.mikroe.com/?pid_product=MIKROE-2522) demo application is developed using
the [NECTO Studio](https://www.mikroe.com/necto), ensuring compatibility with [mikroSDK](https://www.mikroe.com/mikrosdk)'s
open-source libraries and tools. Designed for plug-and-play implementation and testing, the demo is fully compatible with
all development, starter, and mikromedia boards featuring a [mikroBUS&trade;](https://www.mikroe.com/mikrobus) socket.

<p align="center">
  <img src="https://www.mikroe.com/?pid_product=MIKROE-2522&image=1" height=300px>
</p>

---

#### Click Library

- **Author**        : Stefan Filipovic
- **Date**          : Dec 2026.
- **Type**          : I2C type

# Software Support

## Example Description

> This example demonstrates the use of Secure Click board by calculating the SHA-256 hash of a
message, and by signing the hash with a private key that never leaves the ATECC508A chip.

### Example Libraries

- MikroSDK.Board
- MikroSDK.Log
- Click.Secure

### Example Key Functions

- `secure_cfg_setup` This function initializes Click configuration structure to initial values.
```c
void secure_cfg_setup ( secure_cfg_t *cfg );
```

- `secure_init` This function initializes all necessary pins and peripherals used for this Click board.
```c
err_t secure_init ( secure_t *ctx, secure_cfg_t *cfg );
```

- `secure_get_random_num` This function reads a random number from the chip.
```c
err_t secure_get_random_num ( secure_t *ctx, uint8_t *random_num );
```

- `secure_calculate_sha256` This function sends a message to the chip, which calculates its SHA-256 hash.
```c
err_t secure_calculate_sha256 ( secure_t *ctx, uint8_t *message, uint16_t len, uint8_t *hash );
```

- `secure_sign_hash` This function creates an ECDSA signature of a hash with the private key in a slot.
```c
err_t secure_sign_hash ( secure_t *ctx, uint8_t slot, uint8_t *hash, uint8_t *signature );
```

- `secure_verify_signature` This function checks if a signature was created from the hash, with the private key that belongs to the public key.
```c
err_t secure_verify_signature ( secure_t *ctx, uint8_t *hash, uint8_t *signature, uint8_t *public_key, uint8_t *is_valid );
```

### Application Init

> Initializes the driver, and displays the chip revision, serial number and lock status. If the
chip has a private key, it also displays the public key that belongs to it.

```c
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
```

### Application Task

> Calculates and displays the hash of the message every 2 seconds. If the chip has a private key,
it also displays a random number, signs the hash, and checks the signature twice: with the same
hash, and with a changed hash, for which the signature must not be valid.

```c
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
```

### Note

> The random number and the signature need a chip with a locked configuration zone and a private
key, which a new chip does not have. The lock can never be undone, so by default the example
does not lock the chip, and displays only the hash. To see all steps, set the DEMO_PREPARE_CHIP
macro to 1. The example then permanently locks the configuration zone with its current settings,
and creates a private key in slot 0. If the zone is already locked, the example creates the key
only if the slot does not have one. A real product must also lock the data zone, because the
access settings of the slots do not apply before that. The example does not do this.

## Application Output

This Click board can be interfaced and monitored in two ways:
- **Application Output** - Use the "Application Output" window in Debug mode for real-time data monitoring.
Set it up properly by following [this tutorial](https://www.youtube.com/watch?v=ta5yyk1Woy4).
- **UART Terminal** - Monitor data via the UART Terminal using
a [USB to UART converter](https://www.mikroe.com/click/interface/usb?interface*=uart,uart). For detailed instructions,
check out [this tutorial](https://help.mikroe.com/necto/v2/Getting%20Started/Tools/UARTTerminalTool).

## Additional Notes and Information

The complete application code and a ready-to-use project are available through the NECTO Studio Package Manager for 
direct installation in the [NECTO Studio](https://www.mikroe.com/necto). The application code can also be found on
the MIKROE [GitHub](https://github.com/MikroElektronika/mikrosdk_click_v2) account.

---
