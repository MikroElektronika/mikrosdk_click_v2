/*!
 * @file main.c
 * @brief WE310F5 Click Example.
 *
 * # Description
 * Application example shows device capability of connecting to a WiFi network and
 * sending TCP/UDP messages to an echo server, or processing data from a connected BLE device.
 *
 * The demo application is composed of two sections :
 *
 * ## Application Init
 * Initializes the driver and logger.
 *
 * ## Application Task
 * Application task is split in few stages:
 *  - WE310F5_POWER_UP:
 * Powers up the device, performs a factory reset and reads system information.
 *
 *  - WE310F5_CONFIG_CONNECTION:
 * Configures connection to WiFi or BLE depending on the selected example.
 *
 *  - WE310F5_EXAMPLE:
 * Depending on the selected demo example, it sends a TCP/UDP message to an echo server over a WiFi network or 
 * processes all data from a connected BLE device and sends back an adequate response message.
 *
 * By default, the WiFi TCP/UDP example is selected.
 *
 * ## Additional Function
 * - static void we310f5_clear_app_buf ( void )
 * - static void we310f5_log_app_buf ( void )
 * - static err_t we310f5_process ( we310f5_t *ctx )
 * - static err_t we310f5_read_response ( we310f5_t *ctx, uint8_t *rsp, uint32_t max_rsp_time )
 * - static err_t we310f5_power_up ( we310f5_t *ctx )
 * - static err_t we310f5_config_connection ( we310f5_t *ctx )
 * - static err_t we310f5_example ( we310f5_t *ctx )
 *
 * @note
 * We have used the Serial Bluetooth Terminal smartphone application for the BLE example test.
 *
 * @author Stefan Filipovic
 *
 */

#include "board.h"
#include "log.h"
#include "we310f5.h"
#include "conversions.h"
#include "generic_pointer.h"

#ifndef MIKROBUS_POSITION_WE310F5
    #define MIKROBUS_POSITION_WE310F5 MIKROBUS_1
#endif

// Example selection macros
#define EXAMPLE_WIFI            0               // Example of sending messages to a TCP/UDP echo server over WiFi
#define EXAMPLE_BLE             1               // Example of processing data from BLE connected device
#define DEMO_EXAMPLE            EXAMPLE_WIFI    // Example selection macro

// WiFi credentials
#define WIFI_SSID               "MIKROE GUEST"
#define WIFI_PASSWORD           "!guest.mikroe!"

// WiFi TCP/UDP example parameters
#define REMOTE_IP               "54.187.244.144"// TCP/UDP echo server IP address
#define REMOTE_PORT             "51111"         // TCP/UDP echo server port

// Message content
#define MESSAGE_CONTENT         "WE310F5 Click board - demo example."

// Application buffer size
#define APP_BUFFER_SIZE         600
#define PROCESS_BUFFER_SIZE     200

/**
 * @brief Example states.
 * @details Predefined enum values for application example state.
 */
typedef enum
{
    WE310F5_POWER_UP = 1,
    WE310F5_CONFIG_CONNECTION,
    WE310F5_EXAMPLE

} we310f5_app_state_t;

static we310f5_t we310f5;
static log_t logger;

static uint8_t app_buf[ APP_BUFFER_SIZE + 1 ] = { 0 };
static int32_t app_buf_len = 0;
static we310f5_app_state_t app_state = WE310F5_POWER_UP;

/**
 * @brief WE310F5 clearing application buffer.
 * @details This function clears memory of application buffer and reset its length.
 * @return None.
 * @note None.
 */
static void we310f5_clear_app_buf ( void );

/**
 * @brief WE310F5 log application buffer.
 * @details This function logs data from application buffer to USB UART.
 * @return None.
 * @note None.
 */
static void we310f5_log_app_buf ( void );

/**
 * @brief WE310F5 data reading function.
 * @details This function reads data from device and concatenates data to application buffer. 
 * @param[in] ctx : Click context object.
 * See #we310f5_t object definition for detailed explanation.
 * @return @li @c  0 - Read some data.
 *         @li @c -1 - Nothing is read.
 * See #err_t definition for detailed explanation.
 * @note None.
 */
static err_t we310f5_process ( we310f5_t *ctx );

/**
 * @brief WE310F5 read response function.
 * @details This function waits for a response message, reads and displays it on the USB UART.
 * @param[in] ctx : Click context object.
 * See #we310f5_t object definition for detailed explanation.
 * @param[in] rsp : Expected response.
 * @param[in] max_rsp_time : Maximum response time in milliseconds.
 * @return @li @c  0 - OK response.
 *         @li @c -2 - Timeout error.
 *         @li @c -3 - Command error.
 * See #err_t definition for detailed explanation.
 * @note None.
 */
static err_t we310f5_read_response ( we310f5_t *ctx, uint8_t *rsp, uint32_t max_rsp_time );

/**
 * @brief WE310F5 power up function.
 * @details This function powers up the device, performs a factory reset and reads system information.
 * @param[in] ctx : Click context object.
 * See #we310f5_t object definition for detailed explanation.
 * @return @li @c    0 - OK.
 *         @li @c != 0 - Read response error.
 * See #err_t definition for detailed explanation.
 * @note None.
 */
static err_t we310f5_power_up ( we310f5_t *ctx );

/**
 * @brief WE310F5 config connection function.
 * @details This function configures connection to WiFi or BLE depending on the selected example.
 * @param[in] ctx : Click context object.
 * See #we310f5_t object definition for detailed explanation.
 * @return @li @c    0 - OK.
 *         @li @c != 0 - Read response error.
 * See #err_t definition for detailed explanation.
 * @note None.
 */
static err_t we310f5_config_connection ( we310f5_t *ctx );

/**
 * @brief WE310F5 example function.
 * @details This function performs a WiFi TCP/UDP or a BLE device terminal example.
 * @param[in] ctx : Click context object.
 * See #we310f5_t object definition for detailed explanation.
 * @return @li @c    0 - OK.
 *         @li @c != 0 - Read response error.
 * See #err_t definition for detailed explanation.
 * @note None.
 */
static err_t we310f5_example ( we310f5_t *ctx );

void application_init ( void ) 
{
    log_cfg_t log_cfg;  /**< Logger config object. */
    we310f5_cfg_t we310f5_cfg;  /**< Click config object. */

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
    we310f5_cfg_setup( &we310f5_cfg );
    WE310F5_MAP_MIKROBUS( we310f5_cfg, MIKROBUS_POSITION_WE310F5 );
    if ( UART_ERROR == we310f5_init( &we310f5, &we310f5_cfg ) ) 
    {
        log_error( &logger, " Communication init." );
        for ( ; ; );
    }
    
    log_info( &logger, " Application Task " );

    app_state = WE310F5_POWER_UP;
    log_printf( &logger, ">>> APP STATE - POWER UP <<<\r\n\n" );
}

void application_task ( void ) 
{
    switch ( app_state )
    {
        case WE310F5_POWER_UP:
        {
            if ( WE310F5_OK == we310f5_power_up( &we310f5 ) )
            {
                app_state = WE310F5_CONFIG_CONNECTION;
                log_printf( &logger, ">>> APP STATE - CONFIG CONNECTION <<<\r\n\n" );
            }
            break;
        }
        case WE310F5_CONFIG_CONNECTION:
        {
            if ( WE310F5_OK == we310f5_config_connection( &we310f5 ) )
            {
                app_state = WE310F5_EXAMPLE;
                log_printf( &logger, ">>> APP STATE - EXAMPLE <<<\r\n\n" );
            }
            break;
        }
        case WE310F5_EXAMPLE:
        {
            we310f5_example( &we310f5 );
            break;
        }
        default:
        {
            log_error( &logger, " APP STATE." );
            break;
        }
    }
}

int main ( void ) 
{
    /* Do not remove this line or clock might not be set correctly. */
    #ifdef PREINIT_SUPPORTED
    preinit();
    #endif
    
    application_init( );
    
    for ( ; ; ) 
    {
        application_task( );
    }

    return 0;
}

static void we310f5_clear_app_buf ( void ) 
{
    memset( app_buf, 0, app_buf_len );
    app_buf_len = 0;
}

static void we310f5_log_app_buf ( void )
{
    for ( int32_t buf_cnt = 0; buf_cnt < app_buf_len; buf_cnt++ )
    {
        log_printf( &logger, "%c", app_buf[ buf_cnt ] );
    }
}

static err_t we310f5_process ( we310f5_t *ctx ) 
{
    uint8_t rx_buf[ PROCESS_BUFFER_SIZE ] = { 0 };
    int32_t overflow_bytes = 0;
    int32_t rx_cnt = 0;
    int32_t rx_size = we310f5_generic_read( ctx, rx_buf, PROCESS_BUFFER_SIZE );
    if ( ( rx_size > 0 ) && ( rx_size <= APP_BUFFER_SIZE ) ) 
    {
        if ( ( app_buf_len + rx_size ) > APP_BUFFER_SIZE ) 
        {
            overflow_bytes = ( app_buf_len + rx_size ) - APP_BUFFER_SIZE;
            app_buf_len = APP_BUFFER_SIZE - rx_size;
            for ( int32_t buf_cnt = 0; buf_cnt < overflow_bytes; buf_cnt++ )
            {
                log_printf( &logger, "%c", app_buf[ buf_cnt ] );
            }
            memmove ( app_buf, &app_buf[ overflow_bytes ], app_buf_len );
            memset ( &app_buf[ app_buf_len ], 0, overflow_bytes );
        }
        for ( rx_cnt = 0; rx_cnt < rx_size; rx_cnt++ ) 
        {
            if ( rx_buf[ rx_cnt ] ) 
            {
                app_buf[ app_buf_len++ ] = rx_buf[ rx_cnt ];
            }
        }
        return WE310F5_OK;
    }
    return WE310F5_ERROR;
}

static err_t we310f5_read_response ( we310f5_t *ctx, uint8_t *rsp, uint32_t max_rsp_time ) 
{
    uint32_t timeout_cnt = 0;
    we310f5_clear_app_buf ( );
    we310f5_process( ctx );
    while ( ( 0 == strstr( app_buf, rsp ) ) &&
            ( 0 == strstr( app_buf, WE310F5_RSP_ERROR ) ) &&
            ( 0 == strstr( app_buf, WE310F5_RSP_INVALID_PARAM ) ) &&
            ( 0 == strstr( app_buf, WE310F5_RSP_INVALID_COMMAND ) ) )
    {
        we310f5_process( ctx );
        if ( timeout_cnt++ > max_rsp_time )
        {
            we310f5_log_app_buf( );
            we310f5_clear_app_buf( );
            log_error( &logger, " Timeout!" );
            return WE310F5_ERROR_TIMEOUT;
        }
        Delay_ms( 1 );
    }
    Delay_ms ( 200 );
    we310f5_process( ctx );
    we310f5_log_app_buf( );
    if ( strstr( app_buf, rsp ) )
    {
        log_printf( &logger, "--------------------------------\r\n" );
        return WE310F5_OK;
    }
    return WE310F5_ERROR_CMD;
}

static err_t we310f5_power_up ( we310f5_t *ctx )
{
    err_t error_flag = WE310F5_OK;

    log_printf( &logger, ">>> Perform device hardware reset.\r\n" );
    we310f5_reset_device ( ctx );
    error_flag |= we310f5_read_response( ctx, WE310F5_URC_READY, WE310F5_MAX_RSP_TIME_READY );
    
    log_printf( &logger, ">>> Check communication.\r\n" );
    we310f5_cmd_run( ctx, WE310F5_CMD_AT );
    error_flag |= we310f5_read_response( ctx, WE310F5_RSP_OK, WE310F5_MAX_RSP_TIME_DEFAULT );

    log_printf( &logger, ">>> Reset to factory settings.\r\n" );
    we310f5_cmd_run( ctx, WE310F5_CMD_FACTORY_RESET );
    error_flag |= we310f5_read_response( ctx, WE310F5_RSP_OK, WE310F5_MAX_RSP_TIME_FACTORY_RESET );

    log_printf( &logger, ">>> Perform device software reset.\r\n" );
    we310f5_cmd_run( ctx, WE310F5_CMD_SW_RESET );
    error_flag |= we310f5_read_response( ctx, WE310F5_URC_READY, WE310F5_MAX_RSP_TIME_FACTORY_RESET );
    
    log_printf( &logger, ">>> Get device version.\r\n" );
    we310f5_cmd_run( ctx, WE310F5_CMD_GET_EXT_VERSION );
    error_flag |= we310f5_read_response( ctx, WE310F5_RSP_OK, WE310F5_MAX_RSP_TIME_DEFAULT );

    return error_flag;
}

static err_t we310f5_config_connection ( we310f5_t *ctx )
{
    err_t error_flag = WE310F5_OK;
#if ( DEMO_EXAMPLE == EXAMPLE_WIFI )
    log_printf( &logger, ">>> Set WiFi mode to station.\r\n" );
    #define WIFI_MODE_STATION "0"
    we310f5_cmd_set( ctx, WE310F5_CMD_SET_WIFI_MODE, WIFI_MODE_STATION );
    error_flag |= we310f5_read_response( ctx, WE310F5_RSP_OK, WE310F5_MAX_RSP_TIME_DEFAULT );

    log_printf( &logger, ">>> Connect to WiFi access point.\r\n" );
    we310f5_clear_app_buf( );
    strcpy ( app_buf, "1,\"" );
    strcat ( app_buf, WIFI_SSID );
    strcat ( app_buf, "\",\"" );
    strcat ( app_buf, WIFI_PASSWORD );
    strcat ( app_buf, "\"" );
    we310f5_cmd_set( ctx, WE310F5_CMD_WIFI_CONNECT, app_buf );
    error_flag |= we310f5_read_response( ctx, WE310F5_RSP_OK, WE310F5_MAX_RSP_TIME_WIFI_CONNECT );
#elif ( DEMO_EXAMPLE == EXAMPLE_BLE )
    log_printf( &logger, ">>> Initialize BLE stack.\r\n" );
    #define START_BLE "1"
    we310f5_cmd_set( ctx, WE310F5_CMD_BLE_INIT, START_BLE );
    error_flag |= we310f5_read_response( ctx, WE310F5_RSP_OK, WE310F5_MAX_RSP_TIME_DEFAULT );

    log_printf( &logger, ">>> Get BLE device name.\r\n" );
    we310f5_cmd_get( ctx, WE310F5_CMD_BLE_NAME );
    error_flag |= we310f5_read_response( ctx, WE310F5_RSP_OK, WE310F5_MAX_RSP_TIME_DEFAULT );

    log_printf( &logger, ">>> Get BLE device address.\r\n" );
    we310f5_cmd_run( ctx, WE310F5_CMD_BLE_READ_ADDRESS );
    error_flag |= we310f5_read_response( ctx, WE310F5_RSP_OK, WE310F5_MAX_RSP_TIME_DEFAULT );

    log_printf( &logger, ">>> Enable BLE terminal I/O service.\r\n" );
    #define ENABLE_TIO "1"
    we310f5_cmd_set( ctx, WE310F5_CMD_BLE_TIO_MODE, ENABLE_TIO );
    error_flag |= we310f5_read_response( ctx, WE310F5_RSP_OK, WE310F5_MAX_RSP_TIME_DEFAULT );

    log_printf( &logger, ">>> Start BLE advertising.\r\n" );
    #define BLE_ADV_ON_WITH_TIO "0"
    we310f5_cmd_set( ctx, WE310F5_CMD_BLE_SET_ADVERTISING, BLE_ADV_ON_WITH_TIO );
    error_flag |= we310f5_read_response( ctx, WE310F5_RSP_OK, WE310F5_MAX_RSP_TIME_DEFAULT );
#else
    #error "No demo example selected"
#endif
    return error_flag;
}

static err_t we310f5_example ( we310f5_t *ctx )
{
    err_t error_flag = WE310F5_OK;
#if ( DEMO_EXAMPLE == EXAMPLE_WIFI )
    uint8_t cmd_buf[ 100 ] = { 0 };
    uint8_t * __generic_ptr urc_buf_ptr = 0;
    uint8_t tcp_cid[ 3 ] = { 0 };
    uint8_t udp_cid[ 3 ] = { 0 };
    
    log_printf( &logger, ">>> Create TCP socket.\r\n" );
    #define SOCKET_FAMILY_IPV4 "2"
    #define SOCKET_TYPE_TCP "1"
    #define SOCKET_PROTOCOL "0"
    strcpy( cmd_buf, SOCKET_FAMILY_IPV4 );
    strcat( cmd_buf, "," );
    strcat( cmd_buf, SOCKET_TYPE_TCP );
    strcat( cmd_buf, "," );
    strcat( cmd_buf, SOCKET_PROTOCOL );
    we310f5_cmd_set( &we310f5, WE310F5_CMD_SOCKET_CREATE, cmd_buf );
    error_flag |= we310f5_read_response( ctx, WE310F5_RSP_OK, WE310F5_MAX_RSP_TIME_DEFAULT );
    urc_buf_ptr = strstr( app_buf, WE310F5_URC_CREATE_SOCKET ) + strlen ( WE310F5_URC_CREATE_SOCKET );
    tcp_cid[ 0 ] = *urc_buf_ptr;
    if ( '\r' != *( urc_buf_ptr + 1 ) )
    {
        tcp_cid[ 1 ] = *( urc_buf_ptr + 1 );
    }

    log_printf( &logger, ">>> Create UDP socket.\r\n" );
    #define SOCKET_TYPE_UDP "2"
    strcpy( cmd_buf, SOCKET_FAMILY_IPV4 );
    strcat( cmd_buf, "," );
    strcat( cmd_buf, SOCKET_TYPE_UDP );
    strcat( cmd_buf, "," );
    strcat( cmd_buf, SOCKET_PROTOCOL );
    we310f5_cmd_set( &we310f5, WE310F5_CMD_SOCKET_CREATE, cmd_buf );
    error_flag |= we310f5_read_response( ctx, WE310F5_RSP_OK, WE310F5_MAX_RSP_TIME_DEFAULT );
    urc_buf_ptr = strstr( app_buf, WE310F5_URC_CREATE_SOCKET ) + strlen ( WE310F5_URC_CREATE_SOCKET );
    udp_cid[ 0 ] = *urc_buf_ptr;
    if ( '\r' != *( urc_buf_ptr + 1 ) )
    {
        udp_cid[ 1 ] = *( urc_buf_ptr + 1 );
    }

    log_printf( &logger, ">>> Connect TCP socket.\r\n" );
    strcpy( cmd_buf, tcp_cid );
    strcat( cmd_buf, "," );
    strcat( cmd_buf, REMOTE_IP );
    strcat( cmd_buf, "," );
    strcat( cmd_buf, REMOTE_PORT );
    we310f5_cmd_set( &we310f5, WE310F5_CMD_SOCKET_CONNECT_TCP, cmd_buf );
    error_flag |= we310f5_read_response( ctx, WE310F5_RSP_OK, WE310F5_MAX_RSP_TIME_DEFAULT );

    // Get message length
    uint8_t message_len_buf[ 10 ] = { 0 };
    uint16_t message_len = strlen( MESSAGE_CONTENT );
    uint16_to_str( message_len, message_len_buf );
    l_trim( message_len_buf );
    r_trim( message_len_buf );

    log_printf( &logger, ">>> Write message to TCP connection.\r\n" );
    strcpy( cmd_buf, tcp_cid );
    strcat( cmd_buf, ",,," );
    strcat( cmd_buf, message_len_buf );
    strcat( cmd_buf, "," );
    strcat( cmd_buf, MESSAGE_CONTENT );
    we310f5_cmd_set( &we310f5, WE310F5_CMD_SOCKET_SEND_DATA, cmd_buf );
    error_flag |= we310f5_read_response( ctx, WE310F5_RSP_OK, WE310F5_MAX_RSP_TIME_DEFAULT );

    log_printf( &logger, ">>> Read response from TCP connection.\r\n" );
    strcpy( cmd_buf, tcp_cid );
    strcat( cmd_buf, "," );
    strcat( cmd_buf, message_len_buf );
    we310f5_cmd_set( &we310f5, WE310F5_CMD_SOCKET_READ_DATA, cmd_buf );
    error_flag |= we310f5_read_response( ctx, WE310F5_RSP_OK, WE310F5_MAX_RSP_TIME_DEFAULT );

    log_printf( &logger, ">>> Write message to UDP connection.\r\n" );
    strcpy( cmd_buf, udp_cid );
    strcat( cmd_buf, "," );
    strcat( cmd_buf, REMOTE_IP );
    strcat( cmd_buf, "," );
    strcat( cmd_buf, REMOTE_PORT );
    strcat( cmd_buf, "," );
    strcat( cmd_buf, message_len_buf );
    strcat( cmd_buf, "," );
    strcat( cmd_buf, MESSAGE_CONTENT );
    we310f5_cmd_set( &we310f5, WE310F5_CMD_SOCKET_SEND_DATA, cmd_buf );
    error_flag |= we310f5_read_response( ctx, WE310F5_RSP_OK, WE310F5_MAX_RSP_TIME_DEFAULT );

    log_printf( &logger, ">>> Read response from UDP connection.\r\n" );
    strcpy( cmd_buf, udp_cid );
    strcat( cmd_buf, "," );
    strcat( cmd_buf, message_len_buf );
    we310f5_cmd_set( &we310f5, WE310F5_CMD_SOCKET_READ_DATA, cmd_buf );
    error_flag |= we310f5_read_response( ctx, WE310F5_RSP_OK, WE310F5_MAX_RSP_TIME_DEFAULT );
    
    log_printf( &logger, ">>> Close TCP socket.\r\n" );
    we310f5_cmd_set( &we310f5, WE310F5_CMD_SOCKET_CLOSE, tcp_cid );
    error_flag |= we310f5_read_response( ctx, WE310F5_RSP_OK, WE310F5_MAX_RSP_TIME_DEFAULT );
    
    log_printf( &logger, ">>> Close UDP socket.\r\n" );
    we310f5_cmd_set( &we310f5, WE310F5_CMD_SOCKET_CLOSE, udp_cid );
    error_flag |= we310f5_read_response( ctx, WE310F5_RSP_OK, WE310F5_MAX_RSP_TIME_DEFAULT );
    Delay_ms ( 1000 );
    Delay_ms ( 1000 );
    Delay_ms ( 1000 );
    Delay_ms ( 1000 );
    Delay_ms ( 1000 );
#elif ( DEMO_EXAMPLE == EXAMPLE_BLE )
    uint8_t * __generic_ptr urc_buf_ptr = 0;
    uint8_t ble_cid[ 3 ] = { 0 };
    uint8_t message_len_buf[ 10 ] = { 0 };
    uint32_t timeout_cnt = 0;

    #define BLE_TERMINAL_TIMEOUT_MS         60000
    #define BLE_TERMINAL_MESSAGE_FREQ_MS    5000
    #define TERMINATION_CMD                 "END"
    #define TERMINATION_RESPONSE            "Acknowledged, the connection will be terminated in a few seconds."
    #define TERMINATION_TIMEOUT             "Timeout, closing the connection in a few seconds."
    #define NEW_LINE_STRING                 "\r\n"

    log_printf( &logger, ">>> Get BLE device name.\r\n" );
    we310f5_cmd_get( ctx, WE310F5_CMD_BLE_NAME );
    error_flag |= we310f5_read_response( ctx, WE310F5_RSP_OK, WE310F5_MAX_RSP_TIME_DEFAULT );

    log_printf( &logger, ">>> Waiting for a BLE peer to establish connection with the Click board...\r\n" );
    while ( WE310F5_OK != we310f5_read_response( ctx, WE310F5_URC_BTIO_CONNECTED, WE310F5_MAX_RSP_TIME_BLE_CONNECT ) );

    urc_buf_ptr = strstr( app_buf, WE310F5_URC_BLE_CONNECTED ) + strlen ( WE310F5_URC_BLE_CONNECTED );
    ble_cid[ 0 ] = *urc_buf_ptr;
    if ( '\r' != *( urc_buf_ptr + 1 ) )
    {
        ble_cid[ 1 ] = *( urc_buf_ptr + 1 );
    }

    log_printf( &logger, ">>> Waiting for data (up to 60 seconds)...\r\n" );
    log_printf( &logger, ">>> Connection will be terminated if the Click receives an \"END\" string.\r\n" );
    for ( ; ; )
    {
        we310f5_clear_app_buf( );
        if ( WE310F5_OK == we310f5_process( ctx ) )
        {
            Delay_ms ( 100 );
            timeout_cnt = 0;
            we310f5_process( ctx );
            we310f5_log_app_buf( );
            if ( strstr( app_buf, WE310F5_URC_BLE_DISCONNECTED ) )
            {
                log_printf( &logger, ">>> BLE client has terminated the connection.\r\n" );
                break;
            }
            else if ( strstr( app_buf, TERMINATION_CMD ) )
            {
                log_printf( &logger, ">>> Terminate connection on demand.\r\n" );
                we310f5_generic_write ( ctx, TERMINATION_RESPONSE, strlen ( TERMINATION_RESPONSE ) );
                we310f5_generic_write ( ctx, NEW_LINE_STRING, strlen ( NEW_LINE_STRING ) );
                Delay_ms ( 1000 );
                log_printf( &logger, ">>> Switching back to command mode.\r\n" );
                we310f5_generic_write ( ctx, WE310F5_CMD_SWITCH_TO_AT_MODE, strlen ( WE310F5_CMD_SWITCH_TO_AT_MODE ) );
                Delay_ms ( 1000 );
                error_flag |= we310f5_read_response( ctx, WE310F5_RSP_OK, WE310F5_MAX_RSP_TIME_DEFAULT );
                
                log_printf( &logger, ">>> Disconnect BLE device.\r\n" );
                we310f5_cmd_set( ctx, WE310F5_CMD_BLE_DISCONNECT, ble_cid );
                error_flag |= we310f5_read_response( ctx, WE310F5_RSP_OK, WE310F5_MAX_RSP_TIME_DEFAULT );
                break;
            }
        }
        timeout_cnt++;
        if ( 0 == ( timeout_cnt % BLE_TERMINAL_MESSAGE_FREQ_MS ) )
        {
            log_printf( &logger, ">>> Sending \"%s\" message to connected device.\r\n", ( char * ) MESSAGE_CONTENT );
            we310f5_generic_write ( ctx, MESSAGE_CONTENT, strlen ( MESSAGE_CONTENT ) );
            we310f5_generic_write ( ctx, NEW_LINE_STRING, strlen ( NEW_LINE_STRING ) );
        }
        if ( BLE_TERMINAL_TIMEOUT_MS < timeout_cnt )
        {
            log_printf( &logger, ">>> Terminate connection due to 60s timeout expiration.\r\n" );
            we310f5_generic_write ( ctx, TERMINATION_TIMEOUT, strlen ( TERMINATION_TIMEOUT ) );
            we310f5_generic_write ( ctx, NEW_LINE_STRING, strlen ( NEW_LINE_STRING ) );
            Delay_ms ( 1000 );
            log_printf( &logger, ">>> Switching back to command mode.\r\n" );
            we310f5_generic_write ( ctx, WE310F5_CMD_SWITCH_TO_AT_MODE, strlen ( WE310F5_CMD_SWITCH_TO_AT_MODE ) );
            Delay_ms ( 1000 );
            error_flag |= we310f5_read_response( ctx, WE310F5_RSP_OK, WE310F5_MAX_RSP_TIME_DEFAULT );
            
            log_printf( &logger, ">>> Disconnect BLE device.\r\n" );
            we310f5_cmd_set( ctx, WE310F5_CMD_BLE_DISCONNECT, ble_cid );
            error_flag |= we310f5_read_response( ctx, WE310F5_RSP_OK, WE310F5_MAX_RSP_TIME_DEFAULT );
            break;
        }
        Delay_ms ( 1 );
    }
#else
    #error "No demo example selected"
#endif
    return error_flag;
}

// ------------------------------------------------------------------------ END
