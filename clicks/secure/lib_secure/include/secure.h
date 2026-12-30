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
 * @file secure.h
 * @brief This file contains API for Secure Click Driver.
 */

#ifndef SECURE_H
#define SECURE_H

#ifdef __cplusplus
extern "C"{
#endif

/**
 * Any initialization code needed for MCU to function properly.
 * Do not remove this line or clock might not be set correctly.
 */
#ifdef PREINIT_SUPPORTED
#include "preinit.h"
#endif

#ifdef MikroCCoreVersion
    #if MikroCCoreVersion >= 1
        #include "delays.h"
    #endif
#endif

#include "drv_digital_out.h"
#include "drv_digital_in.h"
#include "drv_i2c_master.h"

/*!
 * @addtogroup secure Secure Click Driver
 * @brief API for configuring and manipulating Secure Click driver.
 * @{
 */

/**
 * @defgroup secure_cmd Secure Commands List
 * @brief List of commands of Secure Click driver.
 */

/**
 * @addtogroup secure_cmd
 * @{
 */

/**
 * @brief Secure command list.
 * @details Specified list of ATECC508A commands of Secure Click driver.
 */
#define SECURE_CMD_PAUSE                    0x01U
#define SECURE_CMD_READ                     0x02U
#define SECURE_CMD_MAC                      0x08U
#define SECURE_CMD_HMAC                     0x11U
#define SECURE_CMD_WRITE                    0x12U
#define SECURE_CMD_GEN_DIG                  0x15U
#define SECURE_CMD_NONCE                    0x16U
#define SECURE_CMD_LOCK                     0x17U
#define SECURE_CMD_RANDOM                   0x1BU
#define SECURE_CMD_DERIVE_KEY               0x1CU
#define SECURE_CMD_UPDATE_EXTRA             0x20U
#define SECURE_CMD_COUNTER                  0x24U
#define SECURE_CMD_CHECK_MAC                0x28U
#define SECURE_CMD_INFO                     0x30U
#define SECURE_CMD_GEN_KEY                  0x40U
#define SECURE_CMD_SIGN                     0x41U
#define SECURE_CMD_ECDH                     0x43U
#define SECURE_CMD_VERIFY                   0x45U
#define SECURE_CMD_PRIV_WRITE               0x46U
#define SECURE_CMD_SHA                      0x47U

/*! @} */ // secure_cmd

/**
 * @defgroup secure_set Secure Settings
 * @brief Settings of Secure Click driver.
 */

/**
 * @addtogroup secure_set
 * @{
 */

/**
 * @brief Secure info command setting.
 * @details Specified setting for the info command of Secure Click driver, which reads the chip
 * revision, or checks if a slot holds a valid key.
 */
#define SECURE_INFO_REVISION                0x00U
#define SECURE_INFO_KEY_VALID               0x01U

/**
 * @brief Secure memory zone setting.
 * @details Specified setting for the read and write commands of Secure Click driver, which
 * selects the memory zone. The commands transfer 4 bytes, or 32 bytes if the last value is added.
 */
#define SECURE_ZONE_CONFIG                  0x00U
#define SECURE_ZONE_OTP                     0x01U
#define SECURE_ZONE_DATA                    0x02U
#define SECURE_ZONE_32_BYTES                0x80U

/**
 * @brief Secure lock command setting.
 * @details Specified setting for the lock command of Secure Click driver, which selects the zone
 * to lock. A locked zone can never be unlocked.
 */
#define SECURE_LOCK_CONFIG                  0x00U
#define SECURE_LOCK_DATA_OTP                0x01U

/**
 * @brief Secure random command setting.
 * @details Specified setting for the random command of Secure Click driver, which lets the chip
 * update its random seed when needed.
 */
#define SECURE_RANDOM_UPDATE_SEED           0x00U

/**
 * @brief Secure nonce command setting.
 * @details Specified setting for the nonce command of Secure Click driver, which loads 32 bytes
 * into the chip without changing them.
 */
#define SECURE_NONCE_PASS_THROUGH           0x03U

/**
 * @brief Secure generate key command setting.
 * @details Specified setting for the generate key command of Secure Click driver, which
 * calculates the public key of a private key, or creates a new private key.
 */
#define SECURE_GEN_KEY_PUBLIC               0x00U
#define SECURE_GEN_KEY_PRIVATE              0x04U

/**
 * @brief Secure SHA command setting.
 * @details Specified setting for the SHA command of Secure Click driver, which starts the
 * calculation, adds a 64-byte block of the message, or ends the calculation.
 */
#define SECURE_SHA_START                    0x00U
#define SECURE_SHA_UPDATE                   0x01U
#define SECURE_SHA_END                      0x02U

/**
 * @brief Secure sign command setting.
 * @details Specified setting for the sign command of Secure Click driver, which signs the hash
 * loaded with the nonce command.
 */
#define SECURE_SIGN_EXTERNAL                0x80U

/**
 * @brief Secure verify command setting.
 * @details Specified setting for the verify command of Secure Click driver, which uses the public
 * key from the command data, and selects the P-256 curve.
 */
#define SECURE_VERIFY_EXTERNAL              0x02U
#define SECURE_VERIFY_P256                  0x0004U

/**
 * @brief Secure command status setting.
 * @details Specified setting for the command status of Secure Click driver. The last value means
 * that the chip received a damaged command, or that there is no valid response.
 */
#define SECURE_STATUS_OK                    0x00U
#define SECURE_STATUS_MISMATCH              0x01U
#define SECURE_STATUS_PARSE_ERROR           0x03U
#define SECURE_STATUS_ECC_FAULT             0x05U
#define SECURE_STATUS_EXECUTION_ERROR       0x0FU
#define SECURE_STATUS_WOKEN_UP              0x11U
#define SECURE_STATUS_WATCHDOG              0xEEU
#define SECURE_STATUS_COM_ERROR             0xFFU

/**
 * @brief Secure data size setting.
 * @details Specified setting for the data sizes of Secure Click driver in bytes: chip revision,
 * serial number, block of the configuration zone, random number, SHA-256 hash, signature, public
 * key, and the largest command and response data.
 */
#define SECURE_REVISION_SIZE                4U
#define SECURE_SERIAL_NUM_SIZE              9U
#define SECURE_CONFIG_BLOCK_SIZE            32U
#define SECURE_RANDOM_NUM_SIZE              32U
#define SECURE_HASH_SIZE                    32U
#define SECURE_SIGNATURE_SIZE               64U
#define SECURE_PUBLIC_KEY_SIZE              64U
#define SECURE_MAX_CMD_DATA_SIZE            128U
#define SECURE_MAX_RSP_DATA_SIZE            64U

/**
 * @brief Secure device ID value.
 * @details Expected value of the third revision byte of Secure Click driver, which is the same in
 * all revisions of the ATECC508A.
 */
#define SECURE_DEVICE_ID                    0x50U

/**
 * @brief Secure device address setting.
 * @details Specified setting for device slave address selection of
 * Secure Click driver. The init function probes the configured address
 * first, then this default address of the ATECC508A.
 */
#define SECURE_DEVICE_ADDRESS_0             0x60U

/*! @} */ // secure_set

/**
 * @defgroup secure_map Secure MikroBUS Map
 * @brief MikroBUS pin mapping of Secure Click driver.
 */

/**
 * @addtogroup secure_map
 * @{
 */

/**
 * @brief MikroBUS pin mapping.
 * @details Mapping pins of Secure Click to the selected MikroBUS.
 */
#define SECURE_MAP_MIKROBUS( cfg, mikrobus ) \
    ( cfg ).scl = MIKROBUS( mikrobus, MIKROBUS_SCL ); \
    ( cfg ).sda = MIKROBUS( mikrobus, MIKROBUS_SDA )

/*! @} */ // secure_map
/*! @} */ // secure

/**
 * @brief Secure Click context object.
 * @details Context object definition of Secure Click driver.
 */
typedef struct
{
    // Modules
    i2c_master_t i2c;                           /**< I2C driver object. */

    // I2C slave address
    uint8_t slave_address;                      /**< Device slave address (used for I2C driver). */

    // I2C speed
    uint32_t i2c_speed;                         /**< I2C serial speed, set again after the wake-up signal. */

    // Command status
    uint8_t status;                             /**< Status of the last command. */

} secure_t;

/**
 * @brief Secure Click configuration object.
 * @details Configuration object definition of Secure Click driver.
 */
typedef struct
{
    pin_name_t scl;                             /**< Clock pin descriptor for I2C driver. */
    pin_name_t sda;                             /**< Bidirectional data pin descriptor for I2C driver. */

    uint32_t   i2c_speed;                       /**< I2C serial speed. */
    uint8_t    i2c_address;                     /**< I2C slave address, probed first. */

} secure_cfg_t;

/**
 * @brief Secure Click return value data.
 * @details Predefined enum values for driver return values.
 */
typedef enum
{
    SECURE_OK = 0,
    SECURE_ERROR = -1

} secure_return_value_t;

/*!
 * @addtogroup secure Secure Click Driver
 * @brief API for configuring and manipulating Secure Click driver.
 * @{
 */

/**
 * @brief Secure configuration object setup function.
 * @details This function initializes Click configuration structure to initial
 * values.
 * @param[out] cfg : Click configuration structure.
 * See #secure_cfg_t object definition for detailed explanation.
 * @return Nothing.
 * @note The all used pins will be set to unconnected state.
 */
void secure_cfg_setup ( secure_cfg_t *cfg );

/**
 * @brief Secure initialization function.
 * @details This function initializes all necessary pins and peripherals used
 * for this Click board. It checks the communication on the configured I2C address
 * first, then on the default device address, and uses the first one that passes.
 * @param[out] ctx : Click context object.
 * See #secure_t object definition for detailed explanation.
 * @param[in] cfg : Click configuration structure.
 * See #secure_cfg_t object definition for detailed explanation.
 * @return @li @c  0 - Success,
 *         @li @c -1 - Error.
 * See #err_t definition for detailed explanation.
 * @note None.
 */
err_t secure_init ( secure_t *ctx, secure_cfg_t *cfg );

/**
 * @brief Secure execute command function.
 * @details This function wakes up the chip, sends a command, and reads the response when the
 * command is completed. After that, it puts the chip into the idle mode, where the chip keeps
 * its internal data for the next command. The command status is saved to the context object.
 * @param[in,out] ctx : Click context object.
 * See #secure_t object definition for detailed explanation.
 * @param[in] cmd : Command.
 * @param[in] param1 : First command parameter.
 * @param[in] param2 : Second command parameter.
 * @param[in] cmd_data : Command data. It can be NULL if the command has no data.
 * @param[in] cmd_data_len : Number of command data bytes, up to #SECURE_MAX_CMD_DATA_SIZE.
 * @param[out] rsp : Response data. It can be NULL if the command returns only its status.
 * @param[in] rsp_len : Number of response data bytes, up to #SECURE_MAX_RSP_DATA_SIZE, or 0 if
 * the command returns only its status.
 * @return @li @c  0 - Success,
 *         @li @c -1 - Error.
 * See #err_t definition for detailed explanation.
 * @note None.
 */
err_t secure_execute_cmd ( secure_t *ctx, uint8_t cmd, uint8_t param1, uint16_t param2,
                           uint8_t *cmd_data, uint8_t cmd_data_len, uint8_t *rsp, uint8_t rsp_len );

/**
 * @brief Secure sleep function.
 * @details This function puts the chip into the sleep mode, which has the lowest current
 * consumption. The next command wakes up the chip.
 * @param[in] ctx : Click context object.
 * See #secure_t object definition for detailed explanation.
 * @return @li @c  0 - Success,
 *         @li @c -1 - Error.
 * See #err_t definition for detailed explanation.
 * @note The chip saves a new random seed to its EEPROM once after each sleep, when it needs a
 * random number. The EEPROM is rated for 400000 writes, so do not call this function too often.
 */
err_t secure_sleep ( secure_t *ctx );

/**
 * @brief Secure check communication function.
 * @details This function checks the communication by reading the chip revision
 * and comparing its third byte with the expected value.
 * @param[in,out] ctx : Click context object.
 * See #secure_t object definition for detailed explanation.
 * @return @li @c  0 - Success,
 *         @li @c -1 - Error.
 * See #err_t definition for detailed explanation.
 * @note None.
 */
err_t secure_check_com ( secure_t *ctx );

/**
 * @brief Secure get revision function.
 * @details This function reads the chip revision.
 * @param[in,out] ctx : Click context object.
 * See #secure_t object definition for detailed explanation.
 * @param[out] revision : Chip revision (4 bytes).
 * @return @li @c  0 - Success,
 *         @li @c -1 - Error.
 * See #err_t definition for detailed explanation.
 * @note None.
 */
err_t secure_get_revision ( secure_t *ctx, uint8_t *revision );

/**
 * @brief Secure get serial number function.
 * @details This function reads the serial number, which is different for each chip.
 * @param[in,out] ctx : Click context object.
 * See #secure_t object definition for detailed explanation.
 * @param[out] serial_num : Serial number (9 bytes).
 * @return @li @c  0 - Success,
 *         @li @c -1 - Error.
 * See #err_t definition for detailed explanation.
 * @note None.
 */
err_t secure_get_serial_num ( secure_t *ctx, uint8_t *serial_num );

/**
 * @brief Secure read configuration function.
 * @details This function reads one block of the configuration zone, which holds the chip
 * information and the settings of all key slots.
 * @param[in,out] ctx : Click context object.
 * See #secure_t object definition for detailed explanation.
 * @param[in] block : Block number, from 0 to 3.
 * @param[out] config_block : Content of the block (32 bytes).
 * @return @li @c  0 - Success,
 *         @li @c -1 - Error.
 * See #err_t definition for detailed explanation.
 * @note None.
 */
err_t secure_read_config ( secure_t *ctx, uint8_t block, uint8_t *config_block );

/**
 * @brief Secure get lock status function.
 * @details This function checks if the configuration zone and the data zone are locked.
 * @param[in,out] ctx : Click context object.
 * See #secure_t object definition for detailed explanation.
 * @param[out] config_locked : 1 if the configuration zone is locked, otherwise 0.
 * @param[out] data_locked : 1 if the data zone is locked, otherwise 0.
 * @return @li @c  0 - Success,
 *         @li @c -1 - Error.
 * See #err_t definition for detailed explanation.
 * @note None.
 */
err_t secure_get_lock_status ( secure_t *ctx, uint8_t *config_locked, uint8_t *data_locked );

/**
 * @brief Secure lock configuration function.
 * @details This function permanently locks the configuration zone with its current content. The
 * chip can create keys, signatures and random numbers only after this.
 * @param[in,out] ctx : Click context object.
 * See #secure_t object definition for detailed explanation.
 * @return @li @c  0 - Success,
 *         @li @c -1 - Error.
 * See #err_t definition for detailed explanation.
 * @note The lock can never be undone, and the settings of the key slots can not be changed after
 * it. This function returns an error if the configuration zone is already locked.
 */
err_t secure_lock_config ( secure_t *ctx );

/**
 * @brief Secure get random number function.
 * @details This function reads a random number from the chip.
 * @param[in,out] ctx : Click context object.
 * See #secure_t object definition for detailed explanation.
 * @param[out] random_num : Random number (32 bytes).
 * @return @li @c  0 - Success,
 *         @li @c -1 - Error.
 * See #err_t definition for detailed explanation.
 * @note Until the configuration zone is locked, the chip always returns the same test bytes:
 * FF FF 00 00, repeated.
 */
err_t secure_get_random_num ( secure_t *ctx, uint8_t *random_num );

/**
 * @brief Secure calculate SHA-256 function.
 * @details This function sends a message to the chip, which calculates its SHA-256 hash.
 * @param[in,out] ctx : Click context object.
 * See #secure_t object definition for detailed explanation.
 * @param[in] message : Message.
 * @param[in] len : Number of message bytes.
 * @param[out] hash : SHA-256 hash (32 bytes).
 * @return @li @c  0 - Success,
 *         @li @c -1 - Error.
 * See #err_t definition for detailed explanation.
 * @note None.
 */
err_t secure_calculate_sha256 ( secure_t *ctx, uint8_t *message, uint16_t len, uint8_t *hash );

/**
 * @brief Secure check key function.
 * @details This function checks if a slot holds a valid key.
 * @param[in,out] ctx : Click context object.
 * See #secure_t object definition for detailed explanation.
 * @param[in] slot : Slot number, from 0 to 15.
 * @param[out] is_valid : 1 if the slot holds a valid key, otherwise 0.
 * @return @li @c  0 - Success,
 *         @li @c -1 - Error.
 * See #err_t definition for detailed explanation.
 * @note The result is useful only for the slots that are configured for ECC keys. The slots of a
 * new chip hold factory test data, so always create a new key before you use such a slot.
 */
err_t secure_check_key ( secure_t *ctx, uint8_t slot, uint8_t *is_valid );

/**
 * @brief Secure create key function.
 * @details This function creates a random private key in a slot, and returns its public key. The
 * private key can not be read from the chip.
 * @param[in,out] ctx : Click context object.
 * See #secure_t object definition for detailed explanation.
 * @param[in] slot : Slot number, from 0 to 15.
 * @param[out] public_key : Public key (64 bytes).
 * @return @li @c  0 - Success,
 *         @li @c -1 - Error.
 * See #err_t definition for detailed explanation.
 * @note The configuration zone must be locked. The new key permanently replaces the old key in
 * the slot. If the status is #SECURE_STATUS_ECC_FAULT, which is rare, call this function again.
 */
err_t secure_create_key ( secure_t *ctx, uint8_t slot, uint8_t *public_key );

/**
 * @brief Secure get public key function.
 * @details This function calculates the public key of the private key in a slot.
 * @param[in,out] ctx : Click context object.
 * See #secure_t object definition for detailed explanation.
 * @param[in] slot : Slot number, from 0 to 15.
 * @param[out] public_key : Public key (64 bytes).
 * @return @li @c  0 - Success,
 *         @li @c -1 - Error.
 * See #err_t definition for detailed explanation.
 * @note The configuration zone must be locked.
 */
err_t secure_get_public_key ( secure_t *ctx, uint8_t slot, uint8_t *public_key );

/**
 * @brief Secure sign hash function.
 * @details This function creates an ECDSA signature of a hash with the private key in a slot.
 * @param[in,out] ctx : Click context object.
 * See #secure_t object definition for detailed explanation.
 * @param[in] slot : Slot number, from 0 to 15.
 * @param[in] hash : SHA-256 hash (32 bytes).
 * @param[out] signature : Signature (64 bytes).
 * @return @li @c  0 - Success,
 *         @li @c -1 - Error.
 * See #err_t definition for detailed explanation.
 * @note The configuration zone must be locked. If the status is #SECURE_STATUS_ECC_FAULT, which
 * is rare, call this function again.
 */
err_t secure_sign_hash ( secure_t *ctx, uint8_t slot, uint8_t *hash, uint8_t *signature );

/**
 * @brief Secure verify signature function.
 * @details This function checks if a signature was created from the hash, with the private key
 * that belongs to the public key.
 * @param[in,out] ctx : Click context object.
 * See #secure_t object definition for detailed explanation.
 * @param[in] hash : SHA-256 hash (32 bytes).
 * @param[in] signature : Signature (64 bytes).
 * @param[in] public_key : Public key (64 bytes).
 * @param[out] is_valid : 1 if the signature is valid, otherwise 0.
 * @return @li @c  0 - Success, the signature is checked,
 *         @li @c -1 - Error.
 * See #err_t definition for detailed explanation.
 * @note None.
 */
err_t secure_verify_signature ( secure_t *ctx, uint8_t *hash, uint8_t *signature, uint8_t *public_key,
                                uint8_t *is_valid );

#ifdef __cplusplus
}
#endif
#endif // SECURE_H

/*! @} */ // secure

// ------------------------------------------------------------------------ END
