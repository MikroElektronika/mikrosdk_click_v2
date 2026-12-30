
---
# Opto Encoder 7 Click

> [Opto Encoder 7 Click](https://www.mikroe.com/?pid_product=MIKROE-7126) demo application is developed using
the [NECTO Studio](https://www.mikroe.com/necto), ensuring compatibility with [mikroSDK](https://www.mikroe.com/mikrosdk)'s
open-source libraries and tools. Designed for plug-and-play implementation and testing, the demo is fully compatible with
all development, starter, and mikromedia boards featuring a [mikroBUS&trade;](https://www.mikroe.com/mikrobus) socket.

<p align="center">
  <img src="https://www.mikroe.com/?pid_product=MIKROE-7126&image=1" height=300px>
</p>

---

#### Click Library

- **Author**        : Stefan Filipovic
- **Date**          : Aug 2026.
- **Type**          : ADC/I2C type

# Software Support

## Example Description

> This example demonstrates Opto Encoder 7 Click by pulsing the infrared emitter,
measuring the reflected signal, and counting optical transitions with hysteresis.

### Example Libraries

- MikroSDK.Board
- MikroSDK.Log
- Click.OptoEncoder7

### Example Key Functions

- `optoencoder7_cfg_setup` This function initializes Click configuration structure to initial values.
```c
void optoencoder7_cfg_setup ( optoencoder7_cfg_t *cfg );
```

- `optoencoder7_init` This function initializes all necessary pins and peripherals used for this Click board.
```c
err_t optoencoder7_init ( optoencoder7_t *ctx, optoencoder7_cfg_t *cfg );
```

- `optoencoder7_default_cfg` This function disables the emitter and verifies communication by reading one ADC conversion.
```c
err_t optoencoder7_default_cfg ( optoencoder7_t *ctx );
```

- `optoencoder7_enable_emitter` This function enables the VCSEL emitter by setting the PWM pin high.
```c
void optoencoder7_enable_emitter ( optoencoder7_t *ctx );
```

- `optoencoder7_disable_emitter` This function disables the VCSEL emitter by setting the PWM pin low.
```c
void optoencoder7_disable_emitter ( optoencoder7_t *ctx );
```

- `optoencoder7_read_reflection` This function pulses the emitter and returns the emitter-on minus emitter-off signal amplitude.
```c
err_t optoencoder7_read_reflection ( optoencoder7_t *ctx, float *reflection );
```

### Application Init

> Initializes the logger and driver and verifies communication with the ADC.

```c
void application_init ( void )
{
    log_cfg_t log_cfg;  /**< Logger config object. */
    optoencoder7_cfg_t optoencoder7_cfg;  /**< Click config object. */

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
    optoencoder7_cfg_setup( &optoencoder7_cfg );
    OPTOENCODER7_MAP_MIKROBUS( optoencoder7_cfg, MIKROBUS_POSITION_OPTOENCODER7 );
    err_t init_flag = optoencoder7_init( &optoencoder7, &optoencoder7_cfg );
    if ( ( ADC_ERROR == init_flag ) || ( I2C_MASTER_ERROR == init_flag ) )
    {
        log_error( &logger, " Communication init." );
        for ( ; ; );
    }
    
    if ( OPTOENCODER7_ERROR == optoencoder7_default_cfg ( &optoencoder7 ) )
    {
        log_error( &logger, " Default configuration." );
        for ( ; ; );
    }
    
    log_info( &logger, " Application Task " );
}
```

### Application Task

> Samples the emitter-off and turn-on voltages and counts reflected-signal
transitions above the high threshold. A low threshold rearms detection.
Reports only the pulse count every APP_LOG_SAMPLES successful reads,
including when no pulses are detected.

```c
void application_task ( void )
{
    static uint32_t pulse_cnt = 0;
    static uint8_t pulse_active = 1;
    static uint16_t sample_cnt = 0;
    float reflection = 0.0f;

    if ( OPTOENCODER7_OK == optoencoder7_read_reflection( &optoencoder7, &reflection ) )
    {
        // Count changes in reflection, not the individual emitter drive pulses.
        if ( reflection <= APP_THRESHOLD_LOW )
        {
            // Require a low sample before the first pulse and after each detection.
            pulse_active = 0;
        }
        else if ( ( 0 == pulse_active ) && ( reflection >= APP_THRESHOLD_HIGH ) )
        {
            pulse_active = 1;
            pulse_cnt++;
        }

        sample_cnt++;
        if ( sample_cnt >= APP_LOG_SAMPLES )
        {
            log_printf( &logger, " Pulses: %lu\r\n", pulse_cnt );
            sample_cnt = 0;
        }
    }
    else
    {
        // Discard an uncertain edge after a failed sample and wait for a valid low level.
        pulse_active = 1;
        sample_cnt = 0;
        log_error( &logger, " Reflection read." );
        Delay_ms( 100 );
    }
}
```

### Note

> Set VOUT SEL to I2C, and EMI SEL to OP. Place a white paper target close
to U2 and adjust the thresholds for its reflectivity.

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
