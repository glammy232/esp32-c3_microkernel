#include "syscall.h"

#include <stdint.h>

#include "defs.h"
#include "proc.h"

/* FIX: cpu0 определён в scheduler.c, но для использования здесь
 * нужен extern (если он не объявлен в proc.h). */
extern struct cpu cpu0;

extern uint32_t sys_fork(void);
extern uint32_t sys_exec(void);
extern uint32_t sys_wait(void);
extern uint32_t sys_write(void);
extern uint32_t sys_brk(void);
extern uint32_t sys_sbrk(void);
extern uint32_t sys_mmap(void);
extern uint32_t sys_open(void);
extern uint32_t sys_close(void);
extern uint32_t sys_yield(void);
extern uint32_t sys_read(void);
extern uint32_t sys_getpid(void);
extern uint32_t sys_exit(void);
extern uint32_t sys_kill(void);

uint32_t
argraw(int n)
{
    /* FIX: раньше p была неинициализирована — UB */
    struct proc *p = cpu0.proc;

    if (p == 0) {
        return (uint32_t)-1;
    }

    switch (n) {
    case 0:
        return p->trapframe.a0;
    case 1:
        return p->trapframe.a1;
    case 2:
        return p->trapframe.a2;
    case 3:
        return p->trapframe.a3;
    case 4:
        return p->trapframe.a4;
    case 5:
        return p->trapframe.a5;
    }
    return (uint32_t)-1;
}

void
argint(int n, int *ip)
{
    *ip = (int)argraw(n);
}

void
argaddr(int n, uint32_t *ip)
{
    *ip = argraw(n);
}

static uint32_t (*syscalls[])(void) = {
    [SYS_fork] = sys_fork,   [SYS_exec] = sys_exec,
    [SYS_wait] = sys_wait,   [SYS_read] = sys_read,
    [SYS_write] = sys_write, [SYS_brk] = sys_brk,
    [SYS_sbrk] = sys_sbrk,   [SYS_mmap] = sys_mmap,
    [SYS_open] = sys_open,   [SYS_close] = sys_close,
    [SYS_yield] = sys_yield, [SYS_getpid] = sys_getpid,
    [SYS_exit] = sys_exit,   [SYS_kill] = sys_kill,
};

void
syscall(void)
{
    /* FIX: раньше p была неинициализирована — UB */
    struct proc *p = cpu0.proc;
    if (p == 0) {
        return;
    }

    int num = (int)p->trapframe.a7;
    if (num > 0 && num < (int)NOE(syscalls) && syscalls[num]) {
        p->trapframe.a0 = syscalls[num]();
    } else {
        /* unknown syscall */
    }
}
