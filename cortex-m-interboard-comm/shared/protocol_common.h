#ifndef PROTOCOL_COMMON_H
#define PROTOCOL_COMMON_H

#include <stdint.h>
#include <stdbool.h>

#ifdef __cplusplus
extern "C" {
#endif

// Protocol version
#define PROTOCOL_VERSION_MAJOR 1
#define PROTOCOL_VERSION_MINOR 0

// Communication parameters
#define DEFAULT_BAUD_RATE      115200
#define MAX_PACKET_SIZE        64
#define MAX_DATA_SIZE          32
#define TIMEOUT_MS             1000
#define MAX_RETRIES            3

// Packet delimiters
#define HEADER_BYTE_1          0xAA
#define HEADER_BYTE_2          0x55
#define ESCAPE_BYTE            0x7D
#define XON_BYTE               0x11
#define XOFF_BYTE              0x13

// Command definitions
typedef enum {
    CMD_LED_CONTROL        = 0x01,
    CMD_SENSOR_REQUEST     = 0x02,
    CMD_CONFIG_UPDATE      = 0x03,
    CMD_SYSTEM_STATUS      = 0x04,
    CMD_ERROR_RESPONSE     = 0x05,
    CMD_ACKNOWLEDGE        = 0x06,
    CMD_DATA_STREAM        = 0x07,
    CMD_HEARTBEAT          = 0x08,
    CMD_FIRMWARE_UPDATE    = 0x09,
    CMD_CUSTOM             = 0x0A
} CommandType;

// Error codes
typedef enum {
    ERROR_NONE             = 0x00,
    ERROR_CHECKSUM         = 0x01,
    ERROR_TIMEOUT          = 0x02,
    ERROR_INVALID_CMD      = 0x03,
    ERROR_INVALID_LENGTH   = 0x04,
    ERROR_BUFFER_OVERFLOW  = 0x05,
    ERROR_HARDWARE         = 0x06,
    ERROR_BUSY             = 0x07
} ErrorCode;

// LED control subcommands
typedef enum {
    LED_OFF                = 0x00,
    LED_ON                 = 0x01,
    LED_TOGGLE             = 0x02,
    LED_BLINK              = 0x03,
    LED_PWM                = 0x04
} LEDControl;

// Packet structure (packed for cross-platform compatibility)
#pragma pack(push, 1)
typedef struct {
    uint8_t header[2];          // Start bytes
    uint8_t command;            // Command type
    uint8_t length;             // Data length (0-255)
    uint8_t data[MAX_DATA_SIZE]; // Payload
    uint8_t checksum;           // XOR checksum
} Packet;

typedef struct {
    uint8_t led_id;             // LED identifier
    uint8_t action;             // Action from LEDControl enum
    uint8_t brightness;         // Brightness (0-100 or 0-255)
    uint8_t duration_ms;        // Duration in ms
} LEDControlData;

typedef struct {
    uint8_t sensor_id;          // Sensor identifier
    uint8_t sampling_rate;      // Sampling rate in Hz
    uint16_t sample_count;      // Number of samples
} SensorRequestData;

typedef struct {
    uint8_t param_id;           // Parameter identifier
    uint32_t value;             // Parameter value
} ConfigData;

typedef struct {
    uint8_t status;             // System status
    uint8_t battery_level;      // Battery level (0-100%)
    uint16_t uptime_seconds;    // System uptime
    uint8_t temperature;        // Temperature in °C
} SystemStatusData;

typedef struct {
    uint8_t error_code;         // Error code from ErrorCode enum
    uint8_t command_related;    // Command that caused error
    char message[16];           // Error message (null-terminated)
} ErrorData;
#pragma pack(pop)

// Function prototypes
uint8_t calculate_checksum(const Packet* packet);
bool validate_packet(const Packet* packet);
void print_packet_hex(const Packet* packet);
const char* command_to_string(uint8_t command);
const char* error_to_string(uint8_t error_code);

#ifdef __cplusplus
}
#endif

#endif // PROTOCOL_COMMON_H
