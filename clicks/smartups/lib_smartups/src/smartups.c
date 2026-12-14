/****************************************************************************
** Copyright (C) 2026 MikroElektronika d.o.o.
** Contact: https://www.mikroe.com/contact
**
** Permission is hereby granted, free of charge, to any person obtaining a copy
** of this software and associated documentation files (the "Software"), to deal
** in the Software without restriction, including without limitation the rights
** to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
** copies of the Software, and to permit persons to whom the Software is
** furnished to do so, subject to the following conditions:
** The above copyright notice and this permission notice shall be
** included in all copies or substantial portions of the Software.
**
** THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND,
** EXPRESS OR IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES
** OF MERCHANTABILITY, FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT.
** IN NO EVENT SHALL THE AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM,
** DAMAGES OR OTHER LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT
** OR OTHERWISE, ARISING FROM, OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE
**  USE OR OTHER DEALINGS IN THE SOFTWARE.
****************************************************************************/

/*!
 * @file smartups.c
 * @brief Smart UPS Click Driver.
 */

#include "smartups.h"

void smartups_cfg_setup ( smartups_cfg_t *cfg )
{
    cfg->an  = HAL_PIN_NC;
    cfg->scl = HAL_PIN_NC;
    cfg->sda = HAL_PIN_NC;
    cfg->enc = HAL_PIN_NC;
    cfg->enb = HAL_PIN_NC;
    cfg->ind = HAL_PIN_NC;

    cfg->resolution  = ANALOG_IN_RESOLUTION_DEFAULT; /*< Should leave this by default for portability purposes. 
                                                         Different MCU's have different resolutions. 
                                                         Change only if necessary.*/
    cfg->i2c_speed   = I2C_MASTER_SPEED_STANDARD;
    cfg->dev_address = SMARTUPS_DEVICE_ADDRESS;
    cfg->adc_address = SMARTUPS_ADC_DEVICE_ADDRESS;
    cfg->vref        = SMARTUPS_VREF;
    cfg->drv_sel     = SMARTUPS_DRV_SEL_ADC;
}

void smartups_drv_interface_sel ( smartups_cfg_t *cfg, smartups_drv_t drv_sel ) 
{
    cfg->drv_sel = drv_sel;
}

err_t smartups_init ( smartups_t *ctx, smartups_cfg_t *cfg ) 
{
    i2c_master_config_t i2c_cfg;

    ctx->drv_sel = cfg->drv_sel;
    ctx->vref = cfg->vref;

    i2c_master_configure_default( &i2c_cfg );

    i2c_cfg.scl = cfg->scl;
    i2c_cfg.sda = cfg->sda;

    ctx->dev_address = cfg->dev_address;
    ctx->adc_address = cfg->adc_address;

    if ( I2C_MASTER_ERROR == i2c_master_open( &ctx->i2c, &i2c_cfg ) ) 
    {
        return I2C_MASTER_ERROR;
    }

    if ( I2C_MASTER_ERROR == i2c_master_set_slave_address( &ctx->i2c, ctx->dev_address ) ) 
    {
        return I2C_MASTER_ERROR;
    }

    if ( I2C_MASTER_ERROR == i2c_master_set_speed( &ctx->i2c, cfg->i2c_speed ) ) 
    {
        return I2C_MASTER_ERROR;
    }
  
    if ( SMARTUPS_DRV_SEL_ADC == ctx->drv_sel )
    {
        analog_in_config_t adc_cfg;

        analog_in_configure_default( &adc_cfg );

        adc_cfg.input_pin = cfg->an;

        if ( ADC_ERROR == analog_in_open( &ctx->adc, &adc_cfg ) ) 
        {
            return ADC_ERROR;
        }

        if ( ADC_ERROR == analog_in_set_vref_value( &ctx->adc, cfg->vref ) ) 
        {
            return ADC_ERROR;
        }

        if ( ADC_ERROR == analog_in_set_resolution( &ctx->adc, cfg->resolution ) ) 
        {
            return ADC_ERROR;
        }
    }

    digital_out_init( &ctx->enc, cfg->enc );
    digital_out_init( &ctx->enb, cfg->enb );
    digital_in_init( &ctx->ind, cfg->ind );

    digital_out_low( &ctx->enc );
    digital_out_low( &ctx->enb );

    Delay_100ms( );

    return SMARTUPS_OK;
}

err_t smartups_default_cfg ( smartups_t *ctx ) 
{
    uint8_t chip_id = 0;
    err_t error_flag = SMARTUPS_OK;

    /*
     * Raising the charger enable pin wakes the device from shutdown ( datasheet page 16, 6.3.1 ).
     * The boost enable pin is left low until the input current limit is programmed.
     */
    smartups_enable_charger( ctx );
    Delay_100ms( );

    /* Check communication */
    error_flag |= smartups_read_reg( ctx, SMARTUPS_REG_CHIP_ID, &chip_id );
    if ( SMARTUPS_CHIP_ID != chip_id )
    {
        return SMARTUPS_ERROR;
    }

    /*
     * BOOST_SET2 register(0x02):
     *
     *  - bits[7:4] = 1100 -> Boost output target voltage set to 10V.
     *  - bits[2:1] = 00   -> Boost average current limit set to 5A.
     *  - bit[0]    = 1    -> Boost peak current limit enabled, limited to 15A.
     */
    error_flag |= smartups_write_reg( ctx, SMARTUPS_REG_BOOST_SET2, 
                                           SMARTUPS_BST_VOUT_10V | 
                                           SMARTUPS_BST_ILIM_5A | 
                                           SMARTUPS_BST_ILIM_EN_ENABLE );

    /*
     * BOOST_SET1 register(0x01):
     *
     *  - bit[6]    = 0  -> Auto PFM at light load.
     *  - bits[5:4] = 01 -> Boost mode spread spectrum modulation frequency set to 6.5kHz.
     *  - bit[3]    = 1  -> Boost output short circuit protection enabled.
     */
    error_flag |= smartups_write_reg( ctx, SMARTUPS_REG_BOOST_SET1, 
                                           SMARTUPS_BST_PFM_AUTO | 
                                           SMARTUPS_BST_SS_6_5KHZ | 
                                           SMARTUPS_BST_SCP_ENABLE );

    /*
     * BOOST_SET3 register(0x03):
     *
     *  - bits[7:6] = 10  -> Input voltage regulation set to 1.5V.
     *  - bit[5]    = 0   -> Input voltage loop disabled.
     *  - bits[4:2] = 111 -> Boost automatic wake-up threshold set to the output target plus 3%.
     */
    error_flag |= smartups_write_reg( ctx, SMARTUPS_REG_BOOST_SET3, 
                                           SMARTUPS_BST_VINLOOP_1V5 | 
                                           SMARTUPS_BST_VINLOOP_EN_DISABLE | 
                                           SMARTUPS_BST_WAKE_VOUT_3PCT );

    /*
     * CHGR_SET1 register(0x04):
     *
     *  - bits[7:6] = 11   -> Back-up battery charging set to super capacitor charging profile ( CC + CV ).
     *  - bits[5:2] = 0101 -> CV voltage set to 2.7V
     *  - bits[1:0] = 00   -> NiMH charging timer set to 4h, inactive for this example.
     */
    error_flag |= smartups_write_reg( ctx, SMARTUPS_REG_CHGR_SET1, 
                                           SMARTUPS_BUB_TYP_SUPERCAP | 
                                           SMARTUPS_BUB_CV_2V7 );

    /*
     * CHGR_SET2 register(0x05):
     *
     *  - bit[5]    = 0     -> One cell of back up battery ( this is max for super capacitor ).
     *  - bits[4:0] = 01001 -> Constant charging current set to 500mA.
     */
    error_flag |= smartups_write_reg( ctx, SMARTUPS_REG_CHGR_SET2, 
                                           SMARTUPS_BUB_CELL_1 | 
                                           SMARTUPS_BUB_CC_500MA );

    /*
     * CHGR_SET3 register(0x06):
     *
     *  - bit[7]    = 1  -> Charger topology set to buck.
     *  - bits[4:3] = 01 -> Buck mode spread spectrum modulation frequency set to 6.5kHz.
     *  - bit[2]    = 1  -> Re-charge enabled.
     *  - bit[1]    = 0  -> Charging terminates at 10% of the constant current setting.
     */
    error_flag |= smartups_write_reg( ctx, SMARTUPS_REG_CHGR_SET3, 
                                           SMARTUPS_CHGR_TO_BUCK | 
                                           SMARTUPS_BUCK_SS_6_5KHZ | 
                                           SMARTUPS_BUB_TER_ENABLE | 
                                           SMARTUPS_CHG_TEM_CURRENT_10PCT );

    /*
     * SOH_SET1 register(0x09):
     *
     *  - bits[7:5] = 000 -> SOH discharge current set to 0A.
     */
    error_flag |= smartups_write_reg( ctx, SMARTUPS_REG_SOH_SET1, SMARTUPS_SOH_I_0A );

    /*
     * SOH_SET2 register(0x0A):
     *
     *  - bits[7:6] = 10 -> AVI pin outputs twice the discharge current, recommended
     *                      together with the 500mA discharge setting ( datasheet page 43, 6.4.3.3 ).
     *  - bits[5:4] = 10 -> AVI pin outputs the capacitor voltage unscaled, recommended
     *                      for a single cell super capacitor ( datasheet page 59 ).
     *  - bits[1:0] = 01 -> AVI pin outputs the back-up battery voltage.
     */
    error_flag |= smartups_write_reg( ctx, SMARTUPS_REG_SOH_SET2, 
                                           SMARTUPS_AVI_I_RATIO_X2 | 
                                           SMARTUPS_AVI_V_RATIO_X1 | 
                                           SMARTUPS_SOH_AVI_EN_VOLTAGE );

    /*
     * STATUS_PIN_SET register(0x0D):
     *
     *  - bit[7] = 1 -> Boost active status included in the pin output.
     *  - bit[2] = 1 -> STATUS pin operates as an external PMOS driver ( matches JP2 DRV position )
     *  - bit[1] = 0 -> Automatic PMOS control.
     *  - bit[0] = 0 -> Manual PMOS output state, inactive under automatic control.
     */
    error_flag |= smartups_write_reg( ctx, SMARTUPS_REG_STATUS_PIN_SET, 
                                           SMARTUPS_INC_BST | 
                                           SMARTUPS_STATUS_OR_DRV_DRV | 
                                           SMARTUPS_DRV_CONTROL_AUTO | 
                                           SMARTUPS_DRV_OUT_OFF );

    /*
     * CONTROL_STATUS register(0x0B):
     *
     *  - bit[7]    = 1  -> Boost function enabled.
     *  - bits[6:5] = 01 -> Charger function enabled.
     */
    error_flag |= smartups_write_reg( ctx, SMARTUPS_REG_CONTROL_STATUS, 
                                           SMARTUPS_BST_EN_ENABLE | 
                                           SMARTUPS_CHGR_SOH_EN_CHARGER );

    /* The current limit has been programmed, the boost function is now allowed to run */
    smartups_enable_boost( ctx );

    Delay_100ms( );

    return error_flag;
}

err_t smartups_write_reg ( smartups_t *ctx, uint8_t reg, uint8_t data_in ) 
{
    /* Write frame : S | sl_addr + W | A | reg | A | data | A | P */
    uint8_t data_buf[ SMARTUPS_REG_DATA_LEN ] = { 0 };
    err_t error_flag = SMARTUPS_OK;

    data_buf[ 0 ] = reg;
    data_buf[ 1 ] = data_in;

    error_flag |= i2c_master_set_slave_address( &ctx->i2c, ctx->dev_address );
    error_flag |= i2c_master_write( &ctx->i2c, data_buf, SMARTUPS_REG_DATA_LEN );

    return error_flag;
}

err_t smartups_read_reg ( smartups_t *ctx, uint8_t reg, uint8_t *data_out ) 
{
    /* Read frame : S | sl_addr + W | A | reg | A | Sr | sl_addr + R | A | data | NA | P */
    err_t error_flag = SMARTUPS_OK;

    error_flag |= i2c_master_set_slave_address( &ctx->i2c, ctx->dev_address );
    error_flag |= i2c_master_write_then_read( &ctx->i2c, &reg, 1, data_out, 1 );

    return error_flag;
}

err_t smartups_read_raw_adc ( smartups_t *ctx, uint16_t *raw_adc ) 
{
    if ( SMARTUPS_DRV_SEL_I2C == ctx->drv_sel ) 
    {
        /*
         * On-board ADC read frame : S | sl_addr + R | A | 0 0 0 0 D11..D8 | A | D7..D0 | NA | P
         *
         * The conversion is triggered by reading data.
         */
        uint8_t rx_buf[ SMARTUPS_ADC_DATA_LEN ] = { 0 };
        err_t error_flag = SMARTUPS_OK;

        error_flag |= i2c_master_set_slave_address( &ctx->i2c, ctx->adc_address );
        error_flag |= i2c_master_read( &ctx->i2c, rx_buf, SMARTUPS_ADC_DATA_LEN );

        *raw_adc = ( ( ( uint16_t ) rx_buf[ 0 ] << 8 ) | ( rx_buf[ 1 ] & 0xFF ) ) & SMARTUPS_ADC_RESOLUTION;

        return error_flag;
    }
    else
    {
        return analog_in_read( &ctx->adc, raw_adc );
    }
}

err_t smartups_read_voltage ( smartups_t *ctx, float *voltage ) 
{
    if ( SMARTUPS_DRV_SEL_I2C == ctx->drv_sel ) 
    {
        uint16_t raw_adc = 0;
        err_t err_flag = smartups_read_raw_adc( ctx, &raw_adc );
        *voltage = ( float ) raw_adc * ( ctx->vref / ( float ) SMARTUPS_ADC_RESOLUTION );
        return err_flag;
    }
    else
    {
        return analog_in_read_voltage( &ctx->adc, voltage );
    }
}

err_t smartups_read_voltage_avg ( smartups_t *ctx, uint16_t num_conv, float *voltage_avg )
{
    float voltage = 0;
    float voltage_sum = 0;
    uint16_t cnt = 0;
    uint16_t timeout_cnt = 0;
    if ( 0 == num_conv )
    {
        return SMARTUPS_ERROR;
    }
    while ( cnt < num_conv )
    {
        if ( SMARTUPS_OK == smartups_read_voltage ( ctx, &voltage ) )
        {
            voltage_sum += voltage;
            cnt++;
        }
        Delay_1ms ( );
        if ( ++timeout_cnt > SMARTUPS_TIMEOUT_MS )
        {
            return SMARTUPS_ERROR;
        }
    }
    *voltage_avg = ( voltage_sum / num_conv );
    return SMARTUPS_OK;
}

err_t smartups_set_vref ( smartups_t *ctx, float vref ) 
{
    ctx->vref = vref;
    if ( SMARTUPS_DRV_SEL_I2C == ctx->drv_sel ) 
    {
        return SMARTUPS_OK;
    }
    else
    {
        return analog_in_set_vref_value( &ctx->adc, vref );
    }
}

void smartups_enable_boost ( smartups_t *ctx ) 
{
    digital_out_high( &ctx->enb );
}

void smartups_disable_boost ( smartups_t *ctx ) 
{
    digital_out_low( &ctx->enb );
}

void smartups_enable_charger ( smartups_t *ctx ) 
{
    digital_out_high( &ctx->enc );
}

void smartups_disable_charger ( smartups_t *ctx ) 
{
    digital_out_low( &ctx->enc );
}

uint8_t smartups_get_ind_pin ( smartups_t *ctx ) 
{
    return digital_in_read( &ctx->ind );
}

err_t smartups_measure_esr ( smartups_t *ctx, float *esr ) 
{
    uint8_t cnt = 0;
    float v_bub1 = 0;
    float v_bub2 = 0;
    float i_bub = 0;
    err_t error_flag = SMARTUPS_OK;

    /* Set SOH discharge current to 0A */
    error_flag |= smartups_write_reg( ctx, SMARTUPS_REG_SOH_SET1, SMARTUPS_SOH_I_0A );

    /* Switch from charging mode to health detection mode */
    error_flag |= smartups_write_reg( ctx, SMARTUPS_REG_CONTROL_STATUS, 
                                           SMARTUPS_BST_EN_ENABLE | 
                                           SMARTUPS_CHGR_SOH_EN_SOH );
    
    /* The current output on the AVI pin needs about 600ms to settle */
    cnt = SMARTUPS_SOH_SETTLE_CNT;
    while ( cnt )
    {
        Delay_100ms( );
        cnt--;
    }
    error_flag |= smartups_read_voltage( ctx, &v_bub1 );

    /* Set SOH discharge current to 500mA for 500ms, then read the loaded voltage */
    error_flag |= smartups_write_reg( ctx, SMARTUPS_REG_SOH_SET1, SMARTUPS_SOH_I_500MA );
    cnt = SMARTUPS_SOH_DISCHARGE_CNT;
    while ( cnt )
    {
        Delay_100ms( );
        cnt--;
    }
    error_flag |= smartups_read_voltage( ctx, &v_bub2 );

    /*
     * Switch the analog output from the battery voltage to the discharge current.
     *
     *  - Discharge current: AVI pin = AVI_I_RATIO × discharge,               AVI_I_RATIO = 2
     *  - Back-up battery:   AVI pin = AVI_V_RATIO × back-up battery voltage, AVI_V_RATIO = 1
     */
    error_flag |= smartups_write_reg( ctx, SMARTUPS_REG_SOH_SET2, 
                                           SMARTUPS_AVI_I_RATIO_X2 | 
                                           SMARTUPS_AVI_V_RATIO_X1 | 
                                           SMARTUPS_SOH_AVI_EN_CURRENT );

    cnt = SMARTUPS_SOH_SETTLE_CNT;
    while ( cnt )
    {
        Delay_100ms( );
        cnt--;
    }
    error_flag |= smartups_read_voltage( ctx, &i_bub );

    /* Restore the analog output selection and return the device back to the charger mode */
    error_flag |= smartups_write_reg( ctx, SMARTUPS_REG_SOH_SET1, SMARTUPS_SOH_I_0A );
    error_flag |= smartups_write_reg( ctx, SMARTUPS_REG_SOH_SET2, 
                                           SMARTUPS_AVI_I_RATIO_X2 | 
                                           SMARTUPS_AVI_V_RATIO_X1 | 
                                           SMARTUPS_SOH_AVI_EN_VOLTAGE );
    error_flag |= smartups_write_reg( ctx, SMARTUPS_REG_CONTROL_STATUS, 
                                           SMARTUPS_BST_EN_ENABLE | 
                                           SMARTUPS_CHGR_SOH_EN_CHARGER );

    /* Remove the analog output scaling to get the discharge current in amperes */
    i_bub = i_bub / SMARTUPS_SOH_AVI_CURR_DIV;

    /* Page 43 equation 7: R_BUB = ( V_BUB1 - V_BUB2 ) / I_BUB */
    *esr = ( ( v_bub1 - v_bub2 ) / i_bub ) * SMARTUPS_OHM_TO_MILLIOHM;

    return error_flag;
}

// ------------------------------------------------------------------------- END
