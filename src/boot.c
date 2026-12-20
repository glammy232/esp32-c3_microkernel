#include "kernel/types.h"
#include "kernel/trap.h"
#include "kernel/timer.h"
#include "kernel/scheduler.h"
#include "kernel/proc.h"

/* FIX: драйверы нужно явно инициализировать */
#include "user/uart.h"
#include "user/blink.h"

extern uint32_t __bss_start[]; /* NOLINT */
extern uint32_t __bss_end[];   /* NOLINT */

struct trapframe boot_trapframe;

int
mmain(void)
{
    asm volatile("csrw mie, zero");

    /* clean bss section */
    uintptr_t end_addr = (uintptr_t)__bss_end;
    for (uint32_t *dest = (uint32_t *)__bss_start; (uintptr_t)dest < end_addr;
         dest++) {
        *dest = 0;
    }

    asm volatile("csrw mscratch, %0" : : "r"(&boot_trapframe));

    /* FIX: инициализация драйверов до запуска планировщика */
    init_uart();
    init_blink();

    preinit_scheduler();
    init_trap_handling();
    init_extsystimer();
    init_scheduler();

    while (1)
        ;
}
