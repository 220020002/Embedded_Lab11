#include "uart_ee627.h"
#include <stdint.h>

int main(void)
{
    UART_setup();

    while (1)
    {
        UART_send(0x55);   // Send 0x55 pattern
        volatile int i;
        for (i = 0; i < 1000000; i++); // Simple delay

        UART_send(0xAA);   // Send 0xAA pattern
        for (i = 0; i < 1000000; i++); // Simple delay
    }
}
