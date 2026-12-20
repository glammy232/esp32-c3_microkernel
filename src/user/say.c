#include "user/uart.h"
#include "kernel/types.h"

void
say(const char *s)
{
    (void)s;
    while (1) {
        uart_print("OK");
    }
}
