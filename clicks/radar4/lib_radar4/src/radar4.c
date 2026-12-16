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
 * @file radar4.c
 * @brief Radar 4 Click Driver.
 */

#include "radar4.h"

/**
 * @brief Radar 4 Click dummy data setting.
 * @details This macro defines the dummy data used during SPI read transfers.
 */
#define RADAR4_DUMMY                            0x00

/**
 * Infineon CE241611 low-frame-rate macro-motion profile for BGT60TR13C.
 * Source: source/radar_low_framerate_config.h, register_list_macro_only.
 */
static uint32_t radar4_presence_config[ RADAR4_PRESENCE_CFG_SIZE ] =
{
    0x011E8270ul, 0x03088210ul, 0x09E967FDul, 0x0B0805B4ul,
    0x0DF023FFul, 0x0F010700ul, 0x11000000ul, 0x13000000ul,
    0x15000000ul, 0x17000BE0ul, 0x19000000ul, 0x1B000000ul,
    0x1D000000ul, 0x1F000B60ul, 0x21130C51ul, 0x234FF41Ful,
    0x25006F7Bul, 0x2D000490ul, 0x3B000480ul, 0x49000480ul,
    0x57000480ul, 0x5911BE0Eul, 0x5B677C0Aul, 0x5D00F000ul,
    0x5F787E1Eul, 0x61F5208Cul, 0x630000A4ul, 0x65000252ul,
    0x67000080ul, 0x69000000ul, 0x6B000000ul, 0x6D000000ul,
    0x6F092910ul, 0x7F000100ul, 0x8F000100ul, 0x9F000100ul,
    0xAD000000ul, 0xB7000000ul
};

/**
 * @brief Radar 4 main command function.
 * @details This function sets a command bit in the MAIN register while
 * preserving the active measurement profile settings.
 * @param[in] ctx : Click context object.
 * See #radar4_t object definition for detailed explanation.
 * @param[in] command : MAIN register command bit mask.
 * @return @li @c  0 - Success,
 *         @li @c -1 - Error.
 * See #err_t definition for detailed explanation.
 * @note None.
 */
static err_t radar4_set_main_command ( radar4_t *ctx, uint32_t command );

void radar4_cfg_setup ( radar4_cfg_t *cfg ) 
{
    cfg->scl  = HAL_PIN_NC;
    cfg->sda  = HAL_PIN_NC;
    cfg->sck  = HAL_PIN_NC;
    cfg->miso = HAL_PIN_NC;
    cfg->mosi = HAL_PIN_NC;
    cfg->cs   = HAL_PIN_NC;
    cfg->rst  = HAL_PIN_NC;
    cfg->wp   = HAL_PIN_NC;
    cfg->irq  = HAL_PIN_NC;

    cfg->i2c_speed   = I2C_MASTER_SPEED_STANDARD;
    cfg->i2c_address = RADAR4_EEPROM_I2C_ADDRESS_DEFAULT;

    cfg->spi_speed   = 1000000;
    cfg->spi_mode    = SPI_MASTER_MODE_0;
    cfg->cs_polarity = SPI_MASTER_CHIP_SELECT_POLARITY_ACTIVE_LOW;
}

err_t radar4_init ( radar4_t *ctx, radar4_cfg_t *cfg ) 
{
    i2c_master_config_t i2c_cfg;

    i2c_master_configure_default( &i2c_cfg );

    i2c_cfg.scl = cfg->scl;
    i2c_cfg.sda = cfg->sda;

    if ( I2C_MASTER_ERROR == i2c_master_open( &ctx->i2c, &i2c_cfg ) )
    {
        return I2C_MASTER_ERROR;
    }

    if ( RADAR4_OK != radar4_set_eeprom_address( ctx, cfg->i2c_address ) )
    {
        return I2C_MASTER_ERROR;
    }

    if ( I2C_MASTER_ERROR == i2c_master_set_speed( &ctx->i2c, cfg->i2c_speed ) )
    {
        return I2C_MASTER_ERROR;
    }

    spi_master_config_t spi_cfg;

    spi_master_configure_default( &spi_cfg );

    spi_cfg.sck  = cfg->sck;
    spi_cfg.miso = cfg->miso;
    spi_cfg.mosi = cfg->mosi;

    ctx->chip_select = cfg->cs;

    if ( SPI_MASTER_ERROR == spi_master_open( &ctx->spi, &spi_cfg ) ) 
    {
        return SPI_MASTER_ERROR;
    }

    if ( SPI_MASTER_ERROR == spi_master_set_default_write_data( &ctx->spi, RADAR4_DUMMY ) ) 
    {
        return SPI_MASTER_ERROR;
    }

    if ( SPI_MASTER_ERROR == spi_master_set_mode( &ctx->spi, cfg->spi_mode ) ) 
    {
        return SPI_MASTER_ERROR;
    }

    if ( SPI_MASTER_ERROR == spi_master_set_speed( &ctx->spi, cfg->spi_speed ) ) 
    {
        return SPI_MASTER_ERROR;
    }

    spi_master_set_chip_select_polarity( cfg->cs_polarity );
    spi_master_deselect_device( ctx->chip_select );

    digital_out_init( &ctx->rst, cfg->rst );
    digital_out_init( &ctx->wp, cfg->wp );
    digital_in_init( &ctx->irq, cfg->irq );

    return RADAR4_OK;
}

err_t radar4_default_cfg ( radar4_t *ctx ) 
{
    uint16_t digital_id = 0;
    uint8_t rf_id = 0;
    err_t error_flag = RADAR4_OK;

    radar4_set_write_protect( ctx, RADAR4_EEPROM_WRITE_PROTECT_ENABLED );
    radar4_hardware_reset( ctx );

    // The Infineon sensor driver uses normal MISO timing below 25 MHz.
    error_flag = radar4_write_reg( ctx, RADAR4_REG_SFCTL, RADAR4_SFCTL_NORMAL_SPI );
    if ( RADAR4_OK == error_flag )
    {
        error_flag = radar4_read_chip_id( ctx, &digital_id, &rf_id );
    }
    if ( ( RADAR4_OK == error_flag ) &&
         ( ( RADAR4_CHIP_ID_DIGITAL_EXPECTED != digital_id ) ||
           ( RADAR4_CHIP_ID_RF_EXPECTED != rf_id ) ) )
    {
        error_flag = RADAR4_ERROR;
    }
    if ( RADAR4_OK == error_flag )
    {
        error_flag = radar4_presence_cfg( ctx );
    }
    if ( RADAR4_OK == error_flag )
    {
        error_flag = radar4_start_frame( ctx );
    }

    return error_flag;
}

err_t radar4_presence_cfg ( radar4_t *ctx )
{
    return radar4_apply_config( ctx, radar4_presence_config, RADAR4_PRESENCE_CFG_SIZE );
}

err_t radar4_write_reg ( radar4_t *ctx, uint8_t reg, uint32_t data_in )
{
    uint8_t tx_buf[ RADAR4_SPI_FRAME_SIZE ] = { 0 };
    uint8_t rx_buf[ RADAR4_SPI_FRAME_SIZE ] = { 0 };
    err_t error_flag = RADAR4_OK;

    if ( RADAR4_REG_ADDRESS_MASK < reg )
    {
        return RADAR4_ERROR;
    }

    // Standard register transfers use one command byte followed by 24-bit data.
    tx_buf[ 0 ] = ( uint8_t ) ( ( reg << 1 ) | RADAR4_SPI_WRITE );
    tx_buf[ 1 ] = ( uint8_t ) ( data_in >> 16 );
    tx_buf[ 2 ] = ( uint8_t ) ( data_in >> 8 );
    tx_buf[ 3 ] = ( uint8_t ) data_in;

    spi_master_select_device( ctx->chip_select );
    error_flag = spi_master_transfer( &ctx->spi, tx_buf, rx_buf, RADAR4_SPI_FRAME_SIZE );
    spi_master_deselect_device( ctx->chip_select );

    return error_flag;
}

err_t radar4_write_regs ( radar4_t *ctx, uint8_t reg, uint32_t *data_in, uint8_t len )
{
    uint8_t index = 0;
    err_t error_flag = RADAR4_OK;

    while ( ( index < len ) && ( RADAR4_OK == error_flag ) )
    {
        error_flag = radar4_write_reg( ctx, ( uint8_t ) ( reg + index ), data_in[ index ] );
        index++;
    }

    return error_flag;
}

err_t radar4_read_reg ( radar4_t *ctx, uint8_t reg, uint32_t *data_out )
{
    uint8_t tx_buf[ RADAR4_SPI_FRAME_SIZE ] = { 0 };
    uint8_t rx_buf[ RADAR4_SPI_FRAME_SIZE ] = { 0 };
    err_t error_flag = RADAR4_OK;

    if ( RADAR4_REG_ADDRESS_MASK < reg )
    {
        return RADAR4_ERROR;
    }

    tx_buf[ 0 ] = ( uint8_t ) ( reg << 1 );

    spi_master_select_device( ctx->chip_select );
    error_flag = spi_master_transfer( &ctx->spi, tx_buf, rx_buf, RADAR4_SPI_FRAME_SIZE );
    spi_master_deselect_device( ctx->chip_select );

    if ( RADAR4_OK == error_flag )
    {
        *data_out = ( ( uint32_t ) rx_buf[ 1 ] << 16 ) |
                    ( ( uint32_t ) rx_buf[ 2 ] << 8 ) |
                      ( uint32_t ) rx_buf[ 3 ];
    }

    return error_flag;
}

err_t radar4_read_regs ( radar4_t *ctx, uint8_t reg, uint32_t *data_out, uint8_t len )
{
    uint8_t index = 0;
    err_t error_flag = RADAR4_OK;

    while ( ( index < len ) && ( RADAR4_OK == error_flag ) )
    {
        error_flag = radar4_read_reg( ctx, ( uint8_t ) ( reg + index ), &data_out[ index ] );
        index++;
    }

    return error_flag;
}

err_t radar4_apply_config ( radar4_t *ctx, uint32_t *config, uint8_t len )
{
    uint8_t index = 0;
    uint8_t reg = 0;
    uint32_t data_in = 0;
    err_t error_flag = RADAR4_OK;

    while ( ( index < len ) && ( RADAR4_OK == error_flag ) )
    {
        // Configurator entries contain a 7-bit address and 24-bit register data.
        reg = ( uint8_t ) ( ( config[ index ] >> RADAR4_REG_ADDRESS_POS ) & RADAR4_REG_ADDRESS_MASK );
        data_in = config[ index ] & RADAR4_REG_DATA_MASK;
        error_flag = radar4_write_reg( ctx, reg, data_in );
        index++;
    }

    return error_flag;
}

err_t radar4_start_frame ( radar4_t *ctx )
{
    return radar4_set_main_command( ctx, RADAR4_MAIN_FRAME_START );
}

err_t radar4_reset_fifo ( radar4_t *ctx )
{
    return radar4_set_main_command( ctx, RADAR4_MAIN_FIFO_RESET );
}

err_t radar4_read_fifo ( radar4_t *ctx, uint16_t *data_out, uint16_t num_samples )
{
    uint8_t command[ RADAR4_FIFO_BURST_HEADER_SIZE ] = { 0 };
    uint8_t response[ RADAR4_FIFO_BURST_HEADER_SIZE ] = { 0 };
    uint8_t *fifo_data = ( uint8_t * ) data_out;
    uint16_t sample_index = 0;
    uint16_t word_index = 0;
    uint16_t num_words = 0;
    uint32_t byte_index = 0;
    uint8_t sample_0_msb = 0;
    uint8_t sample_middle = 0;
    uint8_t sample_1_lsb = 0;
    err_t error_flag = RADAR4_OK;

    if ( ( 0 == num_samples ) ||
         ( 0 != ( num_samples % RADAR4_FIFO_SAMPLES_PER_WORD ) ) )
    {
        return RADAR4_ERROR;
    }
    num_words = num_samples / RADAR4_FIFO_SAMPLES_PER_WORD;

    command[ 0 ] = ( uint8_t ) ( RADAR4_FIFO_BURST_READ_CMD >> 24 );
    command[ 1 ] = ( uint8_t ) ( RADAR4_FIFO_BURST_READ_CMD >> 16 );
    command[ 2 ] = ( uint8_t ) ( RADAR4_FIFO_BURST_READ_CMD >> 8 );
    command[ 3 ] = ( uint8_t ) RADAR4_FIFO_BURST_READ_CMD;

    // Keep CS low for the burst command and all following FIFO data words.
    spi_master_select_device( ctx->chip_select );
    error_flag = spi_master_transfer( &ctx->spi, command, response, RADAR4_FIFO_BURST_HEADER_SIZE );

    if ( ( RADAR4_OK == error_flag ) &&
         ( 0 != ( response[ 0 ] & RADAR4_GSR0_ERROR_MASK ) ) )
    {
        error_flag = RADAR4_ERROR;
    }

    if ( RADAR4_OK == error_flag )
    {
        // Read the complete FIFO block without restarting the SPI engine.
        error_flag = spi_master_read( &ctx->spi, fifo_data, num_words * RADAR4_FIFO_WORD_SIZE );
    }

    spi_master_deselect_device( ctx->chip_select );

    if ( RADAR4_OK == error_flag )
    {
        // Unpack backwards because the packed input and output share one buffer.
        word_index = num_words;
        while ( 0 < word_index )
        {
            word_index--;
            byte_index = word_index * RADAR4_FIFO_WORD_SIZE;
            sample_index = word_index * RADAR4_FIFO_SAMPLES_PER_WORD;
            sample_0_msb = fifo_data[ byte_index ];
            sample_middle = fifo_data[ byte_index + 1 ];
            sample_1_lsb = fifo_data[ byte_index + 2 ];

            data_out[ sample_index ] =
                ( ( uint16_t ) sample_0_msb << 4 ) |
                ( ( uint16_t ) sample_middle >> 4 );
            data_out[ sample_index + 1 ] =
                ( ( ( uint16_t ) sample_middle & RADAR4_FIFO_NIBBLE_MASK ) << 8 ) |
                ( uint16_t ) sample_1_lsb;
        }
    }

    return error_flag;
}

err_t radar4_read_chip_id ( radar4_t *ctx, uint16_t *digital_id, uint8_t *rf_id )
{
    uint32_t chip_id = 0;
    err_t error_flag = radar4_read_reg( ctx, RADAR4_REG_CHIP_ID, &chip_id );

    if ( RADAR4_OK == error_flag )
    {
        *digital_id = ( uint16_t ) ( ( chip_id & RADAR4_CHIP_ID_DIGITAL_MASK ) >> RADAR4_CHIP_ID_DIGITAL_POS );
        *rf_id = ( uint8_t ) ( chip_id & RADAR4_CHIP_ID_RF_MASK );
    }

    return error_flag;
}

void radar4_hardware_reset ( radar4_t *ctx )
{
    // CS must remain high while the shared reset/DIO3 input is toggled.
    spi_master_deselect_device( ctx->chip_select );
    digital_out_high( &ctx->rst );
    Delay_1ms( );
    digital_out_low( &ctx->rst );
    Delay_1ms( );
    digital_out_high( &ctx->rst );
    Delay_1ms( );
}

void radar4_set_write_protect ( radar4_t *ctx, uint8_t state )
{
    if ( RADAR4_EEPROM_WRITE_PROTECT_ENABLED == state )
    {
        digital_out_high( &ctx->wp );
    }
    else
    {
        digital_out_low( &ctx->wp );
    }
}

err_t radar4_set_eeprom_address ( radar4_t *ctx, uint8_t slave_address )
{
    err_t error_flag = RADAR4_OK;

    if ( ( RADAR4_EEPROM_I2C_ADDRESS_0 > slave_address ) ||
         ( RADAR4_EEPROM_I2C_ADDRESS_7 < slave_address ) )
    {
        return RADAR4_ERROR;
    }

    error_flag = i2c_master_set_slave_address( &ctx->i2c, slave_address );
    if ( RADAR4_OK == error_flag )
    {
        ctx->slave_address = slave_address;
    }

    return error_flag;
}

err_t radar4_eeprom_write ( radar4_t *ctx, uint16_t memory_address, uint8_t *data_in, uint16_t len )
{
    uint8_t tx_buf[ RADAR4_EEPROM_PAGE_SIZE + RADAR4_EEPROM_WORD_ADDRESS_SIZE ] = { 0 };
    uint16_t index = 0;
    uint16_t page_space = 0;
    uint16_t write_len = 0;
    uint16_t remaining = len;
    uint32_t end_address = ( uint32_t ) memory_address + len;
    err_t error_flag = RADAR4_OK;

    if ( ( 0 == data_in ) || ( 0 == len ) ||
         ( RADAR4_EEPROM_MEMORY_SIZE < end_address ) )
    {
        return RADAR4_ERROR;
    }

    while ( ( 0 < remaining ) && ( RADAR4_OK == error_flag ) )
    {
        page_space = RADAR4_EEPROM_PAGE_SIZE - ( memory_address % RADAR4_EEPROM_PAGE_SIZE );
        write_len = remaining;
        if ( page_space < write_len )
        {
            write_len = page_space;
        }

        tx_buf[ 0 ] = ( uint8_t ) ( memory_address >> 8 );
        tx_buf[ 1 ] = ( uint8_t ) memory_address;
        for ( index = 0; index < write_len; index++ )
        {
            tx_buf[ RADAR4_EEPROM_WORD_ADDRESS_SIZE + index ] = data_in[ index ];
        }

        error_flag = i2c_master_write( &ctx->i2c, tx_buf, RADAR4_EEPROM_WORD_ADDRESS_SIZE + write_len );
        if ( RADAR4_OK == error_flag )
        {
            // Wait for the EEPROM internal programming cycle to complete.
            Delay_ms( RADAR4_EEPROM_WRITE_CYCLE_MS );
            memory_address += write_len;
            data_in += write_len;
            remaining -= write_len;
        }
    }

    return error_flag;
}

err_t radar4_eeprom_read ( radar4_t *ctx, uint16_t memory_address, uint8_t *data_out, uint16_t len )
{
    uint8_t address_buf[ RADAR4_EEPROM_WORD_ADDRESS_SIZE ] = { 0 };
    uint32_t end_address = ( uint32_t ) memory_address + len;

    if ( ( 0 == data_out ) || ( 0 == len ) ||
         ( RADAR4_EEPROM_MEMORY_SIZE < end_address ) )
    {
        return RADAR4_ERROR;
    }

    address_buf[ 0 ] = ( uint8_t ) ( memory_address >> 8 );
    address_buf[ 1 ] = ( uint8_t ) memory_address;

    return i2c_master_write_then_read( &ctx->i2c, address_buf, RADAR4_EEPROM_WORD_ADDRESS_SIZE, data_out, len );
}

uint8_t radar4_get_irq ( radar4_t *ctx )
{
    return digital_in_read( &ctx->irq );
}

static err_t radar4_set_main_command ( radar4_t *ctx, uint32_t command )
{
    uint32_t main_reg = 0;
    err_t error_flag = radar4_read_reg( ctx, RADAR4_REG_MAIN, &main_reg );

    if ( RADAR4_OK == error_flag )
    {
        // Preserve all profile settings while issuing the selected command.
        error_flag = radar4_write_reg( ctx, RADAR4_REG_MAIN, main_reg | command );
    }

    return error_flag;
}

// ------------------------------------------------------------------------- END
