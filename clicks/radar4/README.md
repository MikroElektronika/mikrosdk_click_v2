
---
# Radar 4 Click

> [Radar 4 Click](https://www.mikroe.com/?pid_product=MIKROE-7056) demo application is developed using
the [NECTO Studio](https://www.mikroe.com/necto), ensuring compatibility with [mikroSDK](https://www.mikroe.com/mikrosdk)'s
open-source libraries and tools. Designed for plug-and-play implementation and testing, the demo is fully compatible with
all development, starter, and mikromedia boards featuring a [mikroBUS&trade;](https://www.mikroe.com/mikrobus) socket.

<p align="center">
  <img src="https://www.mikroe.com/?pid_product=MIKROE-7056&image=1" height=300px>
</p>

---

#### Click Library

- **Author**        : Stefan Filipovic
- **Date**          : Sep 2026.
- **Type**          : I2C/SPI type

# Software Support

## Example Description

> This example demonstrates the use of Radar 4 Click board by detecting macro
motion with the BGT60TR13C 60 GHz radar sensor.

### Example Libraries

- MikroSDK.Board
- MikroSDK.Log
- Click.Radar4

### Example Key Functions

- `radar4_cfg_setup` This function initializes the Click configuration structure to default values.
```c
void radar4_cfg_setup ( radar4_cfg_t *cfg );
```

- `radar4_init` This function initializes all necessary pins and peripherals used for this Click board.
```c
err_t radar4_init ( radar4_t *ctx, radar4_cfg_t *cfg );
```

- `radar4_default_cfg` This function protects the EEPROM, resets and verifies the radar, applies the presence profile, and starts frame generation.
```c
err_t radar4_default_cfg ( radar4_t *ctx );
```

- `radar4_presence_cfg` This function loads the built-in low-frame-rate macro-motion profile.
```c
err_t radar4_presence_cfg ( radar4_t *ctx );
```

- `radar4_start_frame` This function starts frame generation with the applied measurement profile.
```c
err_t radar4_start_frame ( radar4_t *ctx );
```

- `radar4_read_fifo` This function reads and unpacks 12-bit ADC samples from the radar FIFO.
```c
err_t radar4_read_fifo ( radar4_t *ctx, uint16_t *data_out, uint16_t num_samples );
```

### Application Init

> Initializes the logger and Click driver, applies the macro-motion profile,
and starts radar frame generation.

```c
void application_init ( void )
{
    log_cfg_t log_cfg;  /**< Logger config object. */
    radar4_cfg_t radar4_cfg;  /**< Click config object. */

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
    radar4_cfg_setup( &radar4_cfg );
    RADAR4_MAP_MIKROBUS( radar4_cfg, MIKROBUS_POSITION_RADAR4 );
    if ( RADAR4_OK != radar4_init( &radar4, &radar4_cfg ) )
    {
        log_error( &logger, " Communication init." );
        for ( ; ; );
    }
    
    if ( RADAR4_ERROR == radar4_default_cfg( &radar4 ) )
    {
        log_error( &logger, " Default configuration." );
        for ( ; ; );
    }

    log_info( &logger, " Application Task " );
}
```

### Application Task

> Reads complete radar frames and reports the motion state and peak relative
activity when the state changes and once per second. Activity is accumulated
from valid frames since the previous log.

```c
void application_task ( void )
{
    static uint16_t motion_hold_time_ms = 0;
    static uint16_t motion_peak = 0;
    static uint16_t log_elapsed_time_ms = 0;
    static uint16_t irq_wait_count = 0;
    uint16_t motion_level = 0;

    if ( 0 == radar4_get_irq( &radar4 ) )
    {
        Delay_1ms( );
        irq_wait_count++;
        if ( APP_IRQ_TIMEOUT_MS <= irq_wait_count )
        {
            log_error( &logger, " Radar frame timeout." );
            irq_wait_count = 0;
        }
        return;
    }
    irq_wait_count = 0;

    if ( RADAR4_OK != radar4_read_fifo( &radar4, app_frame, RADAR4_PRESENCE_FRAME_SAMPLES ) )
    {
        log_error( &logger, " Radar frame read." );
        app_previous_frame_valid = 0;
        motion_hold_time_ms = 0;
        motion_peak = 0;
        log_elapsed_time_ms = 0;

        // Restart acquisition after clearing a FIFO transfer fault.
        if ( ( RADAR4_OK != radar4_reset_fifo( &radar4 ) ) ||
             ( RADAR4_OK != radar4_start_frame( &radar4 ) ) )
        {
            log_error( &logger, " Radar recovery." );
        }
        Delay_ms( 100 );
        return;
    }

    motion_level = radar4_get_motion_level( app_frame );

    // Track every valid sample so both motion states report peak activity.
    if ( motion_peak < motion_level )
    {
        motion_peak = motion_level;
    }

    // Hold the detected state briefly so intermittent motion remains visible.
    if ( APP_MOTION_THRESHOLD <= motion_level )
    {
        if ( 0 == motion_hold_time_ms )
        {
            log_elapsed_time_ms = APP_LOG_INTERVAL_MS;
        }
        motion_hold_time_ms = APP_MOTION_HOLD_TIME_MS;
    }
    else if ( RADAR4_PRESENCE_FRAME_PERIOD_MS < motion_hold_time_ms )
    {
        motion_hold_time_ms -= RADAR4_PRESENCE_FRAME_PERIOD_MS;
    }
    else
    {
        if ( 0 < motion_hold_time_ms )
        {
            // Begin the idle peak with the sample that ended the held event.
            motion_peak = motion_level;
            log_elapsed_time_ms = APP_LOG_INTERVAL_MS;
        }
        motion_hold_time_ms = 0;
    }

    if ( APP_LOG_INTERVAL_MS > log_elapsed_time_ms )
    {
        log_elapsed_time_ms += RADAR4_PRESENCE_FRAME_PERIOD_MS;
    }

    if ( APP_LOG_INTERVAL_MS <= log_elapsed_time_ms )
    {
        if ( 0 < motion_hold_time_ms )
        {
            log_printf( &logger, " Motion: Detected | Activity: %u\r\n", motion_peak );
        }
        else
        {
            log_printf( &logger, " Motion: Not detected | Activity: %u\r\n", motion_peak );
        }
        motion_peak = 0;
        log_elapsed_time_ms = 0;
    }
}
```

### Note

> Keep the board fixed and adjust the motion threshold for the environment.
The logged activity is a relative, uncalibrated ADC-change value.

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
