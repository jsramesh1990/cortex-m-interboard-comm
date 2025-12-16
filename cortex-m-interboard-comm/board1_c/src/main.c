/**
 * @file main.c
 * @brief Main application for Board 1 (C implementation)
 * 
 * This board acts as a transmitter and receiver using UART communication.
 * It demonstrates sending structured data packets to Board 2.
 */

#include "uart.h"
#include "protocol.h"
#include "stm32f4xx.h"
#include <stdio.h>
#include <string.h>

// Global variables
volatile uint32_t system_tick = 0;
volatile uint8_t led_state = 0;

// Forward declarations
static void SystemClock_Config(void);
static void GPIO_Init(void);
static void SysTick_Handler(void);
static void process_received_packet(Packet* packet);

/**
 * @brief Main application entry point
 */
int main(void) {
    // System initialization
    HAL_Init();
    SystemClock_Config();
    GPIO_Init();
    
    // Initialize peripherals
    UART_Init(DEFAULT_BAUD_RATE);
    Protocol_Init();
    
    printf("Board 1 - C Implementation\r\n");
    printf("Protocol Version: %d.%d\r\n", 
           PROTOCOL_VERSION_MAJOR, PROTOCOL_VERSION_MINOR);
    printf("Baud Rate: %d\r\n", DEFAULT_BAUD_RATE);
    
    // Main application loop
    Packet tx_packet;
    Packet rx_packet;
    uint32_t last_heartbeat = 0;
    uint32_t last_sensor_request = 0;
    
    // Initial LED control packet
    LEDControlData led_data = {
        .led_id = 1,
        .action = LED_TOGGLE,
        .brightness = 50,
        .duration_ms = 100
    };
    
    while (1) {
        uint32_t current_tick = system_tick;
        
        // Send heartbeat every 5 seconds
        if (current_tick - last_heartbeat >= 5000) {
            last_heartbeat = current_tick;
            
            // Create heartbeat packet
            memset(&tx_packet, 0, sizeof(Packet));
            tx_packet.header[0] = HEADER_BYTE_1;
            tx_packet.header[1] = HEADER_BYTE_2;
            tx_packet.command = CMD_HEARTBEAT;
            tx_packet.length = 4;  // uptime in seconds
            tx_packet.data[0] = (current_tick >> 24) & 0xFF;
            tx_packet.data[1] = (current_tick >> 16) & 0xFF;
            tx_packet.data[2] = (current_tick >> 8) & 0xFF;
            tx_packet.data[3] = current_tick & 0xFF;
            tx_packet.checksum = calculate_checksum(&tx_packet);
            
            if (Protocol_SendPacket(&tx_packet)) {
                printf("Heartbeat sent\r\n");
            }
        }
        
        // Request sensor data every 2 seconds
        if (current_tick - last_sensor_request >= 2000) {
            last_sensor_request = current_tick;
            
            SensorRequestData sensor_req = {
                .sensor_id = 0x01,  // Temperature sensor
                .sampling_rate = 10,
                .sample_count = 5
            };
            
            Protocol_SendSensorRequest(&sensor_req);
        }
        
        // Toggle local LED every second
        if (current_tick % 1000 == 0) {
            led_state = !led_state;
            GPIO_TogglePin(GPIOD, GPIO_PIN_12);
            
            // Send LED status to Board 2
            led_data.action = led_state ? LED_ON : LED_OFF;
            Protocol_SendLEDControl(&led_data);
        }
        
        // Check for received packets
        if (Protocol_ReceivePacket(&rx_packet, 10)) {
            process_received_packet(&rx_packet);
        }
        
        // Handle any pending tasks
        Protocol_Process();
        
        // Small delay to prevent CPU hogging
        HAL_Delay(10);
    }
}

/**
 * @brief Process received packet
 */
static void process_received_packet(Packet* packet) {
    if (!validate_packet(packet)) {
        printf("Invalid packet received\r\n");
        return;
    }
    
    printf("Packet received - CMD: 0x%02X, Len: %d\r\n", 
           packet->command, packet->length);
    
    switch (packet->command) {
        case CMD_ACKNOWLEDGE:
            printf("Acknowledgement received\r\n");
            break;
            
        case CMD_SYSTEM_STATUS:
            if (packet->length >= sizeof(SystemStatusData)) {
                SystemStatusData* status = (SystemStatusData*)packet->data;
                printf("Board 2 Status: Battery=%d%%, Temp=%dC\r\n",
                       status->battery_level, status->temperature);
            }
            break;
            
        case CMD_ERROR_RESPONSE:
            if (packet->length >= sizeof(ErrorData)) {
                ErrorData* error = (ErrorData*)packet->data;
                printf("Error from Board 2: %s (Code: 0x%02X)\r\n",
                       error->message, error->error_code);
            }
            break;
            
        case CMD_DATA_STREAM:
            printf("Data stream received: ");
            for (int i = 0; i < packet->length; i++) {
                printf("%02X ", packet->data[i]);
            }
            printf("\r\n");
            break;
            
        default:
            printf("Unknown command: 0x%02X\r\n", packet->command);
            break;
    }
}

/**
 * @brief System Clock Configuration
 */
static void SystemClock_Config(void) {
    RCC_OscInitTypeDef RCC_OscInitStruct = {0};
    RCC_ClkInitTypeDef RCC_ClkInitStruct = {0};
    
    // Configure the main internal regulator output voltage
    __HAL_RCC_PWR_CLK_ENABLE();
    __HAL_PWR_VOLTAGESCALING_CONFIG(PWR_REGULATOR_VOLTAGE_SCALE2);
    
    // Initialize CPU, AHB and APB buses clocks
    RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSI;
    RCC_OscInitStruct.HSIState = RCC_HSI_ON;
    RCC_OscInitStruct.HSICalibrationValue = RCC_HSICALIBRATION_DEFAULT;
    RCC_OscInitStruct.PLL.PLLState = RCC_PLL_ON;
    RCC_OscInitStruct.PLL.PLLSource = RCC_PLLSOURCE_HSI;
    RCC_OscInitStruct.PLL.PLLM = 16;
    RCC_OscInitStruct.PLL.PLLN = 336;
    RCC_OscInitStruct.PLL.PLLP = RCC_PLLP_DIV4;
    RCC_OscInitStruct.PLL.PLLQ = 7;
    HAL_RCC_OscConfig(&RCC_OscInitStruct);
    
    // Initialize CPU, AHB and APB buses clocks
    RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK|RCC_CLOCKTYPE_SYSCLK
                                |RCC_CLOCKTYPE_PCLK1|RCC_CLOCKTYPE_PCLK2;
    RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_PLLCLK;
    RCC_ClkInitStruct.AHBCLKDivider = RCC_SYSCLK_DIV1;
    RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV2;
    RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV1;
    HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_2);
}

/**
 * @brief GPIO Initialization
 */
static void GPIO_Init(void) {
    __HAL_RCC_GPIOD_CLK_ENABLE();
    
    GPIO_InitTypeDef GPIO_InitStruct = {0};
    
    // Configure LED pin
    GPIO_InitStruct.Pin = GPIO_PIN_12;
    GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
    GPIO_InitStruct.Pull = GPIO_NOPULL;
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
    HAL_GPIO_Init(GPIOD, &GPIO_InitStruct);
    
    // Configure button pin
    GPIO_InitStruct.Pin = GPIO_PIN_0;
    GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
    GPIO_InitStruct.Pull = GPIO_PULLUP;
    HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);
}

/**
 * @brief SysTick Interrupt Handler
 */
void SysTick_Handler(void) {
    system_tick++;
    HAL_IncTick();
}

/**
 * @brief Retarget printf to UART
 */
int _write(int file, char *ptr, int len) {
    UART_Transmit((uint8_t*)ptr, len);
    return len;
}
