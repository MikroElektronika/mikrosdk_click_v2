
---
# Smart UPS Click

> [Smart UPS Click](https://www.mikroe.com/?pid_product=MIKROE-7060) demo application is developed using
the [NECTO Studio](https://www.mikroe.com/necto), ensuring compatibility with [mikroSDK](https://www.mikroe.com/mikrosdk)'s
open-source libraries and tools. Designed for plug-and-play implementation and testing, the demo is fully compatible with
all development, starter, and mikromedia boards featuring a [mikroBUS&trade;](https://www.mikroe.com/mikrobus) socket.

<p align="center">
  <img src="https://www.mikroe.com/?pid_product=MIKROE-7060&image=1" height=300px>
</p>

---

#### Click Library

- **Author**        : Milan Ivancic
- **Date**          : Aug 2026.
- **Type**          : ADC/I2C type

# Software Support

## Example Description

> This example demonstrates the use of the Smart UPS Click board by charging the
on-board super capacitor from an external supply, reporting the operating mode,
the charging stage and the fault flags, and measuring the internal resistance
of the super capacitor once the charging is done.

### Example Libraries

- MikroSDK.Board
- MikroSDK.Log
- Click.SmartUPS

### Example Key Functions

- `smartups_cfg_setup` This function initializes Click configuration structure to initial values.
```c
void smartups_cfg_setup ( smartups_cfg_t *cfg );
```

- `smartups_init` This function initializes all necessary pins and peripherals used for this Click board.
```c
err_t smartups_init ( smartups_t *ctx, smartups_cfg_t *cfg );
```

- `smartups_default_cfg` This function executes a default configuration of Smart UPS Click board.
```c
err_t smartups_default_cfg ( smartups_t *ctx );
```

- `smartups_enable_boost` This function enables the boost function by setting the ENB pin to high logic level.
```c
void smartups_enable_boost ( smartups_t *ctx );
```

- `smartups_enable_charger` This function enables the charger and SOH functions by setting the ENC pin to high logic level.
```c
void smartups_enable_charger ( smartups_t *ctx );
```

- `smartups_measure_esr` This function measures the internal resistance of the back-up battery.
```c
err_t smartups_measure_esr ( smartups_t *ctx, float *esr );
```

### Application Init

> Initializes the driver and performs the Click default configuration.

```c
void application_init ( void )
{
    log_cfg_t log_cfg;  /**< Logger config object. */
    smartups_cfg_t smartups_cfg;  /**< Click config object. */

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
    smartups_cfg_setup( &smartups_cfg );
    SMARTUPS_MAP_MIKROBUS( smartups_cfg, MIKROBUS_POSITION_SMARTUPS );
    err_t init_flag = smartups_init( &smartups, &smartups_cfg );
    if ( ( ADC_ERROR == init_flag ) || ( I2C_MASTER_ERROR == init_flag ) )
    {
        log_error( &logger, " Communication init." );
        for ( ; ; );
    }
    
    if ( SMARTUPS_ERROR == smartups_default_cfg ( &smartups ) )
    {
        log_error( &logger, " Default configuration." );
        for ( ; ; );
    }
    
    log_info( &logger, " Application Task " );
}
```

### Application Task

> Reads the operating mode, the charging stage, the fault flags and the super
capacitor voltage once per second and displays the results on the USB UART.
After the charging is done, a single health measurement is performed and the
internal resistance of the super capacitor is displayed.

```c
void application_task ( void ) 
{
    uint8_t ctrl_status = 0;
    uint8_t chgr_status = 0;
    uint8_t fault_cond = 0;
    float voltage = 0;
    float esr = 0;
    err_t error_flag = SMARTUPS_OK;

    error_flag |= smartups_read_reg( &smartups, SMARTUPS_REG_CONTROL_STATUS, &ctrl_status );
    error_flag |= smartups_read_reg( &smartups, SMARTUPS_REG_CHGR_STATUS, &chgr_status );
    error_flag |= smartups_read_reg( &smartups, SMARTUPS_REG_FAULT_CONDITION, &fault_cond );
    error_flag |= smartups_read_voltage( &smartups, &voltage );

    if ( SMARTUPS_OK == error_flag ) 
    {
        smartups_log_status( ctrl_status, chgr_status, fault_cond );
        log_printf( &logger, " Capacitor voltage : %.3f[V]\r\n\n", voltage );

        if ( ( chgr_status & SMARTUPS_CHGR_STATUS_MODE_DONE ) && ( 0 == esr_done ) )
        {
            if ( SMARTUPS_OK == smartups_measure_esr( &smartups, &esr ) )
            {
                log_printf( &logger, " Internal resistance : %.1f[mOhm]\r\n\n", esr );
            }
            else
            {
                log_error( &logger, " Health measurement." );
            }
            esr_done = 1;
        }
    }
    else
    {
        log_error( &logger, " Communication." );
    }

    Delay_ms ( 1000 );
}
```

### Note

> An external supply must be connected to the VABT (CN1) and GND (CN4) terminals,
otherwise the device does not respond over I2C. The charger runs only while the
supply stays above the boost wake-up threshold, which the default configuration 
sets to 10.3V.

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
