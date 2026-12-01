
---
# Silent Step 6 Click

> [Silent Step 6 Click](https://www.mikroe.com/?pid_product=MIKROE-7143) demo application is developed using
the [NECTO Studio](https://www.mikroe.com/necto), ensuring compatibility with [mikroSDK](https://www.mikroe.com/mikrosdk)'s
open-source libraries and tools. Designed for plug-and-play implementation and testing, the demo is fully compatible with
all development, starter, and mikromedia boards featuring a [mikroBUS&trade;](https://www.mikroe.com/mikrobus) socket.

<p align="center">
  <img src="https://www.mikroe.com/?pid_product=MIKROE-7143&image=1" height=300px>
</p>

---

#### Click Library

- **Author**        : Stefan Filipovic
- **Date**          : Oct 2026.
- **Type**          : I2C/SPI type

# Software Support

## Example Description

> This example demonstrates the use of the Silent Step 6 Click board by driving the
> motor in both directions for a desired number of steps.

### Example Libraries

- MikroSDK.Board
- MikroSDK.Log
- Click.SilentStep6

### Example Key Functions

- `silentstep6_cfg_setup` This function initializes Click configuration structure to initial values.
```c
void silentstep6_cfg_setup ( silentstep6_cfg_t *cfg );
```

- `silentstep6_init` This function initializes all necessary pins and peripherals used for this Click board.
```c
err_t silentstep6_init ( silentstep6_t *ctx, silentstep6_cfg_t *cfg );
```

- `silentstep6_default_cfg` This function configures the expander and current-setting potentiometer.
```c
err_t silentstep6_default_cfg ( silentstep6_t *ctx );
```

- `silentstep6_set_direction` This function sets the direction pin and allows its setup time to elapse.
```c
void silentstep6_set_direction ( silentstep6_t *ctx, uint8_t dir );
```

- `silentstep6_set_step_res` This function selects the number of microsteps per full motor step.
```c
err_t silentstep6_set_step_res ( silentstep6_t *ctx, uint8_t mres );
```

- `silentstep6_drive_motor` This function enables the motor, generates the requested STEP pulses, and disables the bridge after the movement.
```c
err_t silentstep6_drive_motor ( silentstep6_t *ctx, uint32_t steps, uint8_t speed );
```

### Application Init

> Initializes the driver and performs the Click default configuration.

```c
void application_init ( void )
{
    log_cfg_t log_cfg;  /**< Logger config object. */
    silentstep6_cfg_t silentstep6_cfg;  /**< Click config object. */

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
    silentstep6_cfg_setup( &silentstep6_cfg );
    SILENTSTEP6_MAP_MIKROBUS( silentstep6_cfg, MIKROBUS_POSITION_SILENTSTEP6 );
    err_t init_flag = silentstep6_init( &silentstep6, &silentstep6_cfg );
    if ( SILENTSTEP6_OK != init_flag )
    {
        log_error( &logger, " Communication init." );
        for ( ; ; );
    }
    
    if ( SILENTSTEP6_ERROR == silentstep6_default_cfg ( &silentstep6 ) )
    {
        log_error( &logger, " Default configuration." );
        for ( ; ; );
    }

    log_info( &logger, " Application Task " );
}
```

### Application Task

> Drives the motor clockwise for 800 microsteps at 1/8 resolution, then
> counter-clockwise for 800 microsteps at 1/16 and 1600 microsteps at 1/32,
> with 2 seconds delay on driving mode change. All data is being logged on
> the USB UART where you can track the program flow.

```c
void application_task ( void )
{
    err_t error_flag;

    // 800 pulses at 1/8 resolution equal 100 full motor steps.
    log_printf ( &logger, " Move 800 microsteps clockwise, resolution: 1/8, speed: slow\r\n\n" );
    silentstep6_set_direction ( &silentstep6, SILENTSTEP6_DIR_CW );
    error_flag = silentstep6_set_step_res ( &silentstep6, SILENTSTEP6_MRES_8 );
    if ( SILENTSTEP6_OK == error_flag )
    {
        error_flag = silentstep6_drive_motor ( &silentstep6, 800, SILENTSTEP6_SPEED_SLOW );
        Delay_ms ( 1000 );
        Delay_ms ( 1000 );
    }

    if ( SILENTSTEP6_OK == error_flag )
    {
        // 800 pulses at 1/16 resolution equal 50 full motor steps.
        log_printf ( &logger, " Move 800 microsteps counter-clockwise, resolution: 1/16, speed: medium\r\n\n" );
        silentstep6_set_direction ( &silentstep6, SILENTSTEP6_DIR_CCW );
        error_flag = silentstep6_set_step_res ( &silentstep6, SILENTSTEP6_MRES_16 );
        if ( SILENTSTEP6_OK == error_flag )
        {
            error_flag = silentstep6_drive_motor ( &silentstep6, 800, SILENTSTEP6_SPEED_MEDIUM );
            Delay_ms ( 1000 );
            Delay_ms ( 1000 );
        }
    }

    if ( SILENTSTEP6_OK == error_flag )
    {
        // 1600 pulses at 1/32 resolution equal 50 full motor steps.
        log_printf ( &logger, " Move 1600 microsteps counter-clockwise, resolution: 1/32, speed: fast\r\n\n" );
        silentstep6_set_direction ( &silentstep6, SILENTSTEP6_DIR_CCW );
        error_flag = silentstep6_set_step_res ( &silentstep6, SILENTSTEP6_MRES_32 );
        if ( SILENTSTEP6_OK == error_flag )
        {
            error_flag = silentstep6_drive_motor ( &silentstep6, 1600, SILENTSTEP6_SPEED_FAST );
            Delay_ms ( 1000 );
            Delay_ms ( 1000 );
        }
    }

    if ( SILENTSTEP6_OK != error_flag )
    {
        // Release the bridge through the reset pin even if I2C communication failed.
        silentstep6_reset_exp( &silentstep6 );
        log_error( &logger, " Motor communication." );
        for ( ; ; );
    }
}
```

### Note

> Connect each motor winding to its own output terminal pair and supply VIN.
> Match the current range, wiper, and board jumpers to the motor, and match
> VCC SEL and the I2C address to the MCU and application configuration.
> The movements are one half revolution followed by two quarter revolutions
> for a 200-step motor. The bridge is disabled between movements.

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
