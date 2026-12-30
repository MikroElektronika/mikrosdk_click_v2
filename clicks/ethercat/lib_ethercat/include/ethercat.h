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
 * @file ethercat.h
 * @brief This file contains API for EtherCAT Click Driver.
 */

#ifndef ETHERCAT_H
#define ETHERCAT_H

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
#include "drv_spi_master.h"
#include "spi_specifics.h"

/*!
 * @addtogroup ethercat EtherCAT Click Driver
 * @brief API for configuring and manipulating EtherCAT Click driver.
 * @{
 */

/**
 * @defgroup ethercat_reg EtherCAT Registers List
 * @brief List of registers of EtherCAT Click driver.
 */

/**
 * @addtogroup ethercat_reg
 * @{
 */

/**
 * @brief EtherCAT system register addresses.
 * @details Directly addressed 32-bit registers, accessed with ethercat_read_reg and ethercat_write_reg.
 * Each FIFO port is repeated at the next seven register addresses.
 */
#define ETHERCAT_REG_PRAM_RD_FIFO        0x0000U
#define ETHERCAT_REG_PRAM_WR_FIFO        0x0020U
#define ETHERCAT_REG_ID_REV              0x0050U
#define ETHERCAT_REG_IRQ_CFG             0x0054U
#define ETHERCAT_REG_INT_STS             0x0058U
#define ETHERCAT_REG_INT_EN              0x005CU
#define ETHERCAT_REG_BYTE_TEST           0x0064U
#define ETHERCAT_REG_HW_CFG              0x0074U
#define ETHERCAT_REG_PMT_CTRL            0x0084U
#define ETHERCAT_REG_GPT_CFG             0x008CU
#define ETHERCAT_REG_GPT_CNT             0x0090U
#define ETHERCAT_REG_FREE_RUN            0x009CU
#define ETHERCAT_REG_RESET_CTL           0x01F8U
#define ETHERCAT_REG_CSR_DATA            0x0300U
#define ETHERCAT_REG_CSR_CMD             0x0304U
#define ETHERCAT_REG_PRAM_RD_ADDR_LEN    0x0308U
#define ETHERCAT_REG_PRAM_RD_CMD         0x030CU
#define ETHERCAT_REG_PRAM_WR_ADDR_LEN    0x0310U
#define ETHERCAT_REG_PRAM_WR_CMD         0x0314U

/**
 * @brief EtherCAT core register addresses.
 * @details Indirectly addressed registers, accessed with ethercat_read_csr and ethercat_write_csr.
 * The comments give the register sizes. Read an 8-byte register as two 4-byte values, lower address first.
 */
#define ETHERCAT_CSR_TYPE                0x0000U    /**< 1 byte. */
#define ETHERCAT_CSR_REVISION            0x0001U    /**< 1 byte. */
#define ETHERCAT_CSR_BUILD               0x0002U    /**< 2 bytes. */
#define ETHERCAT_CSR_FMMU_SUPPORTED      0x0004U    /**< 1 byte. */
#define ETHERCAT_CSR_SM_SUPPORTED        0x0005U    /**< 1 byte. */
#define ETHERCAT_CSR_RAM_SIZE            0x0006U    /**< 1 byte. */
#define ETHERCAT_CSR_PORT_DESCRIPTOR     0x0007U    /**< 1 byte. */
#define ETHERCAT_CSR_FEATURES            0x0008U    /**< 2 bytes. */
#define ETHERCAT_CSR_STATION_ADDR        0x0010U    /**< 2 bytes. */
#define ETHERCAT_CSR_STATION_ALIAS       0x0012U    /**< 2 bytes. */
#define ETHERCAT_CSR_WRITE_ENABLE        0x0020U    /**< 1 byte. */
#define ETHERCAT_CSR_WRITE_PROTECT       0x0021U    /**< 1 byte. */
#define ETHERCAT_CSR_ESC_WRITE_ENABLE    0x0030U    /**< 1 byte. */
#define ETHERCAT_CSR_ESC_WRITE_PROTECT   0x0031U    /**< 1 byte. */
#define ETHERCAT_CSR_ESC_RESET_ECAT      0x0040U    /**< 1 byte. */
#define ETHERCAT_CSR_ESC_RESET_PDI       0x0041U    /**< 1 byte. */
#define ETHERCAT_CSR_DL_CONTROL          0x0100U    /**< 4 bytes. */
#define ETHERCAT_CSR_PHYS_RW_OFFSET      0x0108U    /**< 2 bytes. */
#define ETHERCAT_CSR_DL_STATUS           0x0110U    /**< 2 bytes. */
#define ETHERCAT_CSR_AL_CONTROL          0x0120U    /**< 2 bytes. */
#define ETHERCAT_CSR_AL_STATUS           0x0130U    /**< 2 bytes. */
#define ETHERCAT_CSR_AL_STATUS_CODE      0x0134U    /**< 2 bytes. */
#define ETHERCAT_CSR_RUN_LED_OVERRIDE    0x0138U    /**< 1 byte. */
#define ETHERCAT_CSR_PDI_CONTROL         0x0140U    /**< 1 byte. */
#define ETHERCAT_CSR_ESC_CONFIG          0x0141U    /**< 1 byte. */
#define ETHERCAT_CSR_ASIC_CONFIG         0x0142U    /**< 2 bytes. */
#define ETHERCAT_CSR_PDI_CONFIG          0x0150U    /**< 1 byte. */
#define ETHERCAT_CSR_SYNC_LATCH_CONFIG   0x0151U    /**< 1 byte. */
#define ETHERCAT_CSR_PDI_CONFIG_EXT      0x0152U    /**< 2 bytes. */
#define ETHERCAT_CSR_ECAT_EVENT_MASK     0x0200U    /**< 2 bytes. */
#define ETHERCAT_CSR_AL_EVENT_MASK       0x0204U    /**< 4 bytes. */
#define ETHERCAT_CSR_ECAT_EVENT_REQUEST  0x0210U    /**< 2 bytes. */
#define ETHERCAT_CSR_AL_EVENT_REQUEST    0x0220U    /**< 4 bytes. */
#define ETHERCAT_CSR_RX_ERROR            0x0300U    /**< 2 bytes for each port. */
#define ETHERCAT_CSR_FWD_RX_ERROR        0x0308U    /**< 1 byte for each port. */
#define ETHERCAT_CSR_ECAT_ERROR          0x030CU    /**< 1 byte. */
#define ETHERCAT_CSR_PDI_ERROR           0x030DU    /**< 1 byte. */
#define ETHERCAT_CSR_PDI_ERROR_CODE      0x030EU    /**< 1 byte. */
#define ETHERCAT_CSR_LOST_LINK           0x0310U    /**< 1 byte for each port. */
#define ETHERCAT_CSR_WD_DIVIDER          0x0400U    /**< 2 bytes. */
#define ETHERCAT_CSR_WD_TIME_PDI         0x0410U    /**< 2 bytes. */
#define ETHERCAT_CSR_WD_TIME_PROC_DATA   0x0420U    /**< 2 bytes. */
#define ETHERCAT_CSR_WD_STATUS_PROC_DATA 0x0440U    /**< 2 bytes. */
#define ETHERCAT_CSR_WD_COUNT_PROC_DATA  0x0442U    /**< 1 byte. */
#define ETHERCAT_CSR_WD_COUNT_PDI        0x0443U    /**< 1 byte. */
#define ETHERCAT_CSR_EEPROM_CONFIG       0x0500U    /**< 1 byte. */
#define ETHERCAT_CSR_EEPROM_PDI_ACCESS   0x0501U    /**< 1 byte. */
#define ETHERCAT_CSR_EEPROM_CONTROL      0x0502U    /**< 2 bytes. */
#define ETHERCAT_CSR_EEPROM_ADDR         0x0504U    /**< 4 bytes. */
#define ETHERCAT_CSR_EEPROM_DATA         0x0508U    /**< 4 bytes. */
#define ETHERCAT_CSR_MII_CONTROL         0x0510U    /**< 2 bytes. */
#define ETHERCAT_CSR_PHY_ADDR            0x0512U    /**< 1 byte. */
#define ETHERCAT_CSR_PHY_REG_ADDR        0x0513U    /**< 1 byte. */
#define ETHERCAT_CSR_PHY_DATA            0x0514U    /**< 2 bytes. */
#define ETHERCAT_CSR_MII_ECAT_ACCESS     0x0516U    /**< 1 byte. */
#define ETHERCAT_CSR_MII_PDI_ACCESS      0x0517U    /**< 1 byte. */
#define ETHERCAT_CSR_PHY_PORT_STATUS     0x0518U    /**< 1 byte for each port. */
#define ETHERCAT_CSR_FMMU                0x0600U    /**< 16 bytes for each of the three FMMUs. */
#define ETHERCAT_CSR_SM                  0x0800U    /**< 8 bytes for each of the four SyncManagers. */
#define ETHERCAT_CSR_RX_TIME_PORT_0      0x0900U    /**< 4 bytes. */
#define ETHERCAT_CSR_RX_TIME_PORT_1      0x0904U    /**< 4 bytes. */
#define ETHERCAT_CSR_RX_TIME_PORT_2      0x0908U    /**< 4 bytes. */
#define ETHERCAT_CSR_SYSTEM_TIME         0x0910U    /**< 8 bytes. */
#define ETHERCAT_CSR_RX_TIME_ECAT        0x0918U    /**< 8 bytes. */
#define ETHERCAT_CSR_SYSTEM_TIME_OFFSET  0x0920U    /**< 8 bytes. */
#define ETHERCAT_CSR_SYSTEM_TIME_DELAY   0x0928U    /**< 4 bytes. */
#define ETHERCAT_CSR_SYSTEM_TIME_DIFF    0x092CU    /**< 4 bytes. */
#define ETHERCAT_CSR_SPEED_COUNT_START   0x0930U    /**< 2 bytes. */
#define ETHERCAT_CSR_SPEED_COUNT_DIFF    0x0932U    /**< 2 bytes. */
#define ETHERCAT_CSR_SYSTEM_TIME_FILTER  0x0934U    /**< 1 byte. */
#define ETHERCAT_CSR_SPEED_COUNT_FILTER  0x0935U    /**< 1 byte. */
#define ETHERCAT_CSR_CYCLIC_CONTROL      0x0980U    /**< 1 byte. */
#define ETHERCAT_CSR_ACTIVATION          0x0981U    /**< 1 byte. */
#define ETHERCAT_CSR_SYNC_PULSE_LENGTH   0x0982U    /**< 2 bytes. */
#define ETHERCAT_CSR_ACTIVATION_STATUS   0x0984U    /**< 1 byte. */
#define ETHERCAT_CSR_SYNC0_STATUS        0x098EU    /**< 1 byte. */
#define ETHERCAT_CSR_SYNC1_STATUS        0x098FU    /**< 1 byte. */
#define ETHERCAT_CSR_CYCLIC_START_TIME   0x0990U    /**< 8 bytes. */
#define ETHERCAT_CSR_NEXT_SYNC1_PULSE    0x0998U    /**< 8 bytes. */
#define ETHERCAT_CSR_SYNC0_CYCLE_TIME    0x09A0U    /**< 4 bytes. */
#define ETHERCAT_CSR_SYNC1_CYCLE_TIME    0x09A4U    /**< 4 bytes. */
#define ETHERCAT_CSR_LATCH0_CONTROL      0x09A8U    /**< 1 byte. */
#define ETHERCAT_CSR_LATCH1_CONTROL      0x09A9U    /**< 1 byte. */
#define ETHERCAT_CSR_LATCH0_STATUS       0x09AEU    /**< 1 byte. */
#define ETHERCAT_CSR_LATCH1_STATUS       0x09AFU    /**< 1 byte. */
#define ETHERCAT_CSR_LATCH0_POS_TIME     0x09B0U    /**< 8 bytes. */
#define ETHERCAT_CSR_LATCH0_NEG_TIME     0x09B8U    /**< 8 bytes. */
#define ETHERCAT_CSR_LATCH1_POS_TIME     0x09C0U    /**< 8 bytes. */
#define ETHERCAT_CSR_LATCH1_NEG_TIME     0x09C8U    /**< 8 bytes. */
#define ETHERCAT_CSR_ECAT_CHANGE_TIME    0x09F0U    /**< 4 bytes. */
#define ETHERCAT_CSR_PDI_START_TIME      0x09F8U    /**< 4 bytes. */
#define ETHERCAT_CSR_PDI_CHANGE_TIME     0x09FCU    /**< 4 bytes. */
#define ETHERCAT_CSR_PRODUCT_ID          0x0E00U    /**< 8 bytes. */
#define ETHERCAT_CSR_VENDOR_ID           0x0E08U    /**< 8 bytes. */
#define ETHERCAT_CSR_DIGITAL_OUTPUT      0x0F00U    /**< 2 bytes. */
#define ETHERCAT_CSR_GP_OUTPUT           0x0F10U    /**< 2 bytes. */
#define ETHERCAT_CSR_GP_INPUT            0x0F18U    /**< 2 bytes. */
#define ETHERCAT_CSR_USER_RAM            0x0F80U    /**< 128 bytes. */

/**
 * @brief EtherCAT FMMU and SyncManager register offsets.
 * @details Add the offset to the base address of the selected FMMU or SyncManager. The comments give the register sizes.
 */
#define ETHERCAT_FMMU_LOGICAL_ADDR       0x00U      /**< 4 bytes. */
#define ETHERCAT_FMMU_LENGTH             0x04U      /**< 2 bytes. */
#define ETHERCAT_FMMU_LOGICAL_START_BIT  0x06U      /**< 1 byte. */
#define ETHERCAT_FMMU_LOGICAL_STOP_BIT   0x07U      /**< 1 byte. */
#define ETHERCAT_FMMU_PHYS_ADDR          0x08U      /**< 2 bytes. */
#define ETHERCAT_FMMU_PHYS_START_BIT     0x0AU      /**< 1 byte. */
#define ETHERCAT_FMMU_TYPE               0x0BU      /**< 1 byte. */
#define ETHERCAT_FMMU_ACTIVATE           0x0CU      /**< 1 byte. */
#define ETHERCAT_SM_PHYS_ADDR            0x00U      /**< 2 bytes. */
#define ETHERCAT_SM_LENGTH               0x02U      /**< 2 bytes. */
#define ETHERCAT_SM_CONTROL              0x04U      /**< 1 byte. */
#define ETHERCAT_SM_STATUS               0x05U      /**< 1 byte. */
#define ETHERCAT_SM_ACTIVATE             0x06U      /**< 1 byte. */
#define ETHERCAT_SM_PDI_CONTROL          0x07U      /**< 1 byte. */

/*! @} */ // ethercat_reg

/**
 * @defgroup ethercat_set EtherCAT Registers Settings
 * @brief Settings for registers of EtherCAT Click driver.
 */

/**
 * @addtogroup ethercat_set
 * @{
 */

/**
 * @brief EtherCAT device settings.
 * @details Default SPI clock in Hz, startup register values, process RAM limits and SPI PDI selection.
 */
#define ETHERCAT_SPI_SPEED               1000000UL
#define ETHERCAT_BYTE_TEST               0x87654321UL
#define ETHERCAT_HW_READY                0x08000000UL
#define ETHERCAT_PRAM_START              0x1000U
#define ETHERCAT_PRAM_END                0x1FFFU
#define ETHERCAT_PDI_SPI                 0x80U

/**
 * @brief EtherCAT device ID value.
 * @details Bits 31:16 of ID_REV identify the LAN9252. Bits 15:0 contain the silicon revision.
 */
#define ETHERCAT_DEVICE_ID               0x9252U

/**
 * @brief EtherCAT interrupt configuration bits.
 * @details Bits of the IRQ_CFG register. The IRQ output is disabled and set to active low, open-drain by default.
 */
#define ETHERCAT_IRQ_CFG_INT_DEAS        0xFF000000UL
#define ETHERCAT_IRQ_CFG_INT_DEAS_CLR    0x00004000UL
#define ETHERCAT_IRQ_CFG_INT_DEAS_STS    0x00002000UL
#define ETHERCAT_IRQ_CFG_IRQ_INT         0x00001000UL
#define ETHERCAT_IRQ_CFG_IRQ_EN          0x00000100UL
#define ETHERCAT_IRQ_CFG_IRQ_POL         0x00000010UL
#define ETHERCAT_IRQ_CFG_IRQ_CLK_SELECT  0x00000002UL
#define ETHERCAT_IRQ_CFG_IRQ_TYPE        0x00000001UL

/**
 * @brief EtherCAT interrupt bits.
 * @details Common bits of the INT_STS and INT_EN registers.
 */
#define ETHERCAT_INT_SW                  0x80000000UL
#define ETHERCAT_INT_READY               0x40000000UL
#define ETHERCAT_INT_PHY_B               0x08000000UL
#define ETHERCAT_INT_PHY_A               0x04000000UL
#define ETHERCAT_INT_GPT                 0x00080000UL
#define ETHERCAT_INT_PME                 0x00020000UL
#define ETHERCAT_INT_ECAT                0x00000001UL

/**
 * @brief EtherCAT reset control bits.
 * @details Self-clearing bits of the RESET_CTL register.
 */
#define ETHERCAT_RESET_CTL_ETHERCAT      0x00000040UL
#define ETHERCAT_RESET_CTL_PHY_B         0x00000004UL
#define ETHERCAT_RESET_CTL_PHY_A         0x00000002UL
#define ETHERCAT_RESET_CTL_DIGITAL       0x00000001UL

/**
 * @brief EtherCAT data link status bits.
 * @details The PDI operational bit indicates a successful EEPROM load. Link bits report physical links and
 * communication bits report stable communication. A set loop bit indicates a closed port.
 */
#define ETHERCAT_DL_PDI_OPERATIONAL      0x0001U
#define ETHERCAT_DL_PDI_WATCHDOG         0x0002U
#define ETHERCAT_DL_ENHANCED_LINK        0x0004U
#define ETHERCAT_DL_LINK_PORT_0          0x0010U
#define ETHERCAT_DL_LINK_PORT_1          0x0020U
#define ETHERCAT_DL_LOOP_PORT_0          0x0100U
#define ETHERCAT_DL_COMM_PORT_0          0x0200U
#define ETHERCAT_DL_LOOP_PORT_1          0x0400U
#define ETHERCAT_DL_COMM_PORT_1          0x0800U

/**
 * @brief EtherCAT application layer status.
 * @details The low nibble identifies the current state. Bit 4 indicates an application layer error.
 */
#define ETHERCAT_AL_STATE_MASK           0x000FU
#define ETHERCAT_AL_STATE_INIT           0x0001U
#define ETHERCAT_AL_STATE_PREOP          0x0002U
#define ETHERCAT_AL_STATE_BOOT           0x0003U
#define ETHERCAT_AL_STATE_SAFEOP         0x0004U
#define ETHERCAT_AL_STATE_OP             0x0008U
#define ETHERCAT_AL_ERROR                0x0010U

/**
 * @brief EtherCAT application layer event bits.
 * @details Common bits of the AL event mask and AL event request registers.
 */
#define ETHERCAT_AL_EVENT_AL_CONTROL     0x00000001UL
#define ETHERCAT_AL_EVENT_DC_LATCH       0x00000002UL
#define ETHERCAT_AL_EVENT_DC_SYNC0       0x00000004UL
#define ETHERCAT_AL_EVENT_DC_SYNC1       0x00000008UL
#define ETHERCAT_AL_EVENT_SM_ACTIVATION  0x00000010UL
#define ETHERCAT_AL_EVENT_EEPROM         0x00000020UL
#define ETHERCAT_AL_EVENT_WATCHDOG       0x00000040UL
#define ETHERCAT_AL_EVENT_SM0            0x00000100UL
#define ETHERCAT_AL_EVENT_SM1            0x00000200UL
#define ETHERCAT_AL_EVENT_SM2            0x00000400UL
#define ETHERCAT_AL_EVENT_SM3            0x00000800UL

/**
 * @brief Data sample selection.
 * @details This macro sets data samples for SPI modules.
 * @note Available only on Microchip PIC family devices.
 * This macro will set data sampling for all SPI modules on MCU.
 * Can be overwritten with @b ethercat_init which will set
 * @b SET_SPI_DATA_SAMPLE_MIDDLE by default on the mapped mikrobus.
 */
#define ETHERCAT_SET_DATA_SAMPLE_EDGE    SET_SPI_DATA_SAMPLE_EDGE
#define ETHERCAT_SET_DATA_SAMPLE_MIDDLE  SET_SPI_DATA_SAMPLE_MIDDLE

/*! @} */ // ethercat_set

/**
 * @defgroup ethercat_map EtherCAT MikroBUS Map
 * @brief MikroBUS pin mapping of EtherCAT Click driver.
 */

/**
 * @addtogroup ethercat_map
 * @{
 */

/**
 * @brief MikroBUS pin mapping.
 * @details Mapping pins of EtherCAT Click to the selected MikroBUS.
 */
#define ETHERCAT_MAP_MIKROBUS( cfg, mikrobus ) \
    ( cfg ).miso = MIKROBUS( mikrobus, MIKROBUS_MISO ); \
    ( cfg ).mosi = MIKROBUS( mikrobus, MIKROBUS_MOSI ); \
    ( cfg ).sck  = MIKROBUS( mikrobus, MIKROBUS_SCK ); \
    ( cfg ).cs   = MIKROBUS( mikrobus, MIKROBUS_CS ); \
    ( cfg ).sl1  = MIKROBUS( mikrobus, MIKROBUS_AN ); \
    ( cfg ).rst  = MIKROBUS( mikrobus, MIKROBUS_RST ); \
    ( cfg ).sl0  = MIKROBUS( mikrobus, MIKROBUS_PWM ); \
    ( cfg ).int_pin = MIKROBUS( mikrobus, MIKROBUS_INT )

/*! @} */ // ethercat_map
/*! @} */ // ethercat

/**
 * @brief EtherCAT Click context object.
 * @details Context object definition of EtherCAT Click driver.
 * @note Serialize access to the same device, including accesses from interrupt handlers.
 */
typedef struct
{
    // Input pins
    digital_in_t rst;           /**< LAN9252 reset pin while released. */
    digital_in_t sl1;           /**< SYNC1/LATCH1 pin on mikroBUS AN. */
    digital_in_t sl0;           /**< SYNC0/LATCH0 pin on mikroBUS PWM. */
    digital_in_t int_pin;       /**< LAN9252 interrupt pin. */

    // Modules
    spi_master_t spi;           /**< SPI driver object. */

    pin_name_t   chip_select;   /**< Chip select pin descriptor (used for SPI driver). */
    pin_name_t   rst_pin;       /**< Bidirectional, active-low LAN9252 reset pin descriptor. */

} ethercat_t;

/**
 * @brief EtherCAT Click configuration object.
 * @details Configuration object definition of EtherCAT Click driver.
 */
typedef struct
{
    // Communication gpio pins
    pin_name_t miso;            /**< Master input - slave output pin descriptor for SPI driver. */
    pin_name_t mosi;            /**< Master output - slave input pin descriptor for SPI driver. */
    pin_name_t sck;             /**< Clock pin descriptor for SPI driver. */
    pin_name_t cs;              /**< Chip select pin descriptor for SPI driver. */

    // Additional gpio pins
    pin_name_t sl1;             /**< SYNC1/LATCH1 pin on mikroBUS AN. */
    pin_name_t rst;             /**< Active-low reset pin descriptor. */
    pin_name_t sl0;             /**< SYNC0/LATCH0 pin on mikroBUS PWM. */
    pin_name_t int_pin;         /**< LAN9252 interrupt pin. */

    // Static variables
    uint32_t                          spi_speed;    /**< Hardware SPI clock in Hz, up to 30 MHz for standard reads. */
    spi_master_mode_t                 spi_mode;     /**< Hardware SPI mode. */
    spi_master_chip_select_polarity_t cs_polarity;  /**< Hardware SPI chip select polarity. */

} ethercat_cfg_t;

/**
 * @brief EtherCAT Click return value data.
 * @details Predefined enum values for driver return values.
 */
typedef enum
{
    ETHERCAT_OK = 0,
    ETHERCAT_ERROR = -1,
    ETHERCAT_TIMEOUT = -2

} ethercat_return_value_t;

/*!
 * @addtogroup ethercat EtherCAT Click Driver
 * @brief API for configuring and manipulating EtherCAT Click driver.
 * @{
 */

/**
 * @brief EtherCAT configuration object setup function.
 * @details This function initializes Click configuration structure to initial values.
 * @param[out] cfg : Click configuration structure.
 * See #ethercat_cfg_t object definition for detailed explanation.
 * @return Nothing.
 * @note Pins are unconnected. Hardware SPI defaults to 1 MHz in mode 0 with active-low chip select.
 */
void ethercat_cfg_setup ( ethercat_cfg_t *cfg );

/**
 * @brief EtherCAT initialization function.
 * @details This function initializes all necessary pins and peripherals used for this Click board. It releases the
 * RST pin and checks the communication before it initializes the SL0, SL1 and INT pins.
 * @param[out] ctx : Click context object.
 * See #ethercat_t object definition for detailed explanation.
 * @param[in] cfg : Click configuration structure.
 * See #ethercat_cfg_t object definition for detailed explanation.
 * @return @li @c  0 - Success,
 *         @li @c -1 - SPI_MASTER_ERROR or DIGITAL_IN_UNSUPPORTED_PIN.
 * See #err_t definition for detailed explanation.
 * @note A failed communication check returns SPI_MASTER_ERROR. The device is not reset, so an active EtherCAT link
 * is not interrupted.
 */
err_t ethercat_init ( ethercat_t *ctx, ethercat_cfg_t *cfg );

/**
 * @brief EtherCAT default configuration function.
 * @details This function executes a default configuration of EtherCAT Click board. It checks that the EEPROM on the
 * Click board selects SPI as the process data interface (PDI).
 * @param[in] ctx : Click context object.
 * See #ethercat_t object definition for detailed explanation.
 * @return @li @c  0 - Success,
 *         @li @c -1 - PDI control read failed or the selected interface is not SPI.
 * See #err_t definition for detailed explanation.
 * @note Call after successful initialization. This function does not modify the EEPROM.
 */
err_t ethercat_default_cfg ( ethercat_t *ctx );

/**
 * @brief EtherCAT write register function.
 * @details This function writes one 32-bit LAN9252 system register.
 * @param[in] ctx : Click context object.
 * See #ethercat_t object definition for detailed explanation.
 * @param[in] reg : DWORD-aligned register byte address.
 * @param[in] value : Register value in host byte order.
 * @return @li @c  0 - Success,
 *         @li @c -1 - Invalid register address or SPI error.
 * See #err_t definition for detailed explanation.
 * @note Use documented writable host registers. Writes to command and FIFO ports can start or advance a transfer.
 */
err_t ethercat_write_reg ( ethercat_t *ctx, uint16_t reg, uint32_t value );

/**
 * @brief EtherCAT write registers function.
 * @details This function writes consecutive 32-bit registers using the LAN9252 auto-increment mode.
 * @param[in] ctx : Click context object.
 * See #ethercat_t object definition for detailed explanation.
 * @param[in] reg : DWORD-aligned byte address of the first register.
 * @param[in] data_in : Register bytes, least significant byte first in each DWORD.
 * @param[in] len : Number of bytes to write, a nonzero multiple of four.
 * @return @li @c  0 - Success,
 *         @li @c -1 - Invalid register span or SPI error.
 * See #err_t definition for detailed explanation.
 * @note Use consecutive writable registers. Complete DWORDs may already be written on a later error.
 */
err_t ethercat_write_regs ( ethercat_t *ctx, uint16_t reg, uint8_t *data_in, uint16_t len );

/**
 * @brief EtherCAT read register function.
 * @details This function reads one 32-bit LAN9252 system register.
 * @param[in] ctx : Click context object.
 * See #ethercat_t object definition for detailed explanation.
 * @param[in] reg : DWORD-aligned register byte address.
 * @param[out] value : Register value in host byte order.
 * @return @li @c  0 - Success,
 *         @li @c -1 - Invalid register address or SPI error.
 * See #err_t definition for detailed explanation.
 * @note Reading a FIFO or clear-on-read register can change device state.
 */
err_t ethercat_read_reg ( ethercat_t *ctx, uint16_t reg, uint32_t *value );

/**
 * @brief EtherCAT read registers function.
 * @details This function reads consecutive 32-bit registers using the LAN9252 auto-increment mode.
 * @param[in] ctx : Click context object.
 * See #ethercat_t object definition for detailed explanation.
 * @param[in] reg : DWORD-aligned byte address of the first register.
 * @param[out] data_out : Register bytes, least significant byte first in each DWORD.
 * @param[in] len : Number of bytes to read, a nonzero multiple of four.
 * @return @li @c  0 - Success,
 *         @li @c -1 - Invalid register span or SPI error.
 * See #err_t definition for detailed explanation.
 * @note Use consecutive readable registers. Reading a FIFO or clear-on-read register can change device state.
 */
err_t ethercat_read_regs ( ethercat_t *ctx, uint16_t reg, uint8_t *data_out, uint16_t len );

/**
 * @brief EtherCAT check communication function.
 * @details This function polls BYTE_TEST and HW_CFG.READY before comparing the upper half of
 * #ETHERCAT_REG_ID_REV with #ETHERCAT_DEVICE_ID.
 * @param[in] ctx : Click context object.
 * See #ethercat_t object definition for detailed explanation.
 * @return @li @c  0 - Success,
 *         @li @c -1 - SPI error, startup timeout or unexpected chip ID.
 * See #err_t definition for detailed explanation.
 * @note The init function calls this check. Call it again after each device reset to wait for the device startup.
 */
err_t ethercat_check_com ( ethercat_t *ctx );

/**
 * @brief EtherCAT version read function.
 * @details This function reads the silicon revision from the lower half of #ETHERCAT_REG_ID_REV.
 * @param[in] ctx : Click context object.
 * See #ethercat_t object definition for detailed explanation.
 * @param[out] version : Silicon revision.
 * @return @li @c  0 - Success,
 *         @li @c -1 - SPI error.
 * See #err_t definition for detailed explanation.
 * @note None.
 */
err_t ethercat_get_version ( ethercat_t *ctx, uint16_t *version );

/**
 * @brief EtherCAT core register write function.
 * @details This function writes the low 1, 2 or 4 bytes of value to one core register, or to the User RAM, through
 * the CSR command interface.
 * @param[in] ctx : Click context object.
 * See #ethercat_t object definition for detailed explanation.
 * @param[in] reg : Core byte address below 0x1000, aligned to the selected size.
 * @param[in] value : Value to write, in host byte order.
 * @param[in] size : Register access width in bytes, 1, 2 or 4.
 * @return @li @c  0 - Success,
 *         @li @c -1 - Invalid transfer or SPI error,
 *         @li @c -2 - Command timed out.
 * See #err_t definition for detailed explanation.
 * @note Serialize indirect accesses. A timeout can leave a command in progress. The next access waits for it.
 */
err_t ethercat_write_csr ( ethercat_t *ctx, uint16_t reg, uint32_t value, uint8_t size );

/**
 * @brief EtherCAT core register read function.
 * @details This function reads 1, 2 or 4 bytes from one core register, or from the User RAM, through the CSR command
 * interface. The unused upper bytes of value are 0.
 * @param[in] ctx : Click context object.
 * See #ethercat_t object definition for detailed explanation.
 * @param[in] reg : Core byte address below 0x1000, aligned to the selected size.
 * @param[out] value : Core register value in host byte order, updated on success.
 * @param[in] size : Register access width in bytes, 1, 2 or 4.
 * @return @li @c  0 - Success,
 *         @li @c -1 - Invalid transfer or SPI error,
 *         @li @c -2 - Command timed out.
 * See #err_t definition for detailed explanation.
 * @note Serialize indirect accesses. A timeout can leave a command in progress. The next access waits for it.
 */
err_t ethercat_read_csr ( ethercat_t *ctx, uint16_t reg, uint32_t *value, uint8_t size );

/**
 * @brief EtherCAT process RAM write function.
 * @details This function writes the requested bytes through the LAN9252 process RAM write FIFO.
 * @param[in] ctx : Click context object.
 * See #ethercat_t object definition for detailed explanation.
 * @param[in] addr : Start byte address, 0x1000 to 0x1FFF. Unaligned addresses are supported.
 * @param[in] data_in : Input buffer.
 * @param[in] len : Nonzero byte count. The entire transfer must fit in process RAM.
 * @return @li @c  0 - Success,
 *         @li @c -1 - Invalid transfer or SPI error,
 *         @li @c -2 - FIFO or command timed out.
 * See #err_t definition for detailed explanation.
 * @note Requires an operational PDI. Respect the SyncManager mapping and serialize accesses to the FIFO.
 * A failed write may be partial. The next write clears any unfinished write command.
 */
err_t ethercat_write_pram ( ethercat_t *ctx, uint16_t addr, uint8_t *data_in, uint16_t len );

/**
 * @brief EtherCAT process RAM read function.
 * @details This function reads the requested bytes through the LAN9252 process RAM read FIFO.
 * @param[in] ctx : Click context object.
 * See #ethercat_t object definition for detailed explanation.
 * @param[in] addr : Start byte address, 0x1000 to 0x1FFF. Unaligned addresses are supported.
 * @param[out] data_out : Output buffer.
 * @param[in] len : Nonzero byte count. The entire transfer must fit in process RAM.
 * @return @li @c  0 - Success,
 *         @li @c -1 - Invalid transfer or SPI error,
 *         @li @c -2 - FIFO or command timed out.
 * See #err_t definition for detailed explanation.
 * @note Requires an operational PDI. Respect the SyncManager mapping and serialize accesses to the FIFO.
 * A failed read may update part of the buffer. The next read clears any unfinished read command.
 */
err_t ethercat_read_pram ( ethercat_t *ctx, uint16_t addr, uint8_t *data_out, uint16_t len );

/**
 * @brief EtherCAT set RST pin function.
 * @details This function drives the reset line low or switches the MCU pin to input to release it.
 * @param[in] ctx : Click context object.
 * See #ethercat_t object definition for detailed explanation.
 * @param[in] state : 0 to assert reset, 1 to release reset and resume device startup.
 * @return Nothing.
 * @note Hold the reset for at least 200 us. After release call ethercat_check_com before ethercat_default_cfg.
 */
void ethercat_set_rst_pin ( ethercat_t *ctx, uint8_t state );

/**
 * @brief EtherCAT interrupt pin reading function.
 * @details This function reads the logic level on the INT pin.
 * @param[in] ctx : Click context object.
 * See #ethercat_t object definition for detailed explanation.
 * @return @li @c 0 - Low level,
 *         @li @c 1 - High level.
 * @note The interrupt is active low by default. To use it, set the required sources in #ETHERCAT_REG_INT_EN and
 * #ETHERCAT_IRQ_CFG_IRQ_EN in #ETHERCAT_REG_IRQ_CFG.
 */
uint8_t ethercat_get_int_pin ( ethercat_t *ctx );

/**
 * @brief EtherCAT SYNC0/LATCH0 pin reading function.
 * @details This function reads the logic level on the SL0 pin (mikroBUS PWM).
 * @param[in] ctx : Click context object.
 * See #ethercat_t object definition for detailed explanation.
 * @return @li @c 0 - Low level,
 *         @li @c 1 - High level.
 * @note Configure the LAN9252 distributed clocks for SYNC output. The MCU samples the pin as an input.
 */
uint8_t ethercat_get_sl0_pin ( ethercat_t *ctx );

/**
 * @brief EtherCAT SYNC1/LATCH1 pin reading function.
 * @details This function reads the logic level on the SL1 pin (mikroBUS AN).
 * @param[in] ctx : Click context object.
 * See #ethercat_t object definition for detailed explanation.
 * @return @li @c 0 - Low level,
 *         @li @c 1 - High level.
 * @note Configure the LAN9252 distributed clocks for SYNC output. The MCU samples the pin as an input.
 */
uint8_t ethercat_get_sl1_pin ( ethercat_t *ctx );

/*! @} */ // ethercat

#ifdef __cplusplus
}
#endif
#endif // ETHERCAT_H

// ------------------------------------------------------------------------ END
