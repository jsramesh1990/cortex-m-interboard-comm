/**
 * @file main.cpp
 * @brief Main application for Board 2 (C++ implementation)
 * 
 * This board receives data from Board 1, processes it, and sends responses.
 * Demonstrates object-oriented design for embedded systems.
 */

#include "uart.hpp"
#include "protocol.hpp"
#include "data_handler.hpp"
#include "stm32f4xx.h"
#include <cstdio>
#include <cstring>

// Global instances
UART uart;
Protocol protocol;
DataHandler data_handler;

// System variables
volatile uint32_t system_tick = 0;

/**
 * @brief Main application class
 */
class Application {
private:
    uint32_t last_status_sent;
    uint32_t last_led_update;
    uint8_t led_pattern;
    
public:
    Application() : last_status_sent(0), last_led_update(0), led_pattern(0) {}
    
    void init() {
        // Initialize hardware
        HAL_Init();
        SystemClock_Config();
        GPIO_Init();
        
        // Initialize communication
        uart.init(DEFAULT_BAUD_RATE);
        protocol.init(&uart);
        data_handler.init(&protocol);
        
        // Register callbacks
        protocol.register_packet_callback([this](Packet* pkt) {
            this->on_packet_received(pkt);
        });
        
        printf("Board 2 - C++ Implementation\r\n");
        printf("Protocol Version: %d.%d\r\n", 
               PROTOCOL_VERSION_MAJOR, PROTOCOL_VERSION_MINOR);
        printf("Ready to receive data...\r\n");
    }
    
    void run() {
        while (true) {
            uint32_t current_tick = system_tick;
            
            // Send system status every 3 seconds
            if (current_tick - last_status_sent >= 3000) {
                last_status_sent = current_tick;
                send_system_status();
            }
            
            // Update LED pattern
            if (current_tick - last_led_update >= 500) {
                last_led_update = current_tick;
                update_led_pattern();
            }
            
            // Process incoming data
            protocol.process();
            data_handler.process();
            
            // Small delay
            HAL_Delay(10);
        }
    }
    
private:
    void on_packet_received(Packet* packet) {
        if (!validate_packet(packet)) {
            printf("Invalid packet received\r\n");
            return;
        }
        
        printf("Packet received - CMD: 0x%02X, Length: %d\r\n",
               packet->command, packet->length);
        
        // Handle different commands
        switch (packet->command) {
            case CMD_LED_CONTROL:
                handle_led_control(packet);
                break;
                
            case CMD_SENSOR_REQUEST:
                handle_sensor_request(packet);
                break;
                
            case CMD_CONFIG_UPDATE:
                handle_config_update(packet);
                break;
                
            case CMD_HEARTBEAT:
                handle_heartbeat(packet);
                break;
                
            default:
                printf("Unhandled command: 0x%02X\r\n", packet->command);
                send_error_response(ERROR_INVALID_CMD, packet->command, 
                                   "Unknown command");
                break;
        }
    }
    
    void handle_led_control(Packet* packet) {
        if (packet->length < sizeof(LEDControlData)) {
            send_error_response(ERROR_INVALID_LENGTH, CMD_LED_CONTROL,
                               "Invalid LED data length");
            return;
        }
        
        LEDControlData* led_data = reinterpret_cast<LEDControlData*>(packet->data);
        
        printf("LED Control: ID=%d, Action=%d, Brightness=%d\r\n",
               led_data->led_id, led_data->action, led_data->brightness);
        
        // Execute LED control
        execute_led_command(led_data);
        
        // Send acknowledgment
        send_acknowledgment(CMD_LED_CONTROL);
    }
    
    void handle_sensor_request(Packet* packet) {
        if (packet->length < sizeof(SensorRequestData)) {
            send_error_response(ERROR_INVALID_LENGTH, CMD_SENSOR_REQUEST,
                               "Invalid sensor request length");
            return;
        }
        
        SensorRequestData* sensor_req = 
            reinterpret_cast<SensorRequestData*>(packet->data);
        
        printf("Sensor Request: ID=%d, Rate=%dHz, Count=%d\r\n",
               sensor_req->sensor_id, sensor_req->sampling_rate,
               sensor_req->sample_count);
        
        // Simulate sensor data collection
        uint8_t sensor_data[16];
        for (int i = 0; i < 16; i++) {
            sensor_data[i] = i + sensor_req->sensor_id;  // Simulated data
        }
        
        // Send sensor data
        Packet response;
        response.header[0] = HEADER_BYTE_1;
        response.header[1] = HEADER_BYTE_2;
        response.command = CMD_DATA_STREAM;
        response.length = 16;
        memcpy(response.data, sensor_data, 16);
        response.checksum = calculate_checksum(&response);
        
        protocol.send_packet(&response);
    }
    
    void handle_config_update(Packet* packet) {
        // Handle configuration updates
        send_acknowledgment(CMD_CONFIG_UPDATE);
    }
    
    void handle_heartbeat(Packet* packet) {
        // Respond to heartbeat
        printf("Heartbeat received\r\n");
        send_acknowledgment(CMD_HEARTBEAT);
    }
    
    void execute_led_command(const LEDControlData* led_data) {
        // Implementation depends on your hardware
        // This is a placeholder
        switch (led_data->action) {
            case LED_ON:
                GPIO_SetPin(GPIOD, GPIO_PIN_13);
                break;
            case LED_OFF:
                GPIO_ResetPin(GPIOD, GPIO_PIN_13);
                break;
            case LED_TOGGLE:
                GPIO_TogglePin(GPIOD, GPIO_PIN_13);
                break;
            case LED_BLINK:
                // Implement blinking
                break;
            case LED_PWM:
                // Implement PWM
                break;
        }
    }
    
    void send_system_status() {
        SystemStatusData status = {
            .status = 0x01,  // Running normally
            .battery_level = 85,  // 85%
            .uptime_seconds = static_cast<uint16_t>(system_tick / 1000),
            .temperature = 25  // 25°C
        };
        
        protocol.send_system_status(&status);
    }
    
    void send_acknowledgment(uint8_t command) {
        protocol.send_acknowledgment(command);
    }
    
    void send_error_response(ErrorCode error, uint8_t command, 
                            const char* message) {
        ErrorData error_data = {
            .error_code = static_cast<uint8_t>(error),
            .command_related = command
        };
        strncpy(error_data.message, message, sizeof(error_data.message) - 1);
        error_data.message[sizeof(error_data.message) - 1] = '\0';
        
        protocol.send_error_response(&error_data);
    }
    
    void update_led_pattern() {
        // Simple LED pattern
        led_pattern = (led_pattern + 1) & 0x0F;
        GPIO_WritePin(GPIOD, GPIO_PIN_14, led_pattern & 0x01);
        GPIO_WritePin(GPIOD, GPIO_PIN_15, (led_pattern >> 1) & 0x01);
    }
};

// Global application instance
Application app;

/**
 * @brief Main entry point
 */
int main(void) {
    app.init();
    app.run();
    return 0;
}

// Hardware initialization functions (similar to C version)
extern "C" {
    void SystemClock_Config(void) {
        // Same as C implementation
    }
    
    void GPIO_Init(void) {
        __HAL_RCC_GPIOD_CLK_ENABLE();
        
        GPIO_InitTypeDef GPIO_InitStruct = {0};
        
        // Configure LED pins
        GPIO_InitStruct.Pin = GPIO_PIN_13 | GPIO_PIN_14 | GPIO_PIN_15;
        GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
        GPIO_InitStruct.Pull = GPIO_NOPULL;
        GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
        HAL_GPIO_Init(GPIOD, &GPIO_InitStruct);
    }
    
    void SysTick_Handler(void) {
        system_tick++;
        HAL_IncTick();
    }
    
    // Retarget printf
    int _write(int file, char *ptr, int len) {
        uart.transmit(reinterpret_cast<uint8_t*>(ptr), len);
        return len;
    }
}
