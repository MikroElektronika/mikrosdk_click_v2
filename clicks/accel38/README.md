
---
# Accel 38 Click

> [Accel 38 Click](https://www.mikroe.com/?pid_product=MIKROE-7156) demo application is developed using
the [NECTO Studio](https://www.mikroe.com/necto), ensuring compatibility with [mikroSDK](https://www.mikroe.com/mikrosdk)'s
open-source libraries and tools. Designed for plug-and-play implementation and testing, the demo is fully compatible with
all development, starter, and mikromedia boards featuring a [mikroBUS&trade;](https://www.mikroe.com/mikrobus) socket.

<p align="center">
  <img src="https://www.mikroe.com/?pid_product=MIKROE-7156&image=1" height=300px>
</p>

---

#### Click Library

- **Author**        : Milan Ivancic
- **Date**          : Sep 2026.
- **Type**          : I2C/SPI type

# Software Support

## Example Description

> This example demonstrates the use of Accel 38 Click board by reading and
displaying the accelerometer data (X, Y, and Z axis) and the internal
temperature measurement in degrees Celsius.

### Example Libraries

- MikroSDK.Board
- MikroSDK.Log
- Click.Accel38

### Example Key Functions

- `accel38_cfg_setup` This function initializes Click configuration structure to initial values.
```c
void accel38_cfg_setup ( accel38_cfg_t *cfg );
```

- `accel38_init` This function initializes all necessary pins and peripherals used for this Click board.
```c
err_t accel38_init ( accel38_t *ctx, accel38_cfg_t *cfg );
```

- `accel38_default_cfg` This function executes a default configuration of Accel 38 Click board.
```c
err_t accel38_default_cfg ( accel38_t *ctx );
```

- `accel38_get_accel` This function reads the X, Y and Z axis acceleration data and converts it to g.
```c
err_t accel38_get_accel ( accel38_t *ctx, accel38_axes_t *accel );
```

- `accel38_get_temp` This function reads the internal temperature data and converts it to degrees Celsius.
```c
err_t accel38_get_temp ( accel38_t *ctx, float *temp );
```

- `accel38_get_it0_pin` This function returns the logic state of the IT0 pin.
```c
uint8_t accel38_get_it0_pin ( accel38_t *ctx );
```

### Application Init

> Initializes the driver and performs the Click default configuration.

```c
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
```

### Application Task

> Waits for the data-ready signal on the IT0 pin, then reads the accelerometer
and temperature measurements and displays the results on the USB UART
approximately every 100 ms.

```c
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
```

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
