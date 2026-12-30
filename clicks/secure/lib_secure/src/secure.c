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
 * @file secure.c
 * @brief Secure Click Driver.
 */

#include "secure.h"

/**
 * @brief Secure word address values.
 * @details First byte of each write to the chip. It puts the chip into the sleep mode or the idle
 * mode, or starts a command.
 */
#define SECURE_WORD_ADDR_SLEEP              0x01U
#define SECURE_WORD_ADDR_IDLE               0x02U
#define SECURE_WORD_ADDR_CMD                0x03U

/**
 * @brief Secure wake-up address.
 * @details The chip wakes up when the SDA pin is low for at least 60 us. A write to this address
 * keeps the pin low for 80 us at the I2C speed of 100 kHz.
 */
#define SECURE_WAKE_UP_ADDRESS              0x00U

/**
 * @brief Secure command frame setting.
 * @details Position of the command data in the frame. The bytes before the data are the word
 * address, frame size, command, first parameter, and second parameter (2 bytes).
 */
#define SECURE_CMD_DATA_POS                 6U

/**
 * @brief Secure response frame settings.
 * @details Size in bytes of a response with only a status byte, and of the bytes around the data in
 * other responses, which are the frame size and the CRC (2 bytes).
 */
#define SECURE_RSP_STATUS_SIZE              4U
#define SECURE_RSP_OVERHEAD_SIZE            3U

/**
 * @brief Secure polling setting.
 * @details Maximum number of 1 ms polls for a response. The longest command takes up to 165 ms.
 */
#define SECURE_MAX_POLLS                    200U

/**
 * @brief Secure CRC settings.
 * @details Initial value, polynomial, and size in bytes of the CRC-16 at the end of each command
 * and response.
 */
#define SECURE_CRC_INIT                     0x0000U
#define SECURE_CRC_POLYNOMIAL               0x8005U
#define SECURE_CRC_SIZE                     2U

/**
 * @brief Secure SHA-256 message block size in bytes.
 * @details The chip takes the message in blocks of this size. The last block can be smaller.
 */
#define SECURE_SHA_BLOCK_SIZE               64U

/**
 * @brief Secure configuration zone settings.
 * @details Number of blocks, block with the lock bytes, positions of the data zone and
 * configuration zone lock bytes in that block, and their value while the zone is not locked.
 */
#define SECURE_CONFIG_BLOCK_NUM             4U
#define SECURE_LOCK_BLOCK                   2U
#define SECURE_LOCK_DATA_POS                22U
#define SECURE_LOCK_CONFIG_POS              23U
#define SECURE_NOT_LOCKED                   0x55U

/**
 * @brief Secure I2C address probing function.
 * @details This function probes the configured I2C address first, then the default
 * device address, and keeps the first address where the communication
 * check passes as the slave address.
 * @param[in,out] ctx : Click context object.
 * See #secure_t object definition for detailed explanation.
 * @param[in] cfg : Click configuration structure.
 * See #secure_cfg_t object definition for detailed explanation.
 * @return @li @c  0 - Success,
 *         @li @c -1 - Error, no device found.
 * See #err_t definition for detailed explanation.
 * @note None.
 */
static err_t secure_i2c_probe ( secure_t *ctx, secure_cfg_t *cfg );

/**
 * @brief Secure wake up function.
 * @details This function wakes up the chip from the sleep or idle mode. If the chip does not
 * respond, this function waits for the longest command, puts the chip to sleep, and tries once more.
 * @param[in] ctx : Click context object.
 * See #secure_t object definition for detailed explanation.
 * @return @li @c  0 - Success,
 *         @li @c -1 - Error.
 * See #err_t definition for detailed explanation.
 * @note None.
 */
static err_t secure_wake_up ( secure_t *ctx );

/**
 * @brief Secure send wake-up signal function.
 * @details This function sends the wake-up signal, and checks the response of the chip.
 * @param[in] ctx : Click context object.
 * See #secure_t object definition for detailed explanation.
 * @return @li @c  0 - Success,
 *         @li @c -1 - Error.
 * See #err_t definition for detailed explanation.
 * @note None.
 */
static err_t secure_send_wake_up ( secure_t *ctx );

/**
 * @brief Secure send command function.
 * @details This function creates a command frame, and sends it to the chip.
 * @param[in] ctx : Click context object.
 * See #secure_t object definition for detailed explanation.
 * @param[in] cmd : Command.
 * @param[in] param1 : First command parameter.
 * @param[in] param2 : Second command parameter.
 * @param[in] cmd_data : Command data. It can be NULL if the command has no data.
 * @param[in] cmd_data_len : Number of command data bytes, up to #SECURE_MAX_CMD_DATA_SIZE.
 * @return @li @c  0 - Success,
 *         @li @c -1 - Error.
 * See #err_t definition for detailed explanation.
 * @note None.
 */
static err_t secure_send_cmd ( secure_t *ctx, uint8_t cmd, uint8_t param1, uint16_t param2,
                               uint8_t *cmd_data, uint8_t cmd_data_len );

/**
 * @brief Secure read response function.
 * @details This function waits until the command is completed, reads the response, checks its size
 * and CRC, and saves the command status to the context object.
 * @param[in,out] ctx : Click context object.
 * See #secure_t object definition for detailed explanation.
 * @param[out] rsp : Response data. It can be NULL if the command returns only its status.
 * @param[in] rsp_len : Number of response data bytes, up to #SECURE_MAX_RSP_DATA_SIZE, or 0 if
 * the command returns only its status.
 * @return @li @c  0 - Success,
 *         @li @c -1 - Error.
 * See #err_t definition for detailed explanation.
 * @note None.
 */
static err_t secure_read_rsp ( secure_t *ctx, uint8_t *rsp, uint8_t rsp_len );

/**
 * @brief Secure calculate CRC function.
 * @details This function adds the bytes from the buffer to the CRC-16.
 * @param[in] crc_init : CRC of the previous bytes, or #SECURE_CRC_INIT for the first ones.
 * @param[in] crc_buf : Bytes for the calculation.
 * @param[in] len : Number of bytes.
 * @return Calculated CRC-16.
 * @note None.
 */
static uint16_t secure_calculate_crc ( uint16_t crc_init, uint8_t *crc_buf, uint8_t len );

void secure_cfg_setup ( secure_cfg_t *cfg )
{
    // Communication gpio pins
    cfg->scl = HAL_PIN_NC;
    cfg->sda = HAL_PIN_NC;

    cfg->i2c_speed   = I2C_MASTER_SPEED_STANDARD;
    cfg->i2c_address = SECURE_DEVICE_ADDRESS_0;
}

err_t secure_init ( secure_t *ctx, secure_cfg_t *cfg )
{
    i2c_master_config_t i2c_cfg;
    err_t error_flag;

    i2c_master_configure_default( &i2c_cfg );

    i2c_cfg.scl = cfg->scl;
    i2c_cfg.sda = cfg->sda;

    ctx->slave_address = cfg->i2c_address;
    ctx->i2c_speed = cfg->i2c_speed;

    error_flag = i2c_master_open( &ctx->i2c, &i2c_cfg );
    if ( I2C_MASTER_ERROR != error_flag )
    {
        error_flag = i2c_master_set_slave_address( &ctx->i2c, ctx->slave_address );
    }

    if ( I2C_MASTER_ERROR != error_flag )
    {
        error_flag = i2c_master_set_speed( &ctx->i2c, cfg->i2c_speed );
    }

    if ( I2C_MASTER_ERROR != error_flag )
    {
        // No device found on any device address.
        if ( SECURE_ERROR == secure_i2c_probe( ctx, cfg ) )
        {
            error_flag = I2C_MASTER_ERROR;
        }
    }

    return error_flag;
}

err_t secure_execute_cmd ( secure_t *ctx, uint8_t cmd, uint8_t param1, uint16_t param2,
                           uint8_t *cmd_data, uint8_t cmd_data_len, uint8_t *rsp, uint8_t rsp_len )
{
    uint8_t word_addr = SECURE_WORD_ADDR_IDLE;
    err_t error_flag = SECURE_ERROR;

    ctx->status = SECURE_STATUS_COM_ERROR;
    if ( ( cmd_data_len <= SECURE_MAX_CMD_DATA_SIZE ) && ( rsp_len <= SECURE_MAX_RSP_DATA_SIZE ) )
    {
        error_flag = secure_wake_up( ctx );
    }
    if ( SECURE_OK == error_flag )
    {
        error_flag = secure_send_cmd( ctx, cmd, param1, param2, cmd_data, cmd_data_len );
    }
    if ( SECURE_OK == error_flag )
    {
        error_flag = secure_read_rsp( ctx, rsp, rsp_len );
    }

    // The chip goes to sleep and loses its internal data if it stays awake for longer than 0.7 s.
    ( void ) i2c_master_write( &ctx->i2c, &word_addr, 1 );
    return error_flag;
}

err_t secure_sleep ( secure_t *ctx )
{
    uint8_t word_addr = SECURE_WORD_ADDR_SLEEP;

    // The chip accepts the sleep request only when it is awake.
    err_t error_flag = secure_wake_up( ctx );

    if ( SECURE_OK == error_flag )
    {
        error_flag = i2c_master_write( &ctx->i2c, &word_addr, 1 );
    }
    return error_flag;
}

err_t secure_check_com ( secure_t *ctx )
{
    uint8_t revision[ SECURE_REVISION_SIZE ] = { 0 };
    err_t error_flag = secure_get_revision( ctx, revision );

    if ( ( SECURE_OK == error_flag ) && ( SECURE_DEVICE_ID != revision[ 2 ] ) )
    {
        error_flag = SECURE_ERROR;
    }
    return error_flag;
}

err_t secure_get_revision ( secure_t *ctx, uint8_t *revision )
{
    return secure_execute_cmd( ctx, SECURE_CMD_INFO, SECURE_INFO_REVISION, 0, NULL, 0, revision, SECURE_REVISION_SIZE );
}

err_t secure_get_serial_num ( secure_t *ctx, uint8_t *serial_num )
{
    uint8_t config_block[ SECURE_CONFIG_BLOCK_SIZE ] = { 0 };
    err_t error_flag = secure_read_config( ctx, 0, config_block );

    if ( SECURE_OK == error_flag )
    {
        // The serial number is stored in bytes 0-3 and 8-12 of the configuration zone.
        ( void ) memcpy( serial_num, config_block, 4 );
        ( void ) memcpy( &serial_num[ 4 ], &config_block[ 8 ], 5 );
    }
    return error_flag;
}

err_t secure_read_config ( secure_t *ctx, uint8_t block, uint8_t *config_block )
{
    return secure_execute_cmd( ctx, SECURE_CMD_READ, SECURE_ZONE_CONFIG | SECURE_ZONE_32_BYTES, ( uint16_t ) block << 3,
                               NULL, 0, config_block, SECURE_CONFIG_BLOCK_SIZE );
}

err_t secure_get_lock_status ( secure_t *ctx, uint8_t *config_locked, uint8_t *data_locked )
{
    uint8_t config_block[ SECURE_CONFIG_BLOCK_SIZE ] = { 0 };
    err_t error_flag = secure_read_config( ctx, SECURE_LOCK_BLOCK, config_block );

    if ( SECURE_OK == error_flag )
    {
        *config_locked = 1;
        *data_locked = 1;
        if ( SECURE_NOT_LOCKED == config_block[ SECURE_LOCK_CONFIG_POS ] )
        {
            *config_locked = 0;
        }
        if ( SECURE_NOT_LOCKED == config_block[ SECURE_LOCK_DATA_POS ] )
        {
            *data_locked = 0;
        }
    }
    return error_flag;
}

err_t secure_lock_config ( secure_t *ctx )
{
    uint8_t config_block[ SECURE_CONFIG_BLOCK_SIZE ] = { 0 };
    uint16_t crc = SECURE_CRC_INIT;
    uint8_t block = 0;
    err_t error_flag = SECURE_OK;

    // The chip locks the zone only if it receives the correct CRC of the whole zone.
    while ( ( SECURE_OK == error_flag ) && ( block < SECURE_CONFIG_BLOCK_NUM ) )
    {
        error_flag = secure_read_config( ctx, block, config_block );
        crc = secure_calculate_crc( crc, config_block, SECURE_CONFIG_BLOCK_SIZE );
        block++;
    }
    if ( SECURE_OK == error_flag )
    {
        error_flag = secure_execute_cmd( ctx, SECURE_CMD_LOCK, SECURE_LOCK_CONFIG, crc, NULL, 0, NULL, 0 );
    }
    return error_flag;
}

err_t secure_get_random_num ( secure_t *ctx, uint8_t *random_num )
{
    return secure_execute_cmd( ctx, SECURE_CMD_RANDOM, SECURE_RANDOM_UPDATE_SEED, 0, NULL, 0,
                               random_num, SECURE_RANDOM_NUM_SIZE );
}

err_t secure_calculate_sha256 ( secure_t *ctx, uint8_t *message, uint16_t len, uint8_t *hash )
{
    uint16_t pos = 0;
    uint16_t rest_len = len;
    err_t error_flag = secure_execute_cmd( ctx, SECURE_CMD_SHA, SECURE_SHA_START, 0, NULL, 0, NULL, 0 );

    // Send the full blocks of the message, and then the rest of it.
    while ( ( SECURE_OK == error_flag ) && ( rest_len >= SECURE_SHA_BLOCK_SIZE ) )
    {
        error_flag = secure_execute_cmd( ctx, SECURE_CMD_SHA, SECURE_SHA_UPDATE, SECURE_SHA_BLOCK_SIZE,
                                         &message[ pos ], SECURE_SHA_BLOCK_SIZE, NULL, 0 );
        pos += SECURE_SHA_BLOCK_SIZE;
        rest_len -= SECURE_SHA_BLOCK_SIZE;
    }
    if ( SECURE_OK == error_flag )
    {
        error_flag = secure_execute_cmd( ctx, SECURE_CMD_SHA, SECURE_SHA_END, rest_len,
                                         &message[ pos ], ( uint8_t ) rest_len, hash, SECURE_HASH_SIZE );
    }
    return error_flag;
}

err_t secure_check_key ( secure_t *ctx, uint8_t slot, uint8_t *is_valid )
{
    uint8_t info[ 4 ] = { 0 };
    err_t error_flag = secure_execute_cmd( ctx, SECURE_CMD_INFO, SECURE_INFO_KEY_VALID, slot, NULL, 0, info, 4 );

    // The chip returns 4 zero bytes if the key is not valid.
    *is_valid = 0;
    if ( ( SECURE_OK == error_flag ) && ( 0U != ( info[ 0 ] | info[ 1 ] | info[ 2 ] | info[ 3 ] ) ) )
    {
        *is_valid = 1;
    }
    return error_flag;
}

err_t secure_create_key ( secure_t *ctx, uint8_t slot, uint8_t *public_key )
{
    return secure_execute_cmd( ctx, SECURE_CMD_GEN_KEY, SECURE_GEN_KEY_PRIVATE, slot, NULL, 0,
                               public_key, SECURE_PUBLIC_KEY_SIZE );
}

err_t secure_get_public_key ( secure_t *ctx, uint8_t slot, uint8_t *public_key )
{
    return secure_execute_cmd( ctx, SECURE_CMD_GEN_KEY, SECURE_GEN_KEY_PUBLIC, slot, NULL, 0,
                               public_key, SECURE_PUBLIC_KEY_SIZE );
}

err_t secure_sign_hash ( secure_t *ctx, uint8_t slot, uint8_t *hash, uint8_t *signature )
{
    uint8_t random_num[ SECURE_RANDOM_NUM_SIZE ] = { 0 };

    // Each signature uses a random number, so let the chip update its random seed first.
    err_t error_flag = secure_get_random_num( ctx, random_num );

    if ( SECURE_OK == error_flag )
    {
        error_flag = secure_execute_cmd( ctx, SECURE_CMD_NONCE, SECURE_NONCE_PASS_THROUGH, 0,
                                         hash, SECURE_HASH_SIZE, NULL, 0 );
    }
    if ( SECURE_OK == error_flag )
    {
        error_flag = secure_execute_cmd( ctx, SECURE_CMD_SIGN, SECURE_SIGN_EXTERNAL, slot, NULL, 0,
                                         signature, SECURE_SIGNATURE_SIZE );
    }
    return error_flag;
}

err_t secure_verify_signature ( secure_t *ctx, uint8_t *hash, uint8_t *signature, uint8_t *public_key,
                                uint8_t *is_valid )
{
    uint8_t cmd_data[ SECURE_SIGNATURE_SIZE + SECURE_PUBLIC_KEY_SIZE ] = { 0 };
    err_t error_flag = secure_execute_cmd( ctx, SECURE_CMD_NONCE, SECURE_NONCE_PASS_THROUGH, 0,
                                           hash, SECURE_HASH_SIZE, NULL, 0 );

    *is_valid = 0;
    if ( SECURE_OK == error_flag )
    {
        ( void ) memcpy( cmd_data, signature, SECURE_SIGNATURE_SIZE );
        ( void ) memcpy( &cmd_data[ SECURE_SIGNATURE_SIZE ], public_key, SECURE_PUBLIC_KEY_SIZE );
        error_flag = secure_execute_cmd( ctx, SECURE_CMD_VERIFY, SECURE_VERIFY_EXTERNAL, SECURE_VERIFY_P256,
                                         cmd_data, SECURE_SIGNATURE_SIZE + SECURE_PUBLIC_KEY_SIZE, NULL, 0 );
        if ( SECURE_OK == error_flag )
        {
            *is_valid = 1;
        }

        // The chip has checked the signature, and it does not belong to this hash and public key.
        if ( SECURE_STATUS_MISMATCH == ctx->status )
        {
            error_flag = SECURE_OK;
        }
    }
    return error_flag;
}

static err_t secure_i2c_probe ( secure_t *ctx, secure_cfg_t *cfg )
{
    uint8_t addr_list[ ] = { 0, SECURE_DEVICE_ADDRESS_0 };
    uint8_t addr_cnt = 0;
    err_t error_flag = SECURE_ERROR;

    // The configured address first, then the default device address.
    addr_list[ 0 ] = cfg->i2c_address;

    while ( ( SECURE_OK != error_flag ) && ( addr_cnt < sizeof ( addr_list ) ) )
    {
        // Skip a repeat of the configured address.
        if ( ( 0U == addr_cnt ) || ( cfg->i2c_address != addr_list[ addr_cnt ] ) )
        {
            ctx->slave_address = addr_list[ addr_cnt ];
            error_flag = i2c_master_set_slave_address( &ctx->i2c, ctx->slave_address );
            if ( SECURE_OK == error_flag )
            {
                error_flag = secure_check_com( ctx );
            }
        }
        addr_cnt++;
    }

    if ( SECURE_OK != error_flag )
    {
        error_flag = SECURE_ERROR;
    }
    return error_flag;
}

static err_t secure_wake_up ( secure_t *ctx )
{
    uint8_t word_addr = SECURE_WORD_ADDR_SLEEP;
    err_t error_flag = secure_send_wake_up( ctx );

    if ( SECURE_OK != error_flag )
    {
        // The chip ignores the wake-up signal while it is awake, for example after a reset of the MCU.
        // Give it time to complete any command, and put it to sleep first.
        Delay_100ms ( );
        Delay_100ms ( );
        ( void ) i2c_master_write( &ctx->i2c, &word_addr, 1 );
        Delay_1ms ( );
        error_flag = secure_send_wake_up( ctx );
    }
    return error_flag;
}

static err_t secure_send_wake_up ( secure_t *ctx )
{
    uint8_t rsp[ SECURE_RSP_STATUS_SIZE ] = { 0 };
    uint8_t zero_byte = 0;
    err_t error_flag = SECURE_OK;

    // The signal is too short at higher I2C speeds.
    if ( ( uint32_t ) I2C_MASTER_SPEED_STANDARD != ctx->i2c_speed )
    {
        // The speed change restarts the I2C module, so let the previous transfer end first.
        Delay_50us ( );
        error_flag = i2c_master_set_speed( &ctx->i2c, I2C_MASTER_SPEED_STANDARD );
    }
    if ( SECURE_OK == error_flag )
    {
        error_flag = i2c_master_set_slave_address( &ctx->i2c, SECURE_WAKE_UP_ADDRESS );
    }
    if ( SECURE_OK == error_flag )
    {
        // No device acknowledges this address, so this write returns an error.
        ( void ) i2c_master_write( &ctx->i2c, &zero_byte, 1 );

        // The chip needs at least 1.5 ms to wake up. The write also ends in this time, before the speed change.
        Delay_1ms ( );
        Delay_1ms ( );
        error_flag = i2c_master_set_slave_address( &ctx->i2c, ctx->slave_address );
    }
    if ( ( SECURE_OK == error_flag ) && ( ( uint32_t ) I2C_MASTER_SPEED_STANDARD != ctx->i2c_speed ) )
    {
        error_flag = i2c_master_set_speed( &ctx->i2c, ctx->i2c_speed );
    }
    if ( SECURE_OK == error_flag )
    {
        error_flag = i2c_master_read( &ctx->i2c, rsp, SECURE_RSP_STATUS_SIZE );
    }
    if ( ( SECURE_OK == error_flag ) &&
         ( ( SECURE_RSP_STATUS_SIZE != rsp[ 0 ] ) || ( SECURE_STATUS_WOKEN_UP != rsp[ 1 ] ) ) )
    {
        error_flag = SECURE_ERROR;
    }
    return error_flag;
}

static err_t secure_send_cmd ( secure_t *ctx, uint8_t cmd, uint8_t param1, uint16_t param2,
                               uint8_t *cmd_data, uint8_t cmd_data_len )
{
    uint8_t frame[ SECURE_CMD_DATA_POS + SECURE_MAX_CMD_DATA_SIZE + SECURE_CRC_SIZE ] = { 0 };
    uint8_t crc_pos = SECURE_CMD_DATA_POS + cmd_data_len;
    uint16_t crc;

    // The frame size and the CRC do not include the word address.
    frame[ 0 ] = SECURE_WORD_ADDR_CMD;
    frame[ 1 ] = crc_pos + SECURE_CRC_SIZE - 1U;
    frame[ 2 ] = cmd;
    frame[ 3 ] = param1;
    frame[ 4 ] = ( uint8_t ) param2;
    frame[ 5 ] = ( uint8_t ) ( param2 >> 8 );
    for ( uint8_t cnt = 0; cnt < cmd_data_len; cnt++ )
    {
        frame[ SECURE_CMD_DATA_POS + cnt ] = cmd_data[ cnt ];
    }
    crc = secure_calculate_crc( SECURE_CRC_INIT, &frame[ 1 ], crc_pos - 1U );
    frame[ crc_pos ] = ( uint8_t ) crc;
    frame[ crc_pos + 1U ] = ( uint8_t ) ( crc >> 8 );
    return i2c_master_write( &ctx->i2c, frame, crc_pos + SECURE_CRC_SIZE );
}

static err_t secure_read_rsp ( secure_t *ctx, uint8_t *rsp, uint8_t rsp_len )
{
    uint8_t frame[ SECURE_MAX_RSP_DATA_SIZE + SECURE_RSP_OVERHEAD_SIZE ] = { 0 };
    uint8_t frame_len = SECURE_RSP_STATUS_SIZE;
    uint8_t poll_cnt = SECURE_MAX_POLLS;
    err_t error_flag = SECURE_ERROR;

    if ( rsp_len > 0U )
    {
        frame_len = rsp_len + SECURE_RSP_OVERHEAD_SIZE;
    }

    // The chip does not acknowledge its address until the command is completed.
    while ( ( SECURE_OK != error_flag ) && ( poll_cnt > 0U ) )
    {
        Delay_1ms ( );
        error_flag = i2c_master_read( &ctx->i2c, frame, frame_len );
        poll_cnt--;
    }

    // If the command fails, the chip returns only a status byte instead of the data.
    if ( ( SECURE_OK == error_flag ) && ( frame_len != frame[ 0 ] ) && ( SECURE_RSP_STATUS_SIZE != frame[ 0 ] ) )
    {
        error_flag = SECURE_ERROR;
    }
    if ( SECURE_OK == error_flag )
    {
        uint8_t crc_pos = frame[ 0 ] - SECURE_CRC_SIZE;
        uint16_t crc = ( ( uint16_t ) frame[ crc_pos + 1U ] << 8 ) | frame[ crc_pos ];

        if ( crc != secure_calculate_crc( SECURE_CRC_INIT, frame, crc_pos ) )
        {
            error_flag = SECURE_ERROR;
        }
    }
    if ( SECURE_OK == error_flag )
    {
        ctx->status = SECURE_STATUS_OK;
        if ( SECURE_RSP_STATUS_SIZE == frame[ 0 ] )
        {
            ctx->status = frame[ 1 ];
        }
        if ( ( SECURE_STATUS_OK != ctx->status ) || ( frame_len != frame[ 0 ] ) )
        {
            error_flag = SECURE_ERROR;
        }
    }
    if ( SECURE_OK == error_flag )
    {
        for ( uint8_t cnt = 0; cnt < rsp_len; cnt++ )
        {
            rsp[ cnt ] = frame[ cnt + 1U ];
        }
    }
    return error_flag;
}

static uint16_t secure_calculate_crc ( uint16_t crc_init, uint8_t *crc_buf, uint8_t len )
{
    uint16_t crc = crc_init;

    for ( uint8_t cnt = 0; cnt < len; cnt++ )
    {
        // The lowest bit of each byte is processed first.
        for ( uint8_t bit_pos = 0; bit_pos < 8U; bit_pos++ )
        {
            uint16_t crc_bit = crc >> 15;
            uint16_t data_bit = ( ( uint16_t ) crc_buf[ cnt ] >> bit_pos ) & 1U;

            crc <<= 1;
            if ( crc_bit != data_bit )
            {
                crc ^= SECURE_CRC_POLYNOMIAL;
            }
        }
    }
    return crc;
}

// ------------------------------------------------------------------------- END
