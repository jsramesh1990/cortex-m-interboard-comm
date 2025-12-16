// spi_master.c
#include "stm32f4xx.h"

void SPI_Init_Master(void) {
    // Enable GPIO and SPI clocks
    RCC->AHB1ENR |= RCC_AHB1ENR_GPIOAEN;
    RCC->APB2ENR |= RCC_APB2ENR_SPI1EN;
    
    // Configure PA5, PA6, PA7 for SPI1
    GPIOA->MODER |= GPIO_MODER_MODER5_1 |  // SCK
                    GPIO_MODER_MODER6_1 |  // MISO
                    GPIO_MODER_MODER7_1;   // MOSI
    GPIOA->AFR[0] |= (5 << GPIO_AFRL_AFSEL5_Pos) |
                     (5 << GPIO_AFRL_AFSEL6_Pos) |
                     (5 << GPIO_AFRL_AFSEL7_Pos);
    
    // Configure SPI1 as Master
    SPI1->CR1 = SPI_CR1_MSTR |        // Master mode
                SPI_CR1_BR_0 |         // Baud rate control
                SPI_CR1_SSM |          // Software slave management
                SPI_CR1_SSI |          // Internal slave select
                SPI_CR1_CPOL |         // Clock polarity
                SPI_CR1_CPHA;          // Clock phase
    SPI1->CR1 |= SPI_CR1_SPE;         // Enable SPI
}

uint8_t SPI_Transfer(uint8_t data) {
    SPI1->DR = data;
    while (!(SPI1->SR & SPI_SR_RXNE));
    return SPI1->DR;
}
