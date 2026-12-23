
---
# GNSS 19 SY-D Click

> [GNSS 19 SY-D Click](https://www.mikroe.com/?pid_product=MIKROE-7071) demo application is developed using
the [NECTO Studio](https://www.mikroe.com/necto), ensuring compatibility with [mikroSDK](https://www.mikroe.com/mikrosdk)'s
open-source libraries and tools. Designed for plug-and-play implementation and testing, the demo is fully compatible with
all development, starter, and mikromedia boards featuring a [mikroBUS&trade;](https://www.mikroe.com/mikrobus) socket.

<p align="center">
  <img src="https://www.mikroe.com/?pid_product=MIKROE-7071&image=1" height=300px>
</p>

---

#### Click Library

- **Author**        : Stefan Filipovic
- **Date**          : Oct 2025.
- **Type**          : UART type

# Software Support

## Example Description

> This example demonstrates the use of GNSS 19 SY-D Click by reading and displaying the GNSS coordinates.

### Example Libraries

- MikroSDK.Board
- MikroSDK.Log
- Click.GNSS19SYD

### Example Key Functions

- `gnss19syd_cfg_setup` This function initializes Click configuration structure to initial values.
```c
void gnss19syd_cfg_setup ( gnss19syd_cfg_t *cfg );
```

- `gnss19syd_init` This function initializes all necessary pins and peripherals used for this Click board.
```c
err_t gnss19syd_init ( gnss19syd_t *ctx, gnss19syd_cfg_t *cfg );
```

- `gnss19syd_reset_device` This function resets the device by toggling the RST pin.
```c
void gnss19syd_reset_device ( gnss19syd_t *ctx );
```

- `gnss19syd_generic_read` This function reads a desired number of data bytes by using UART serial interface.
```c
err_t gnss19syd_generic_read ( gnss19syd_t *ctx, uint8_t *data_out, uint16_t len );
```

- `gnss19syd_parse_gga` This function parses the GGA data from the read response buffer.
```c
err_t gnss19syd_parse_gga ( uint8_t *rsp_buf, uint8_t gga_element, uint8_t *element_data );
```

### Application Init

> Initializes the driver and logger.

```c
void application_init ( void )
{
    log_cfg_t log_cfg;  /**< Logger config object. */
    gnss19syd_cfg_t gnss19syd_cfg;  /**< Click config object. */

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
    gnss19syd_cfg_setup( &gnss19syd_cfg );
    GNSS19SYD_MAP_MIKROBUS( gnss19syd_cfg, MIKROBUS_POSITION_GNSS19SYD );
    if ( UART_ERROR == gnss19syd_init( &gnss19syd, &gnss19syd_cfg ) ) 
    {
        log_error( &logger, " Communication init." );
        for ( ; ; );
    }
    
    log_info( &logger, " Application Task " );
}
```

### Application Task

> Reads the received data, parses the NMEA GGA info from it, and once it receives 
the position fix it will start displaying the coordinates on the USB UART.

```c
void application_task ( void )
{
    if ( GNSS19SYD_OK == gnss19syd_process( &gnss19syd ) ) 
    {
        gnss19syd_parser_application( app_buf );
    }
}
```

### Note

> Currently, there's no dedicated FW image that supports the NMEA communication protocol over I2C.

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
