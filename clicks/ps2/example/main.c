/*!
 * @file main.c
 * @brief PS 2 Click example
 *
 * # Description
 * This example displays the keys pressed on a PS/2 keyboard, or the bytes sent by a PS/2 mouse,
 * in the serial terminal.
 *
 * The demo application is composed of two sections :
 *
 * ## Application Init
 * Initializes the logger and PS/2 driver, reads the device ID, enables keyboard scanning or mouse
 * reporting, and checks the device acknowledgement.
 *
 * ## Application Task
 * Reads one byte from the device. For a keyboard, it decodes the scan codes (set 2) and displays
 * the character (US layout) and the scan code of each pressed key. A key without a character, such as
 * Enter, is displayed only as its scan code. The bytes of a mouse are displayed in hexadecimal.
 *
 * ## Additional Function
 * - static void ps2_log_key ( uint8_t received )
 * - static char ps2_get_char ( uint16_t scan_code, uint8_t shift, uint8_t caps_lock )
 *
 * @note
 * Connect the keyboard or mouse before power-up and provide 5 V on mikroBUS.
 * PS 2 Click pulls DAT (RST) and CLK (CS) up to 5 V through 1 kOhm resistors, so both host pins
 * must be 5 V tolerant and able to sink about 5 mA. If they are not, use a bidirectional open-drain
 * level translator that can sink this current on both lines.
 * Caps Lock changes the letters, but the example does not turn on its LED.
 *
 * @author Stefan Filipovic
 *
 */

#include "board.h"
#include "log.h"
#include "ps2.h"

#ifndef MIKROBUS_POSITION_PS2
    #define MIKROBUS_POSITION_PS2 MIKROBUS_1
#endif

// Scan code prefixes, and scan codes of the keys that change the characters
#define PREFIX_EXTENDED             0xE0U
#define PREFIX_RELEASED             0xF0U
#define KEY_LEFT_SHIFT              0x12U
#define KEY_RIGHT_SHIFT             0x59U
#define KEY_CAPS_LOCK               0x58U

/**
 * @brief PS 2 key object.
 * @details Scan code of a key, and its characters without and with Shift.
 */
typedef struct
{
    uint16_t scan_code;     /**< Set 2 scan code. The upper byte is 0xE0 for an extended key. */
    char normal;            /**< Character without Shift. */
    char shifted;           /**< Character with Shift. */

} ps2_key_t;

static ps2_t ps2;
static log_t logger;

static uint8_t device_id = 0;

/**
 * @brief PS 2 log key function.
 * @details This function processes one byte from a keyboard. When the scan code of a pressed key is complete,
 * the function logs it to USB UART, together with the character if the key has one.
 * @param[in] received : Byte received from the keyboard.
 * @return None.
 * @note None.
 */
static void ps2_log_key ( uint8_t received );

/**
 * @brief PS 2 get character function.
 * @details This function finds the character of a key on the US keyboard layout.
 * @param[in] scan_code : Set 2 scan code. The upper byte is 0xE0 for an extended key.
 * @param[in] shift : Shift state (0 - Released, 1 - Pressed).
 * @param[in] caps_lock : Caps Lock state (0 - Off, 1 - On).
 * @return Character of the key, or 0 if the key does not have one.
 * @note The numeric keypad gives digits, as it does with Num Lock on.
 */
static char ps2_get_char ( uint16_t scan_code, uint8_t shift, uint8_t caps_lock );

static void application_init ( void )
{
    log_cfg_t log_cfg;  /**< Logger config object. */
    ps2_cfg_t ps2_cfg;  /**< Click config object. */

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
    if ( LOG_ERROR == log_init( &logger, &log_cfg ) )
    {
        for ( ; ; ) { }
    }
    log_info( &logger, " Application Init " );

    // Allow the peripheral to finish its power-on self-test before inhibiting CLK.
    Delay_1sec( );

    // Click initialization.
    ps2_cfg_setup( &ps2_cfg );
    PS2_MAP_MIKROBUS( ps2_cfg, MIKROBUS_POSITION_PS2 );
    if ( DIGITAL_IN_UNSUPPORTED_PIN == ps2_init( &ps2, &ps2_cfg ) )
    {
        log_error( &logger, " Communication init." );
        for ( ; ; ) { }
    }

    // Only the bytes of a keyboard are decoded. Read the ID before the device is enabled.
    if ( PS2_OK == ps2_read_id( &ps2, &device_id ) )
    {
        log_printf( &logger, " Device ID: 0x%.2X\r\n", ( uint16_t ) device_id );
    }

    if ( PS2_ERROR == ps2_default_cfg ( &ps2 ) )
    {
        log_error( &logger, " Default configuration." );
        for ( ; ; ) { }
    }
    
    log_info( &logger, " Application Task " );
}

static void application_task ( void )
{
    uint8_t received;
    err_t error_flag = ps2_generic_read( &ps2, &received );

    if ( PS2_NO_DATA != error_flag )
    {
        if ( PS2_OK == error_flag )
        {
            if ( PS2_ID_KEYBOARD == device_id )
            {
                ps2_log_key( received );
            }
            else
            {
                log_printf( &logger, "0x%.2X\r\n", ( uint16_t ) received );
            }
        }
        else
        {
            log_error( &logger, " PS/2 receive error %d", ( int16_t ) error_flag );
            Delay_100ms( );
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

static void ps2_log_key ( uint8_t received )
{
    static uint8_t prefix = 0;
    static uint8_t pressed = 1;
    static uint8_t shift = 0;
    static uint8_t caps_lock = 0;

    if ( PREFIX_EXTENDED == received )
    {
        prefix = received;
    }
    else if ( PREFIX_RELEASED == received )
    {
        pressed = 0;
    }
    else
    {
        uint16_t scan_code = ( ( uint16_t ) prefix << 8 ) | received;

        if ( ( KEY_LEFT_SHIFT == scan_code ) || ( KEY_RIGHT_SHIFT == scan_code ) )
        {
            shift = pressed;
        }
        else if ( 1U == pressed )
        {
            char key = ps2_get_char( scan_code, shift, caps_lock );

            if ( '\0' != key )
            {
                log_printf( &logger, " Key: %c (0x%.2X)\r\n", ( int16_t ) key, scan_code );
            }
            else
            {
                log_printf( &logger, " Key: 0x%.2X\r\n", scan_code );
            }
        }
        else if ( KEY_CAPS_LOCK == scan_code )
        {
            // A held key repeats its scan code, so Caps Lock changes when the key is released.
            caps_lock ^= 1U;
        }
        else
        {
            // Nothing is displayed when any other key is released.
        }
        prefix = 0;
        pressed = 1;
    }
}

static char ps2_get_char ( uint16_t scan_code, uint8_t shift, uint8_t caps_lock )
{
    static const ps2_key_t key_map[ ] =
    {
        // Numbers and symbols
        { 0x0EU, '`', '~' }, { 0x16U, '1', '!' }, { 0x1EU, '2', '@' }, { 0x26U, '3', '#' }, { 0x25U, '4', '$' },
        { 0x2EU, '5', '%' }, { 0x36U, '6', '^' }, { 0x3DU, '7', '&' }, { 0x3EU, '8', '*' }, { 0x46U, '9', '(' },
        { 0x45U, '0', ')' }, { 0x4EU, '-', '_' }, { 0x55U, '=', '+' }, { 0x54U, '[', '{' }, { 0x5BU, ']', '}' },
        { 0x5DU, '\\', '|' }, { 0x4CU, ';', ':' }, { 0x52U, '\'', '"' }, { 0x41U, ',', '<' }, { 0x49U, '.', '>' },
        { 0x4AU, '/', '?' }, { 0x29U, ' ', ' ' },
        // Letters
        { 0x1CU, 'a', 'A' }, { 0x32U, 'b', 'B' }, { 0x21U, 'c', 'C' }, { 0x23U, 'd', 'D' }, { 0x24U, 'e', 'E' },
        { 0x2BU, 'f', 'F' }, { 0x34U, 'g', 'G' }, { 0x33U, 'h', 'H' }, { 0x43U, 'i', 'I' }, { 0x3BU, 'j', 'J' },
        { 0x42U, 'k', 'K' }, { 0x4BU, 'l', 'L' }, { 0x3AU, 'm', 'M' }, { 0x31U, 'n', 'N' }, { 0x44U, 'o', 'O' },
        { 0x4DU, 'p', 'P' }, { 0x15U, 'q', 'Q' }, { 0x2DU, 'r', 'R' }, { 0x1BU, 's', 'S' }, { 0x2CU, 't', 'T' },
        { 0x3CU, 'u', 'U' }, { 0x2AU, 'v', 'V' }, { 0x1DU, 'w', 'W' }, { 0x22U, 'x', 'X' }, { 0x35U, 'y', 'Y' },
        { 0x1AU, 'z', 'Z' },
        // Numeric keypad
        { 0x70U, '0', '0' }, { 0x69U, '1', '1' }, { 0x72U, '2', '2' }, { 0x7AU, '3', '3' }, { 0x6BU, '4', '4' },
        { 0x73U, '5', '5' }, { 0x74U, '6', '6' }, { 0x6CU, '7', '7' }, { 0x75U, '8', '8' }, { 0x7DU, '9', '9' },
        { 0x71U, '.', '.' }, { 0x79U, '+', '+' }, { 0x7BU, '-', '-' }, { 0x7CU, '*', '*' }, { 0xE04AU, '/', '/' }
    };
    char key = '\0';

    for ( uint8_t cnt = 0; cnt < ( sizeof( key_map ) / sizeof( key_map[ 0 ] ) ); cnt++ )
    {
        if ( scan_code == key_map[ cnt ].scan_code )
        {
            uint8_t use_shifted = shift;

            key = key_map[ cnt ].normal;
            // Caps Lock reverses Shift, but only for letters.
            if ( ( key >= 'a' ) && ( key <= 'z' ) )
            {
                use_shifted ^= caps_lock;
            }
            if ( 1U == use_shifted )
            {
                key = key_map[ cnt ].shifted;
            }
        }
    }

    return key;
}

// ------------------------------------------------------------------------ END
