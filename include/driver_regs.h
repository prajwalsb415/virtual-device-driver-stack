#ifndef DRIVER_REGS_H
#define DRIVER_REGS_H
#include <stdint.h>
#include <stddef.h>

#define UART_CR1_UE_BIT    (1U << 0)
#define UART_CR1_TE_BIT    (1U << 1)
#define UART_CR1_RE_BIT    (1U << 2)
#define UART_CR1_RXNEIE    (1U << 3)

#define UART_SR_TXE_BIT    (1U << 7)
#define UART_SR_RXNE_BIT   (1U << 5)
#define UART_SR_ORE_BIT    (1U << 3)

typedef struct {
    volatile uint32_t CR1;
    volatile uint32_t SR;
    volatile uint32_t DR;
    volatile uint32_t BRR;
} Virtual_UART_t;

extern Virtual_UART_t HW_UART;

void UART_Init(uint32_t baud_rate);
void UART_Simulate_Hardware_Byte_Rx(uint8_t byte);
void UART_ISR_Handler(void);
int  UART_Read_Byte(uint8_t *byte);
void UART_Write_Byte(uint8_t byte);
#endif
