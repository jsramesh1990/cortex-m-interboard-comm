// uart_transmitter.c
#include "stm32f4xx.h"
#include <string.h>
#include <stdint.h>

// UART configuration
#define UART_BUFFER_SIZE 256

// Initialize UART for communication
void UART_Init(void) {
    // Enable GPIOA and USART2 clocks
    RCC->AHB1ENR |= RCC_AHB1ENR_GPIOAEN;
    RCC->APB1ENR |= RCC_APB1ENR_USART2EN;
    
    // Configure PA2 (TX) and PA3 (RX) for USART2
    GPIOA->MODER &= ~(GPIO_MODER_MODER2 | GPIO_MODER_MODER3);
    GPIOA->MODER |= (GPIO_MODER_MODER2_1 | GPIO_MODER_MODER3_1);  // Alternate function
    
    GPIOA->AFR[0] &= ~(GPIO_AFRL_AFSEL2 | GPIO_AFRL_AFSEL3);
    GPIOA->AFR[0] |= (7 << GPIO_AFRL_AFSEL2_Pos) | (7 << GPIO_AFRL_AFSEL3_Pos);  // AF7 for USART2
    
    // Configure USART2
    USART2->BRR = 0x0683;  // 9600 baud @ 16MHz
    USART2->CR1 = USART_CR1_TE | USART_CR1_RE | USART_CR1_UE;
}

// Send a single character
void UART_SendChar(uint8_t ch) {
    while (!(USART2->ISR & USART_ISR_TXE));  // Wait for transmit buffer empty
    USART2->TDR = ch;
}

// Send a string
void UART_SendString(const char* str) {
    while (*str) {
        UART_SendChar(*str++);
    }
}

// Send data packet with structure
typedef struct {
    uint8_t header[2];      // Start bytes
    uint8_t command;        // Command type
    uint8_t length;         // Data length
    uint8_t data[16];       // Payload
    uint8_t checksum;       // Error checking
} DataPacket;

void UART_SendPacket(DataPacket* packet) {
    UART_SendChar(packet->header[0]);
    UART_SendChar(packet->header[1]);
    UART_SendChar(packet->command);
    UART_SendChar(packet->length);
    
    for (int i = 0; i < packet->length; i++) {
        UART_SendChar(packet->data[i]);
    }
    
    UART_SendChar(packet->checksum);
}

// Main application
int main(void) {
    // System initialization
    SystemInit();
    UART_Init();
    
    DataPacket packet = {
        .header = {0xAA, 0x55},
        .command = 0x01,
        .length = 4,
        .data = {0x10, 0x20, 0x30, 0x40},
        .checksum = 0x00
    };
    
    // Calculate checksum
    packet.checksum = packet.command ^ packet.length;
    for (int i = 0; i < packet.length; i++) {
        packet.checksum ^= packet.data[i];
    }
    
    while (1) {
        // Send data packet
        UART_SendPacket(&packet);
        
        // Update data (example)
        packet.data[0]++;
        
        // Simple delay
        for (volatile int i = 0; i < 1000000; i++);
    }
}
