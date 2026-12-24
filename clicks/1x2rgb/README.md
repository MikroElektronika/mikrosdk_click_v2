
---
# 1x2 RGB Click

> [1x2 RGB Click](https://www.mikroe.com/?pid_product=MIKROE-7141) demo application is developed using
the [NECTO Studio](https://www.mikroe.com/necto), ensuring compatibility with [mikroSDK](https://www.mikroe.com/mikrosdk)'s
open-source libraries and tools. Designed for plug-and-play implementation and testing, the demo is fully compatible with
all development, starter, and mikromedia boards featuring a [mikroBUS&trade;](https://www.mikroe.com/mikrobus) socket.

<p align="center">
  <img src="https://www.mikroe.com/?pid_product=MIKROE-7141&image=1" height=300px>
</p>

---

#### Click Library

- **Author**        : Milan Ivancic
- **Date**          : Sep 2026.
- **Type**          : I2C type

# Software Support

## Example Description

> This example demonstrates the use of the 1x2 RGB Click board by cycling both
RGB LEDs through a set of predefined colors.

### Example Libraries

- MikroSDK.Board
- MikroSDK.Log
- Click.1x2RGB

### Example Key Functions

- `c1x2rgb_cfg_setup` This function initializes Click configuration structure to initial values.
```c
void c1x2rgb_cfg_setup ( c1x2rgb_cfg_t *cfg );
```

- `c1x2rgb_init` This function initializes all necessary pins and peripherals used for this Click board.
```c
err_t c1x2rgb_init ( c1x2rgb_t *ctx, c1x2rgb_cfg_t *cfg );
```

- `c1x2rgb_default_cfg` This function executes a default configuration of 1x2 RGB Click board.
```c
err_t c1x2rgb_default_cfg ( c1x2rgb_t *ctx );
```

- `c1x2rgb_set_led_color` This function sets the PWM duty cycle of the red, green and blue channel of the selected RGB LED.
```c
err_t c1x2rgb_set_led_color ( c1x2rgb_t *ctx, uint8_t led_sel, uint16_t red, uint16_t green, uint16_t blue );
```

- `c1x2rgb_set_clk` This function sets the CLK pin logic state.
```c
void c1x2rgb_set_clk ( c1x2rgb_t *ctx, uint8_t state );
```

- `c1x2rgb_get_vbm` This function reads the VBM pin logic state.
```c
uint8_t c1x2rgb_get_vbm ( c1x2rgb_t *ctx );
```

### Application Init

> Initializes the driver and performs the Click default configuration.

```c
void application_init ( void ) 
{
    log_cfg_t log_cfg;  /**< Logger config object. */
    c1x2rgb_cfg_t c1x2rgb_cfg;  /**< Click config object. */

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
    c1x2rgb_cfg_setup( &c1x2rgb_cfg );
    C1X2RGB_MAP_MIKROBUS( c1x2rgb_cfg, MIKROBUS_POSITION_1X2RGB );
    if ( I2C_MASTER_ERROR == c1x2rgb_init( &c1x2rgb, &c1x2rgb_cfg ) ) 
    {
        log_error( &logger, " Communication init." );
        for ( ; ; );
    }
    
    if ( C1X2RGB_ERROR == c1x2rgb_default_cfg ( &c1x2rgb ) )
    {
        log_error( &logger, " Default configuration." );
        for ( ; ; );
    }
    
    log_info( &logger, " Application Task " );
}
```

### Application Task

> Sets a new color on both RGB LEDs once per second and displays the selected
colors on the USB UART. The two LEDs are driven one step apart in the color
sequence, so that they always show two different colors at the same time.

```c
void application_task ( void ) 
{
    /* Loop through all 7 Demo colors */
    for ( uint8_t ld2_color_cnt = 0; ld2_color_cnt < DEMO_COLOR_NUM; ld2_color_cnt++ )
    {
        /* Keep LD3 color counter one above LD2 color counter */
        uint8_t ld3_color_cnt = ( ld2_color_cnt + 1 ) % DEMO_COLOR_NUM;
        err_t error_flag = C1X2RGB_OK;

        error_flag |= c1x2rgb_set_led_color ( &c1x2rgb, C1X2RGB_LED_1, 
                                              demo_color[ ld2_color_cnt ][ 0 ], 
                                              demo_color[ ld2_color_cnt ][ 1 ], 
                                              demo_color[ ld2_color_cnt ][ 2 ] );
        error_flag |= c1x2rgb_set_led_color ( &c1x2rgb, C1X2RGB_LED_2, 
                                              demo_color[ ld3_color_cnt ][ 0 ], 
                                              demo_color[ ld3_color_cnt ][ 1 ], 
                                              demo_color[ ld3_color_cnt ][ 2 ] );

        if ( C1X2RGB_OK == error_flag )
        {
            log_printf( &logger, " LED 1: %s\r\n", demo_color_name[ ld2_color_cnt ] );
            log_printf( &logger, " LED 2: %s\r\n\n", demo_color_name[ ld3_color_cnt ] );
        }
        else
        {
            log_error( &logger, " Set LED color." );
        }
        Delay_ms( 1000 );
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
