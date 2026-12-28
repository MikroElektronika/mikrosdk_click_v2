
---
# Line Follower 2 Click

> [Line Follower 2 Click](https://www.mikroe.com/?pid_product=MIKROE-7101) demo application is developed using
the [NECTO Studio](https://www.mikroe.com/necto), ensuring compatibility with [mikroSDK](https://www.mikroe.com/mikrosdk)'s
open-source libraries and tools. Designed for plug-and-play implementation and testing, the demo is fully compatible with
all development, starter, and mikromedia boards featuring a [mikroBUS&trade;](https://www.mikroe.com/mikrobus) socket.

<p align="center">
  <img src="https://www.mikroe.com/?pid_product=MIKROE-7101&image=1" height=300px>
</p>

---

#### Click Library

- **Author**        : Milan Ivancic
- **Date**          : Aug 2026.
- **Type**          : GPIO type

# Software Support

## Example Description

> This example demonstrates the use of Line Follower 2 Click board by reading
the state of all five sensors and decoding the position of the
line below the sensor array into a movement direction.

### Example Libraries

- MikroSDK.Board
- MikroSDK.Log
- Click.LineFollower2

### Example Key Functions

- `linefollower2_cfg_setup` This function initializes Click configuration structure to initial values.
```c
void linefollower2_cfg_setup ( linefollower2_cfg_t *cfg );
```

- `linefollower2_init` This function initializes all necessary pins and peripherals used for this Click board.
```c
err_t linefollower2_init ( linefollower2_t *ctx, linefollower2_cfg_t *cfg );
```

- `linefollower2_read_sensors` This function reads the logic state of all five sensors and packs them into a single sensor mask.
```c
uint8_t linefollower2_read_sensors ( linefollower2_t *ctx );
```

- `linefollower2_get_direction` This function reads the sensor mask and decodes it into the movement direction.
```c
uint8_t linefollower2_get_direction ( linefollower2_t *ctx );
```

### Application Init

> Initializes the logger and the Line Follower 2 Click driver.

```c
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
```

### Application Task

> Reads the state of all five sensors and the decoded movement direction, and
displays the results on the USB UART. The results are displayed only when the
sensor state changes.

```c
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
```

### Note

> The OT1 sensor shares the CS pin with the ClickID interface through an
on-board SW1 switch which must be set to the correct position to
select the OT1 sensor branch.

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
