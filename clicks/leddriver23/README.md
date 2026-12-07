
---
# LED Driver 23 Click

> [LED Driver 23 Click](https://www.mikroe.com/?pid_product=MIKROE-7149) demo application is developed using
the [NECTO Studio](https://www.mikroe.com/necto), ensuring compatibility with [mikroSDK](https://www.mikroe.com/mikrosdk)'s
open-source libraries and tools. Designed for plug-and-play implementation and testing, the demo is fully compatible with
all development, starter, and mikromedia boards featuring a [mikroBUS&trade;](https://www.mikroe.com/mikrobus) socket.

<p align="center">
  <img src="https://www.mikroe.com/?pid_product=MIKROE-7149&image=1" height=300px>
</p>

---

#### Click Library

- **Author**        : Milan Ivancic
- **Date**          : Oct 2026.
- **Type**          : PWM type

# Software Support

## Example Description

> This example demonstrates the use of LED Driver 23 Click board by changing
the LEDs dimming level and monitoring the FAIL indication pin.

### Example Libraries

- MikroSDK.Board
- MikroSDK.Log
- Click.LEDDriver23

### Example Key Functions

- `leddriver23_cfg_setup` This function initializes Click configuration structure to initial values.
```c
void leddriver23_cfg_setup ( leddriver23_cfg_t *cfg );
```

- `leddriver23_init` This function initializes all necessary pins and peripherals used for this Click board.
```c
err_t leddriver23_init ( leddriver23_t *ctx, leddriver23_cfg_t *cfg );
```

- `leddriver23_default_cfg` This function executes a default configuration of LED Driver 23 Click board.
```c
err_t leddriver23_default_cfg ( leddriver23_t *ctx );
```

- `leddriver23_set_duty_cycle` This function sets the PWM duty cycle in percentages ( Range[ 0..1 ] ).
```c
err_t leddriver23_set_duty_cycle ( leddriver23_t *ctx, float duty_cycle );
```

- `leddriver23_pwm_start` This function starts the PWM module output.
```c
err_t leddriver23_pwm_start ( leddriver23_t *ctx );
```

- `leddriver23_get_fail_pin` This function returns the FAIL pin logic state.
```c
uint8_t leddriver23_get_fail_pin ( leddriver23_t *ctx );
```

### Application Init

> Initializes the driver and performs the Click default configuration.

```c
void application_init ( void ) 
{
    log_cfg_t log_cfg;  /**< Logger config object. */
    leddriver23_cfg_t leddriver23_cfg;  /**< Click config object. */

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
    leddriver23_cfg_setup( &leddriver23_cfg );
    LEDDRIVER23_MAP_MIKROBUS( leddriver23_cfg, MIKROBUS_POSITION_LEDDRIVER23 );
    if ( PWM_ERROR == leddriver23_init( &leddriver23, &leddriver23_cfg ) )
    {
        log_error( &logger, " Communication init." );
        for ( ; ; );
    }
    
    if ( LEDDRIVER23_ERROR == leddriver23_default_cfg ( &leddriver23 ) )
    {
        log_error( &logger, " Default configuration." );
        for ( ; ; );
    }
    
    log_info( &logger, " Application Task " );
}
```

### Application Task

> Changes the LEDs dimming level by setting the PWM duty cycle every 500ms.
The duty cycle percentage will be displayed on the USB UART. It also checks
the FAIL indication pin and displays it accordingly.

```c
void application_task ( void ) 
{
    static int8_t duty_cnt = 1;
    static int8_t duty_inc = 1;
    float duty = duty_cnt / ( float ) DUTY_CNT_MAX;

    if ( LEDDRIVER23_PIN_STATE_LOW == leddriver23_get_fail_pin( &leddriver23 ) )
    {
        log_printf( &logger, " FAIL detected!\r\n" );
    }
    leddriver23_set_duty_cycle( &leddriver23, duty );
    log_printf( &logger, " Duty: %d%%\r\n", ( uint16_t ) ( duty_cnt * DUTY_PCT_MAX / DUTY_CNT_MAX ) );
    
    Delay_ms( 500 );
    
    if ( DUTY_CNT_MAX == duty_cnt ) 
    {
        duty_inc = -1;
    }
    else if ( 0 == duty_cnt ) 
    {
        duty_inc = 1;
    }
    duty_cnt += duty_inc;
}
```

### Note

> Each unused LED channel must be pulled down to GND with a 10 kOhm
resistor, otherwise the FAIL indication pin will be active
(datasheet page 19).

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
