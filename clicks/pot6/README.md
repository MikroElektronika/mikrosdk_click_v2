
---
# POT 6 Click

> [POT 6 Click](https://www.mikroe.com/?pid_product=MIKROE-7119) demo application is developed using
the [NECTO Studio](https://www.mikroe.com/necto), ensuring compatibility with [mikroSDK](https://www.mikroe.com/mikrosdk)'s
open-source libraries and tools. Designed for plug-and-play implementation and testing, the demo is fully compatible with
all development, starter, and mikromedia boards featuring a [mikroBUS&trade;](https://www.mikroe.com/mikrobus) socket.

<p align="center">
  <img src="https://www.mikroe.com/?pid_product=MIKROE-7119&image=1" height=300px>
</p>

---

#### Click Library

- **Author**        : Milan Ivancic
- **Date**          : Sep 2026.
- **Type**          : ADC/I2C type

# Software Support

## Example Description

> This example demonstrates the use of POT 6 Click board by reading and displaying
the potentiometer wiper voltage.

### Example Libraries

- MikroSDK.Board
- MikroSDK.Log
- Click.POT6

### Example Key Functions

- `pot6_cfg_setup` This function initializes Click configuration structure to initial values.
```c
void pot6_cfg_setup ( pot6_cfg_t *cfg );
```

- `pot6_init` This function initializes all necessary pins and peripherals used for this Click board.
```c
err_t pot6_init ( pot6_t *ctx, pot6_cfg_t *cfg );
```

- `pot6_read_raw_adc` This function reads raw ADC value.
```c
err_t pot6_read_raw_adc ( pot6_t *ctx, uint16_t *raw_adc );
```

- `pot6_read_voltage` This function reads raw ADC value and converts it to proportional voltage level.
```c
err_t pot6_read_voltage ( pot6_t *ctx, float *voltage );
```

- `pot6_read_voltage_avg` This function reads a desired number of ADC samples and calculates the average voltage level.
```c
err_t pot6_read_voltage_avg ( pot6_t *ctx, uint16_t num_conv, float *voltage_avg );
```

- `pot6_set_vref` This function sets the voltage reference for POT 6 Click driver.
```c
err_t pot6_set_vref ( pot6_t *ctx, float vref );
```

### Application Init

> Initializes the driver and logger.

```c
void application_init ( void )
{
    log_cfg_t log_cfg;  /**< Logger config object. */
    pot6_cfg_t pot6_cfg;  /**< Click config object. */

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
    pot6_cfg_setup( &pot6_cfg );
    POT6_MAP_MIKROBUS( pot6_cfg, MIKROBUS_POSITION_POT6 );
    err_t init_flag = pot6_init( &pot6, &pot6_cfg );
    if ( ( ADC_ERROR == init_flag ) || ( I2C_MASTER_ERROR == init_flag ) )
    {
        log_error( &logger, " Communication init." );
        for ( ; ; );
    }
    
    log_info( &logger, " Application Task " );
}
```

### Application Task

> Reads the potentiometer wiper voltage and displays the result 
on the USB UART once per second.

```c
void application_task ( void ) 
{
    float voltage = 0;
    if ( POT6_OK == pot6_read_voltage_avg ( &pot6, POT6_NUM_CONVERSIONS, &voltage ) ) 
    {
        log_printf( &logger, " AN Voltage : %.3f[V]\r\n\n", voltage );
    }
    else
    {
        log_error( &logger, " Failed to read voltage." );
    }
    Delay_ms ( 1000 );
}
```

### Note

> The on-board potentiometer has a logarithmic taper, therefore the wiper voltage
does not follow the shaft angle linearly.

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
