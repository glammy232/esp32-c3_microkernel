#include "user/uart.h"
#include "kernel/types.h"

void
say(const char *s)
{
    const char *test = "OK";
    size_t cnt = 0;
    while (1) {
        uart_print(test);
        cnt++;
    }
    uart_putchar((char)cnt);
}
