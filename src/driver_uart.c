#include "driver_regs.h"
#include "ring_buffer.h"
#include <stdio.h>

Virtual_UART_t HW_UART;
static RingBuffer_t rx_fifo;

void UART_Init(uint32_t baud_rate) {
    RingBuffer_Init(&rx_fifo);
    HW_UART.BRR = baud_rate;
    HW_UART.SR  = UART_SR_TXE_BIT;
    HW_UART.CR1 = UART_CR1_UE_BIT | UART_CR1_TE_BIT | UART_CR1_RE_BIT | UART_CR1_RXNEIE;
}

void UART_Simulate_Hardware_Byte_Rx(uint8_t byte) {
    HW_UART.DR = byte;
    HW_UART.SR |= UART_SR_RXNE_BIT;
    UART_ISR_Handler();
}

void UART_ISR_Handler(void) {
    if (HW_UART.SR & UART_SR_RXNE_BIT) {
        uint8_t data = (uint8_t)(HW_UART.DR & 0xFF);
        if (!RingBuffer_Push(&rx_fifo, data)) {
            HW_UART.SR |= UART_SR_ORE_BIT;
        }
        HW_UART.SR &= ~UART_SR_RXNE_BIT;
    }
}

int UART_Read_Byte(uint8_t *byte) {
    return RingBuffer_Pop(&rx_fifo, byte) ? 0 : -1;
}

void UART_Write_Byte(uint8_t byte) {
    while (!(HW_UART.SR & UART_SR_TXE_BIT));
    HW_UART.DR = byte;
}
