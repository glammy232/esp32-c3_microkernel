#include "kernel/types.h"

/* Заглушки для системных вызовов.
 * Реальные реализации добавь по мере разработки. */

uint32_t
sys_fork(void)
{
    return (uint32_t)-1;
}
uint32_t
sys_exec(void)
{
    return (uint32_t)-1;
}
uint32_t
sys_wait(void)
{
    return (uint32_t)-1;
}
uint32_t
sys_read(void)
{
    return (uint32_t)-1;
}
uint32_t
sys_write(void)
{
    return (uint32_t)-1;
}
uint32_t
sys_brk(void)
{
    return (uint32_t)-1;
}
uint32_t
sys_sbrk(void)
{
    return (uint32_t)-1;
}
uint32_t
sys_mmap(void)
{
    return (uint32_t)-1;
}
uint32_t
sys_open(void)
{
    return (uint32_t)-1;
}
uint32_t
sys_close(void)
{
    return (uint32_t)-1;
}
uint32_t
sys_yield(void)
{
    return 0;
}
uint32_t
sys_getpid(void)
{
    return 0;
}
uint32_t
sys_exit(void)
{
    return 0;
}
uint32_t
sys_kill(void)
{
    return (uint32_t)-1;
}
