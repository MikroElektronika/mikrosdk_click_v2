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
 * @file ethercat.c
 * @brief EtherCAT Click Driver.
 */

#include "ethercat.h"

/**
 * @brief Dummy data.
 * @details Definition of dummy data.
 */
#define ETHERCAT_DUMMY                   0x00U

/**
 * @brief SPI command buffer size.
 * @details The instruction and two address bytes share the command buffer.
 */
#define ETHERCAT_SPI_CMD_BUFFER_SIZE     3U

/**
 * @brief LAN9252 SPI register addressing.
 * @details Bit 14 advances the address after each four-byte register. The mask selects all 32 bits.
 */
#define ETHERCAT_SPI_ADDR_INCREMENT      0x40U
#define ETHERCAT_REG_SIZE                4U
#define ETHERCAT_REG_MASK                0xFFFFFFFFUL

/**
 * @brief LAN9252 SPI instructions.
 * @details Standard single-lane read and write instructions.
 */
#define ETHERCAT_SPI_READ                0x03U
#define ETHERCAT_SPI_WRITE               0x02U

/**
 * @brief Process RAM burst buffer size.
 * @details The eight consecutive addresses of a FIFO port allow bursts of up to eight DWORDs.
 */
#define ETHERCAT_PRAM_BURST_SIZE         32U

/**
 * @brief LAN9252 EtherCAT command settings.
 * @details Defines the CSR and process RAM command bits and the count of DWORDs the FIFO can transfer.
 */
#define ETHERCAT_CMD_BUSY                0x80000000UL
#define ETHERCAT_CSR_READ                0x40000000UL
#define ETHERCAT_PRAM_ABORT              0x40000000UL
#define ETHERCAT_PRAM_AVAIL_CNT          0x00001F00UL
#define ETHERCAT_PRAM_AVAIL              0x00000001UL

/**
 * @brief LAN9252 register poll limits.
 * @details Limits for each startup and command check, with a 1 ms delay after an unsuccessful sample.
 */
#define ETHERCAT_STARTUP_POLLS           500U
#define ETHERCAT_COMMAND_POLLS           10U

/**
 * @brief EtherCAT system register transfer function.
 * @details This function transfers aligned DWORDs in one SPI transaction and increments the address for a burst.
 * @param[in] ctx : Click context object.
 * See #ethercat_t object definition for detailed explanation.
 * @param[in] instr : LAN9252 SPI read or write instruction.
 * @param[in] reg : Byte address of the first register.
 * @param[in,out] buf : Register bytes, least significant byte first in each DWORD.
 * @param[in] len : Byte count, a nonzero multiple of four.
 * @return @li @c  0 - Success,
 *         @li @c -1 - Invalid register span or SPI error.
 * See #err_t definition for detailed explanation.
 * @note Use documented registers and access permissions.
 */
static err_t ethercat_transfer_regs ( ethercat_t *ctx, uint8_t instr, uint16_t reg, uint8_t *buf, uint16_t len );

/**
 * @brief EtherCAT system register wait function.
 * @details This function polls a register until its masked value matches the expected value.
 * @param[in] ctx : Click context object.
 * See #ethercat_t object definition for detailed explanation.
 * @param[in] reg : Byte address of the register.
 * @param[in] mask : Bits to inspect.
 * @param[in] expected : Expected masked value.
 * @param[in] polls : Maximum number of reads.
 * @param[out] value : Last register value read.
 * @return @li @c  0 - Expected bits observed,
 *         @li @c -1 - SPI error,
 *         @li @c -2 - Poll limit reached.
 * See #err_t definition for detailed explanation.
 * @note Each poll uses a separate chip select cycle.
 */
static err_t ethercat_wait_reg ( ethercat_t *ctx, uint16_t reg, uint32_t mask, uint32_t expected, uint16_t polls,
                                 uint32_t *value );

/**
 * @brief EtherCAT core register transfer function.
 * @details This function accesses one register through the indirect CSR command and data registers.
 * It waits for the command engine before changing its registers and after starting a command.
 * @param[in] ctx : Click context object.
 * See #ethercat_t object definition for detailed explanation.
 * @param[in] instr : SPI read or write instruction selecting the transfer direction.
 * @param[in] reg : EtherCAT core register byte address below the process RAM.
 * @param[in,out] value : Register value in host byte order.
 * @param[in] size : Number of bytes to access, 1, 2 or 4.
 * @return @li @c  0 - Success,
 *         @li @c -1 - Invalid transfer or SPI error,
 *         @li @c -2 - CSR command timed out.
 * See #err_t definition for detailed explanation.
 * @note Serialize accesses to the CSR command and data registers.
 */
static err_t ethercat_transfer_csr ( ethercat_t *ctx, uint8_t instr, uint16_t reg, uint32_t *value, uint8_t size );

/**
 * @brief EtherCAT process RAM transfer function.
 * @details This function transfers a byte span through the selected FIFO, in bursts of up to eight DWORDs.
 * Each DWORD moves four bytes, including the unused lanes of the first and last DWORDs.
 * @param[in] ctx : Click context object.
 * See #ethercat_t object definition for detailed explanation.
 * @param[in] instr : SPI read or write instruction selecting the FIFO.
 * @param[in] addr : EtherCAT process RAM byte address.
 * @param[in,out] buf : Caller buffer.
 * @param[in] len : Byte count.
 * @return @li @c  0 - Success,
 *         @li @c -1 - Invalid transfer or SPI error,
 *         @li @c -2 - FIFO or command timed out.
 * See #err_t definition for detailed explanation.
 * @note The programmed address and length determine which FIFO lanes reach process RAM.
 */
static err_t ethercat_transfer_pram ( ethercat_t *ctx, uint8_t instr, uint16_t addr, uint8_t *buf, uint16_t len );

void ethercat_cfg_setup ( ethercat_cfg_t *cfg )
{
    cfg->sck  = HAL_PIN_NC;
    cfg->miso = HAL_PIN_NC;
    cfg->mosi = HAL_PIN_NC;
    cfg->cs   = HAL_PIN_NC;
    cfg->sl1  = HAL_PIN_NC;
    cfg->rst  = HAL_PIN_NC;
    cfg->sl0  = HAL_PIN_NC;
    cfg->int_pin = HAL_PIN_NC;

    cfg->spi_speed   = ETHERCAT_SPI_SPEED;
    cfg->spi_mode    = SPI_MASTER_MODE_0;
    cfg->cs_polarity = SPI_MASTER_CHIP_SELECT_POLARITY_ACTIVE_LOW;
}

err_t ethercat_init ( ethercat_t *ctx, ethercat_cfg_t *cfg )
{
    spi_master_config_t spi_cfg;
    err_t error_flag;

    spi_master_configure_default( &spi_cfg );

    spi_cfg.sck  = cfg->sck;
    spi_cfg.miso = cfg->miso;
    spi_cfg.mosi = cfg->mosi;

    ctx->chip_select = cfg->cs;
    ctx->rst_pin = cfg->rst;

    error_flag = spi_master_open( &ctx->spi, &spi_cfg );
    if ( SPI_MASTER_ERROR != error_flag )
    {
        error_flag = spi_master_set_default_write_data( &ctx->spi, ETHERCAT_DUMMY );
    }

    if ( SPI_MASTER_ERROR != error_flag )
    {
        error_flag = spi_master_set_mode( &ctx->spi, cfg->spi_mode );
    }

    if ( SPI_MASTER_ERROR != error_flag )
    {
        error_flag = spi_master_set_speed( &ctx->spi, cfg->spi_speed );
    }

    if ( SPI_MASTER_ERROR != error_flag )
    {
        spi_master_set_chip_select_polarity( cfg->cs_polarity );
        spi_master_deselect_device( ctx->chip_select );

        // The LAN9252 can also drive the RST pin low, so release the pin instead of driving it high.
        if ( DIGITAL_IN_UNSUPPORTED_PIN == digital_in_init( &ctx->rst, ctx->rst_pin ) )
        {
            error_flag = DIGITAL_IN_UNSUPPORTED_PIN;
        }
    }

    if ( SPI_MASTER_ERROR != error_flag )
    {
        // No device found.
        if ( ETHERCAT_ERROR == ethercat_check_com( ctx ) )
        {
            error_flag = SPI_MASTER_ERROR;
        }
    }

    if ( SPI_MASTER_ERROR != error_flag )
    {
        if ( DIGITAL_IN_UNSUPPORTED_PIN == digital_in_init( &ctx->sl1, cfg->sl1 ) )
        {
            error_flag = DIGITAL_IN_UNSUPPORTED_PIN;
        }
        if ( DIGITAL_IN_UNSUPPORTED_PIN == digital_in_init( &ctx->sl0, cfg->sl0 ) )
        {
            error_flag = DIGITAL_IN_UNSUPPORTED_PIN;
        }
        if ( DIGITAL_IN_UNSUPPORTED_PIN == digital_in_init( &ctx->int_pin, cfg->int_pin ) )
        {
            error_flag = DIGITAL_IN_UNSUPPORTED_PIN;
        }
    }

    return error_flag;
}

err_t ethercat_default_cfg ( ethercat_t *ctx )
{
    uint32_t pdi_control = 0;
    err_t error_flag = ethercat_read_csr( ctx, ETHERCAT_CSR_PDI_CONTROL, &pdi_control, 1 );

    if ( ( ETHERCAT_OK != error_flag ) || ( ETHERCAT_PDI_SPI != pdi_control ) )
    {
        error_flag = ETHERCAT_ERROR;
    }
    return error_flag;
}

err_t ethercat_write_reg ( ethercat_t *ctx, uint16_t reg, uint32_t value )
{
    uint8_t bytes[ ETHERCAT_REG_SIZE ];
    bytes[ 0 ] = ( uint8_t ) value;
    bytes[ 1 ] = ( uint8_t ) ( value >> 8 );
    bytes[ 2 ] = ( uint8_t ) ( value >> 16 );
    bytes[ 3 ] = ( uint8_t ) ( value >> 24 );
    return ethercat_write_regs( ctx, reg, bytes, sizeof( bytes ) );
}

err_t ethercat_write_regs ( ethercat_t *ctx, uint16_t reg, uint8_t *data_in, uint16_t len )
{
    return ethercat_transfer_regs( ctx, ETHERCAT_SPI_WRITE, reg, data_in, len );
}

err_t ethercat_read_reg ( ethercat_t *ctx, uint16_t reg, uint32_t *value )
{
    uint8_t bytes[ ETHERCAT_REG_SIZE ] = { 0 };
    err_t error_flag = ethercat_read_regs( ctx, reg, bytes, sizeof( bytes ) );

    if ( ETHERCAT_OK == error_flag )
    {
        *value = ( uint32_t ) bytes[ 0 ] | ( ( uint32_t ) bytes[ 1 ] << 8 ) |
                 ( ( uint32_t ) bytes[ 2 ] << 16 ) | ( ( uint32_t ) bytes[ 3 ] << 24 );
    }
    return error_flag;
}

err_t ethercat_read_regs ( ethercat_t *ctx, uint16_t reg, uint8_t *data_out, uint16_t len )
{
    return ethercat_transfer_regs( ctx, ETHERCAT_SPI_READ, reg, data_out, len );
}

err_t ethercat_check_com ( ethercat_t *ctx )
{
    uint32_t reg_val = 0;
    err_t error_flag = ethercat_wait_reg( ctx, ETHERCAT_REG_BYTE_TEST, ETHERCAT_REG_MASK, ETHERCAT_BYTE_TEST,
                                          ETHERCAT_STARTUP_POLLS, &reg_val );

    if ( ETHERCAT_OK == error_flag )
    {
        error_flag = ethercat_wait_reg( ctx, ETHERCAT_REG_HW_CFG, ETHERCAT_HW_READY, ETHERCAT_HW_READY,
                                        ETHERCAT_STARTUP_POLLS, &reg_val );
    }
    if ( ETHERCAT_OK == error_flag )
    {
        error_flag = ethercat_read_reg( ctx, ETHERCAT_REG_ID_REV, &reg_val );
    }
    if ( ( ETHERCAT_OK != error_flag ) || ( ETHERCAT_DEVICE_ID != ( reg_val >> 16 ) ) )
    {
        error_flag = ETHERCAT_ERROR;
    }
    return error_flag;
}

err_t ethercat_get_version ( ethercat_t *ctx, uint16_t *version )
{
    uint32_t id_rev = 0;
    err_t error_flag = ethercat_read_reg( ctx, ETHERCAT_REG_ID_REV, &id_rev );

    if ( ETHERCAT_OK == error_flag )
    {
        *version = ( uint16_t ) id_rev;
    }
    return error_flag;
}

err_t ethercat_write_csr ( ethercat_t *ctx, uint16_t reg, uint32_t value, uint8_t size )
{
    return ethercat_transfer_csr( ctx, ETHERCAT_SPI_WRITE, reg, &value, size );
}

err_t ethercat_read_csr ( ethercat_t *ctx, uint16_t reg, uint32_t *value, uint8_t size )
{
    return ethercat_transfer_csr( ctx, ETHERCAT_SPI_READ, reg, value, size );
}

err_t ethercat_write_pram ( ethercat_t *ctx, uint16_t addr, uint8_t *data_in, uint16_t len )
{
    return ethercat_transfer_pram( ctx, ETHERCAT_SPI_WRITE, addr, data_in, len );
}

err_t ethercat_read_pram ( ethercat_t *ctx, uint16_t addr, uint8_t *data_out, uint16_t len )
{
    return ethercat_transfer_pram( ctx, ETHERCAT_SPI_READ, addr, data_out, len );
}

void ethercat_set_rst_pin ( ethercat_t *ctx, uint8_t state )
{
    if ( 0U != state )
    {
        /* R21 pulls RST# high when neither the MCU nor the LAN9252 drives it low. */
        ( void ) digital_in_init( &ctx->rst, ctx->rst_pin );
    }
    else
    {
        digital_out_t rst_out;

        if ( DIGITAL_OUT_UNSUPPORTED_PIN != digital_out_init( &rst_out, ctx->rst_pin ) )
        {
            ( void ) digital_out_low( &rst_out );
        }
    }
}

uint8_t ethercat_get_int_pin ( ethercat_t *ctx )
{
    uint8_t state;

    if ( 0U != digital_in_read( &ctx->int_pin ) )
    {
        state = 1;
    }
    else
    {
        state = 0;
    }
    return state;
}

uint8_t ethercat_get_sl0_pin ( ethercat_t *ctx )
{
    uint8_t state;

    if ( 0U != digital_in_read( &ctx->sl0 ) )
    {
        state = 1;
    }
    else
    {
        state = 0;
    }
    return state;
}

uint8_t ethercat_get_sl1_pin ( ethercat_t *ctx )
{
    uint8_t state;

    if ( 0U != digital_in_read( &ctx->sl1 ) )
    {
        state = 1;
    }
    else
    {
        state = 0;
    }
    return state;
}

static err_t ethercat_transfer_regs ( ethercat_t *ctx, uint8_t instr, uint16_t reg, uint8_t *buf, uint16_t len )
{
    uint8_t cmd[ ETHERCAT_SPI_CMD_BUFFER_SIZE ];
    err_t error_flag = ETHERCAT_ERROR;

    if ( ( 0U != len ) && ( 0U == ( reg % ETHERCAT_REG_SIZE ) ) && ( 0U == ( len % ETHERCAT_REG_SIZE ) ) &&
         ( reg <= ETHERCAT_REG_PRAM_WR_CMD ) && ( len <= ( ETHERCAT_REG_PRAM_WR_CMD + ETHERCAT_REG_SIZE - reg ) ) )
    {
        cmd[ 0 ] = instr;
        cmd[ 1 ] = ( uint8_t ) ( reg >> 8 );
        cmd[ 2 ] = ( uint8_t ) reg;
        if ( len > ETHERCAT_REG_SIZE )
        {
            cmd[ 1 ] |= ETHERCAT_SPI_ADDR_INCREMENT;
        }
        /* Keep CS asserted between the command header and the payload. */
        spi_master_select_device( ctx->chip_select );
        if ( ETHERCAT_SPI_READ == instr )
        {
            error_flag = spi_master_write_then_read( &ctx->spi, cmd, sizeof( cmd ), buf, len );
        }
        else
        {
            error_flag = spi_master_write( &ctx->spi, cmd, sizeof( cmd ) );
            if ( ETHERCAT_OK == error_flag )
            {
                error_flag = spi_master_write( &ctx->spi, buf, len );
            }
        }
        spi_master_deselect_device( ctx->chip_select );
    }
    return error_flag;
}

static err_t ethercat_wait_reg ( ethercat_t *ctx, uint16_t reg, uint32_t mask, uint32_t expected, uint16_t polls,
                                 uint32_t *value )
{
    uint16_t remaining = polls;
    err_t error_flag = ETHERCAT_TIMEOUT;

    while ( 0U != remaining )
    {
        remaining--;
        error_flag = ethercat_read_reg( ctx, reg, value );
        if ( ( ETHERCAT_OK != error_flag ) || ( ( *value & mask ) == expected ) )
        {
            break;
        }
        error_flag = ETHERCAT_TIMEOUT;
        if ( 0U != remaining )
        {
            Delay_1ms ( );
        }
    }
    return error_flag;
}

static err_t ethercat_transfer_csr ( ethercat_t *ctx, uint8_t instr, uint16_t reg, uint32_t *value, uint8_t size )
{
    uint32_t command = ETHERCAT_CMD_BUSY | ( ( uint32_t ) size << 16 ) | reg;
    uint32_t reg_val = 0;
    err_t error_flag = ETHERCAT_ERROR;

    if ( ( reg < ETHERCAT_PRAM_START ) && ( ( 1U == size ) || ( 2U == size ) || ( 4U == size ) ) &&
         ( 0U == ( reg % size ) ) )
    {
        error_flag = ethercat_wait_reg( ctx, ETHERCAT_REG_CSR_CMD, ETHERCAT_CMD_BUSY, 0U, ETHERCAT_COMMAND_POLLS,
                                        &reg_val );
    }
    if ( ETHERCAT_OK == error_flag )
    {
        if ( ETHERCAT_SPI_READ == instr )
        {
            command |= ETHERCAT_CSR_READ;
        }
        else
        {
            error_flag = ethercat_write_reg( ctx, ETHERCAT_REG_CSR_DATA, *value );
        }
    }
    if ( ETHERCAT_OK == error_flag )
    {
        error_flag = ethercat_write_reg( ctx, ETHERCAT_REG_CSR_CMD, command );
    }
    if ( ETHERCAT_OK == error_flag )
    {
        error_flag = ethercat_wait_reg( ctx, ETHERCAT_REG_CSR_CMD, ETHERCAT_CMD_BUSY, 0U, ETHERCAT_COMMAND_POLLS,
                                        &reg_val );
    }
    if ( ( ETHERCAT_OK == error_flag ) && ( ETHERCAT_SPI_READ == instr ) )
    {
        error_flag = ethercat_read_reg( ctx, ETHERCAT_REG_CSR_DATA, &reg_val );
        if ( ETHERCAT_OK == error_flag )
        {
            /* The LAN9252 updates all four lanes even on a narrow CSR read. */
            *value = reg_val & ( ETHERCAT_REG_MASK >> ( 32U - ( ( uint32_t ) size * 8U ) ) );
        }
    }
    return error_flag;
}

static err_t ethercat_transfer_pram ( ethercat_t *ctx, uint8_t instr, uint16_t addr, uint8_t *buf, uint16_t len )
{
    uint16_t fifo_reg = ETHERCAT_REG_PRAM_RD_FIFO;
    uint16_t addr_reg = ETHERCAT_REG_PRAM_RD_ADDR_LEN;
    uint16_t cmd_reg = ETHERCAT_REG_PRAM_RD_CMD;
    uint8_t fifo_buf[ ETHERCAT_PRAM_BURST_SIZE ] = { 0 };
    uint16_t lane = ( uint16_t ) ( addr % ETHERCAT_REG_SIZE );
    uint16_t offset = 0;
    uint32_t status = 0;
    err_t error_flag = ETHERCAT_ERROR;

    if ( ETHERCAT_SPI_WRITE == instr )
    {
        fifo_reg = ETHERCAT_REG_PRAM_WR_FIFO;
        addr_reg = ETHERCAT_REG_PRAM_WR_ADDR_LEN;
        cmd_reg = ETHERCAT_REG_PRAM_WR_CMD;
    }
    if ( ( 0U != len ) && ( addr >= ETHERCAT_PRAM_START ) && ( addr <= ETHERCAT_PRAM_END ) &&
         ( len <= ( ETHERCAT_PRAM_END + 1U - addr ) ) )
    {
        /* Clear any unfinished transfer in this FIFO before changing its address and length. */
        error_flag = ethercat_write_reg( ctx, cmd_reg, ETHERCAT_PRAM_ABORT );
    }
    if ( ETHERCAT_OK == error_flag )
    {
        error_flag = ethercat_wait_reg( ctx, cmd_reg, ETHERCAT_CMD_BUSY | ETHERCAT_PRAM_ABORT, 0U,
                                        ETHERCAT_COMMAND_POLLS, &status );
    }
    if ( ETHERCAT_OK == error_flag )
    {
        error_flag = ethercat_write_reg( ctx, addr_reg, ( ( uint32_t ) len << 16 ) | addr );
    }
    if ( ETHERCAT_OK == error_flag )
    {
        error_flag = ethercat_write_reg( ctx, cmd_reg, ETHERCAT_CMD_BUSY );
    }
    while ( ( ETHERCAT_OK == error_flag ) && ( offset < len ) )
    {
        uint16_t count = ( uint16_t ) ( ETHERCAT_REG_SIZE - lane );

        error_flag = ethercat_wait_reg( ctx, cmd_reg, ETHERCAT_PRAM_AVAIL, ETHERCAT_PRAM_AVAIL,
                                        ETHERCAT_COMMAND_POLLS, &status );

        /* Finish the first DWORD of an unaligned address before starting the bursts. */
        if ( 0U == lane )
        {
            count = ( uint16_t ) ( ( ( status & ETHERCAT_PRAM_AVAIL_CNT ) >> 8 ) * ETHERCAT_REG_SIZE );
            if ( count > ETHERCAT_PRAM_BURST_SIZE )
            {
                count = ETHERCAT_PRAM_BURST_SIZE;
            }
        }
        if ( count > ( len - offset ) )
        {
            count = ( uint16_t ) ( len - offset );
        }
        if ( ETHERCAT_OK == error_flag )
        {
            /* The FIFO moves whole DWORDs, so round up the number of bytes in the burst. */
            uint16_t dwords = ( uint16_t ) ( ( lane + count + ETHERCAT_REG_SIZE - 1U ) / ETHERCAT_REG_SIZE );

            if ( ETHERCAT_SPI_WRITE == instr )
            {
                ( void ) memcpy( &fifo_buf[ lane ], &buf[ offset ], count );
            }
            error_flag = ethercat_transfer_regs( ctx, instr, fifo_reg, fifo_buf, dwords * ETHERCAT_REG_SIZE );
        }
        if ( ( ETHERCAT_OK == error_flag ) && ( ETHERCAT_SPI_READ == instr ) )
        {
            ( void ) memcpy( &buf[ offset ], &fifo_buf[ lane ], count );
        }
        offset += count;
        lane = 0;
    }
    if ( ETHERCAT_OK == error_flag )
    {
        error_flag = ethercat_wait_reg( ctx, cmd_reg, ETHERCAT_CMD_BUSY, 0U, ETHERCAT_COMMAND_POLLS, &status );
    }
    return error_flag;
}

// ------------------------------------------------------------------------ END
