// spi_slave.cpp
#include "stm32f4xx.h"

class SPISlave {
private:
    uint8_t rx_buffer[32];
    uint8_t tx_buffer[32];
    
public:
    void init() {
        RCC->AHB1ENR |= RCC_AHB1ENR_GPIOAEN;
        RCC->APB2ENR |= RCC_APB2ENR_SPI1EN;
        
        // Configure SPI pins
        GPIOA->MODER |= GPIO_MODER_MODER5_1 |
                        GPIO_MODER_MODER6_1 |
                        GPIO_MODER_MODER7_1;
        GPIOA->AFR[0] |= (5 << GPIO_AFRL_AFSEL5_Pos) |
                         (5 << GPIO_AFRL_AFSEL6_Pos) |
                         (5 << GPIO_AFRL_AFSEL7_Pos);
        
        // Configure as slave
        SPI1->CR1 = SPI_CR1_SSM | SPI_CR1_SSI;
        SPI1->CR2 = SPI_CR2_RXNEIE;  // Enable RX interrupt
        
        SPI1->CR1 |= SPI_CR1_SPE;
        
        NVIC_EnableIRQ(SPI1_IRQn);
    }
    
    void handleInterrupt() {
        if (SPI1->SR & SPI_SR_RXNE) {
            uint8_t data = SPI1->DR;
            // Process received data
            processData(data);
        }
    }
    
    void processData(uint8_t data) {
        // Process data and prepare response
        uint8_t response = data + 1;  // Simple echo with increment
        SPI1->DR = response;
    }
};
