#include "kernel/types.h"
#include "kernel/trap.h"
#include "kernel/timer.h"
#include "kernel/scheduler.h"
#include "kernel/proc.h"

/* Заголовки uart.h/blink.h могут не объявлять эти функции — форвардим */
void init_uart(void);
void init_blink(void);

extern uint32_t __bss_start[];
extern uint32_t __bss_end[];

struct trapframe boot_trapframe;

int
mmain(void)
{
    asm volatile("csrw mie, zero");

    uintptr_t end_addr = (uintptr_t)__bss_end;
    for (uint32_t *dest = (uint32_t *)__bss_start; (uintptr_t)dest < end_addr;
         dest++) {
        *dest = 0;
    }

    asm volatile("csrw mscratch, %0" : : "r"(&boot_trapframe));

    /* FIX: драйверы должны быть инициализированы до планировщика */
    init_uart();
    init_blink();

    preinit_scheduler();
    init_trap_handling();
    init_extsystimer();
    init_scheduler();

    while (1)
        ;
}
