#include "uart_ee627.h"
#include "tm4c123gh6pm.h"

void UART_setup(void)
{
    // 1. Enable clock for UART0 and GPIO Port A
    SYSCTL_RCGCUART_R |= (1U << 0);   // Enable UART0 clock
    SYSCTL_RCGCGPIO_R |= (1U << 0);   // Enable GPIOA clock
    while ((SYSCTL_PRGPIO_R & 0x01) == 0); // Wait until ready

    // 2. Configure PA0, PA1 for UART function
    GPIO_PORTA_AFSEL_R |= 0x03;       // Enable alt function on PA0, PA1
    GPIO_PORTA_PCTL_R &= ~0xFF;       // Clear PCTL for PA0, PA1
    GPIO_PORTA_PCTL_R |= 0x11;        // Set PA0, PA1 to UART0 (0x11)
    GPIO_PORTA_DEN_R |= 0x03;         // Enable digital function
    GPIO_PORTA_AMSEL_R &= ~0x03;      // Disable analog

    // 3. Disable UART0 before configuration
    UART0_CTL_R &= ~(1U << 0);

    // 4. Set Baud Rate = 9600 (assuming 16 MHz system clock)
    // BRD = 16,000,000 / (16 * 9600) = 104.1667
    // Integer part = 104, Fraction = 0.1667*64 + 0.5 = 11
    UART0_IBRD_R = 104;
    UART0_FBRD_R = 11;

    // 5. 8-bit, no parity, one stop bit, FIFO disabled
    UART0_LCRH_R = (0x3 << 5);        // 8-bit, no parity, 1 stop bit

    // 6. Select system clock as UART clock source (optional, default)
    UART0_CC_R = 0x0;

    // 7. Enable UART0, TX, RX
    UART0_CTL_R |= (1U << 0) | (1U << 8) | (1U << 9);
}

void UART_send(uint8_t data)
{
    // Wait until TX FIFO not full
    while ((UART0_FR_R & (1U << 5)) != 0);
    UART0_DR_R = data;
}
