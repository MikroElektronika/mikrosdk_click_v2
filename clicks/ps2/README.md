
---
# PS 2 Click

> [PS 2 Click](https://www.mikroe.com/?pid_product=MIKROE-1576) demo application is developed using
the [NECTO Studio](https://www.mikroe.com/necto), ensuring compatibility with [mikroSDK](https://www.mikroe.com/mikrosdk)'s
open-source libraries and tools. Designed for plug-and-play implementation and testing, the demo is fully compatible with
all development, starter, and mikromedia boards featuring a [mikroBUS&trade;](https://www.mikroe.com/mikrobus) socket.

<p align="center">
  <img src="https://www.mikroe.com/?pid_product=MIKROE-1576&image=1" height=300px>
</p>

---

#### Click Library

- **Author**        : Stefan Filipovic
- **Date**          : Nov 2026.
- **Type**          : GPIO type

# Software Support

## Example Description

> This example displays the keys pressed on a PS/2 keyboard, or the bytes sent by a PS/2 mouse,
in the serial terminal.

### Example Libraries

- MikroSDK.Board
- MikroSDK.Log
- Click.PS2

### Example Key Functions

- `ps2_cfg_setup` This function initializes Click configuration structure to initial values.
```c
void ps2_cfg_setup ( ps2_cfg_t *cfg );
```

- `ps2_init` This function initializes all necessary pins and peripherals used for this Click board.
```c
err_t ps2_init ( ps2_t *ctx, ps2_cfg_t *cfg );
```

- `ps2_default_cfg` This function executes a default configuration of PS 2 Click board.
```c
err_t ps2_default_cfg ( ps2_t *ctx );
```

- `ps2_generic_write` This function sends one byte to the device, LSB first and with odd parity, and checks the acknowledge bit of the device.
```c
err_t ps2_generic_write ( ps2_t *ctx, uint8_t data_in );
```

- `ps2_generic_read` This function releases CLK, reads one byte from the device on the falling clock edges, and checks its start, parity and stop bits.
```c
err_t ps2_generic_read ( ps2_t *ctx, uint8_t *data_out );
```

- `ps2_read_id` This function sends PS2_CMD_READ_ID until the device replies with PS2_REPLY_ACK, up to 10 times, and then reads the device ID, which tells a keyboard from a mouse.
```c
err_t ps2_read_id ( ps2_t *ctx, uint8_t *device_id );
```

### Application Init

> Initializes the logger and PS/2 driver, reads the device ID, enables keyboard scanning or mouse
reporting, and checks the device acknowledgement.

```c
static void application_init ( void )
{
    log_cfg_t log_cfg;  /**< Logger config object. */
    ps2_cfg_t ps2_cfg;  /**< Click config object. */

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

    // Allow the peripheral to finish its power-on self-test before inhibiting CLK.
    Delay_1sec( );

    // Click initialization.
    ps2_cfg_setup( &ps2_cfg );
    PS2_MAP_MIKROBUS( ps2_cfg, MIKROBUS_POSITION_PS2 );
    if ( DIGITAL_IN_UNSUPPORTED_PIN == ps2_init( &ps2, &ps2_cfg ) )
    {
        log_error( &logger, " Communication init." );
        for ( ; ; ) { }
    }

    // Only the bytes of a keyboard are decoded. Read the ID before the device is enabled.
    if ( PS2_OK == ps2_read_id( &ps2, &device_id ) )
    {
        log_printf( &logger, " Device ID: 0x%.2X\r\n", ( uint16_t ) device_id );
    }

    if ( PS2_ERROR == ps2_default_cfg ( &ps2 ) )
    {
        log_error( &logger, " Default configuration." );
        for ( ; ; ) { }
    }
    
    log_info( &logger, " Application Task " );
}
```

### Application Task

> Reads one byte from the device. For a keyboard, it decodes the scan codes (set 2) and displays
the character (US layout) and the scan code of each pressed key. A key without a character, such as
Enter, is displayed only as its scan code. The bytes of a mouse are displayed in hexadecimal.

```c
static void application_task ( void )
{
    uint8_t received;
    err_t error_flag = ps2_generic_read( &ps2, &received );

    if ( PS2_NO_DATA != error_flag )
    {
        if ( PS2_OK == error_flag )
        {
            if ( PS2_ID_KEYBOARD == device_id )
            {
                ps2_log_key( received );
            }
            else
            {
                log_printf( &logger, "0x%.2X\r\n", ( uint16_t ) received );
            }
        }
        else
        {
            log_error( &logger, " PS/2 receive error %d", ( int16_t ) error_flag );
            Delay_100ms( );
        }
    }
}
```

### Note

> Connect the keyboard or mouse before power-up and provide 5 V on mikroBUS.
PS 2 Click pulls DAT (RST) and CLK (CS) up to 5 V through 1 kOhm resistors, so both host pins
must be 5 V tolerant and able to sink about 5 mA. If they are not, use a bidirectional open-drain
level translator that can sink this current on both lines.
Caps Lock changes the letters, but the example does not turn on its LED.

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
