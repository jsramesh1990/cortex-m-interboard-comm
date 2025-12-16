// uart_receiver.cpp
#include "stm32f4xx.h"
#include <cstdint>
#include <cstring>

class UARTReceiver {
private:
    static constexpr uint32_t BUFFER_SIZE = 256;
    static constexpr uint8_t HEADER_BYTE1 = 0xAA;
    static constexpr uint8_t HEADER_BYTE2 = 0x55;
    
    uint8_t rx_buffer[BUFFER_SIZE];
    uint32_t buffer_index;
    bool packet_received;
    
public:
    UARTReceiver() : buffer_index(0), packet_received(false) {
        memset(rx_buffer, 0, BUFFER_SIZE);
    }
    
    void init() {
        // Enable GPIOA and USART2 clocks
        RCC->AHB1ENR |= RCC_AHB1ENR_GPIOAEN;
        RCC->APB1ENR |= RCC_APB1ENR_USART2EN;
        
        // Configure PA2 (TX) and PA3 (RX) for USART2
        GPIOA->MODER &= ~(GPIO_MODER_MODER2 | GPIO_MODER_MODER3);
        GPIOA->MODER |= (GPIO_MODER_MODER2_1 | GPIO_MODER_MODER3_1);
        
        GPIOA->AFR[0] &= ~(GPIO_AFRL_AFSEL2 | GPIO_AFRL_AFSEL3);
        GPIOA->AFR[0] |= (7 << GPIO_AFRL_AFSEL2_Pos) | (7 << GPIO_AFRL_AFSEL3_Pos);
        
        // Configure USART2
        USART2->BRR = 0x0683;  // 9600 baud @ 16MHz
        USART2->CR1 = USART_CR1_TE | USART_CR1_RE | USART_CR1_UE | USART_CR1_RXNEIE;
        
        // Enable interrupt
        NVIC_EnableIRQ(USART2_IRQn);
        NVIC_SetPriority(USART2_IRQn, 0);
    }
    
    uint8_t receiveByte() {
        while (!(USART2->ISR & USART_ISR_RXNE));
        return static_cast<uint8_t>(USART2->RDR);
    }
    
    void processPacket(const uint8_t* data, uint8_t length) {
        // Process received data
        // Example: Control LEDs based on command
        switch (data[0]) {  // command byte
            case 0x01:
                // Process command 1
                GPIOA->ODR ^= GPIO_ODR_OD5;  // Toggle LED
                break;
            case 0x02:
                // Process command 2
                // Handle other commands
                break;
            default:
                // Unknown command
                break;
        }
    }
    
    void handleInterrupt() {
        if (USART2->ISR & USART_ISR_RXNE) {
            uint8_t received_byte = static_cast<uint8_t>(USART2->RDR);
            
            // Simple state machine for packet reception
            static enum {WAIT_HEADER1, WAIT_HEADER2, RECEIVE_DATA} state = WAIT_HEADER1;
            static uint8_t expected_length = 0;
            static uint8_t bytes_received = 0;
            static uint8_t packet_data[20];
            
            switch (state) {
                case WAIT_HEADER1:
                    if (received_byte == HEADER_BYTE1) {
                        state = WAIT_HEADER2;
                    }
                    break;
                    
                case WAIT_HEADER2:
                    if (received_byte == HEADER_BYTE2) {
                        state = RECEIVE_DATA;
                        bytes_received = 0;
                    } else {
                        state = WAIT_HEADER1;
                    }
                    break;
                    
                case RECEIVE_DATA:
                    if (bytes_received == 0) {
                        // First byte after header is command
                        packet_data[bytes_received++] = received_byte;
                    } else if (bytes_received == 1) {
                        // Second byte is length
                        expected_length = received_byte;
                        packet_data[bytes_received++] = received_byte;
                    } else if (bytes_received < expected_length + 2) {
                        // Data bytes
                        packet_data[bytes_received++] = received_byte;
                    } else {
                        // Checksum byte - validate and process
                        uint8_t calculated_checksum = 0;
                        for (int i = 0; i < expected_length + 2; i++) {
                            calculated_checksum ^= packet_data[i];
                        }
                        
                        if (calculated_checksum == received_byte) {
                            // Valid packet received
                            processPacket(packet_data, expected_length);
                        }
                        
                        // Reset for next packet
                        state = WAIT_HEADER1;
                    }
                    break;
            }
        }
    }
    
    void sendResponse(uint8_t command, const uint8_t* data, uint8_t length) {
        uint8_t checksum = command ^ length;
        
        // Send header
        while (!(USART2->ISR & USART_ISR_TXE));
        USART2->TDR = HEADER_BYTE1;
        
        while (!(USART2->ISR & USART_ISR_TXE));
        USART2->TDR = HEADER_BYTE2;
        
        // Send command and length
        while (!(USART2->ISR & USART_ISR_TXE));
        USART2->TDR = command;
        
        while (!(USART2->ISR & USART_ISR_TXE));
        USART2->TDR = length;
        
        // Send data
        for (int i = 0; i < length; i++) {
            checksum ^= data[i];
            while (!(USART2->ISR & USART_ISR_TXE));
            USART2->TDR = data[i];
        }
        
        // Send checksum
        while (!(USART2->ISR & USART_ISR_TXE));
        USART2->TDR = checksum;
    }
};

// Global instance
UARTReceiver uart_receiver;

// Interrupt handler
extern "C" void USART2_IRQHandler(void) {
    uart_receiver.handleInterrupt();
}

int main() {
    // System initialization
    SystemInit();
    
    // Initialize UART receiver
    uart_receiver.init();
    
    // Configure LED for visual feedback
    RCC->AHB1ENR |= RCC_AHB1ENR_GPIODEN;
    GPIOD->MODER |= GPIO_MODER_MODER12_0;  // PD12 as output
    
    while (1) {
        // Main loop can handle other tasks
        __WFI();  // Wait for interrupt
    }
}
