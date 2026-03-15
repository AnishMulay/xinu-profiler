#include <conf.h>
#include <kernel.h>
#include <proc.h>
#include <stdio.h>

static unsigned long	*esp;

void printprocstks(int priority)
{
    int i;
    for (i = 0; i < NPROC; i++) {
        if (proctab[i].pprio > priority) {
            unsigned long *sp;

            /* Read the live stack pointer for the currently executing task. */
            if (i == currpid) {
                asm("movl %esp,esp");
                sp = esp;
            } else {
                sp = (unsigned long *)proctab[i].pesp;
            }

            kprintf("Process %s (pid=%d)\n", proctab[i].pname, i);
            kprintf("\tpriority: %d\n", proctab[i].pprio);
            kprintf("\tstack base: 0x%08x\n", proctab[i].pbase);
            kprintf("\tstack size: %lu\n", proctab[i].pstklen);
            kprintf("\tstack limit: 0x%08x\n", proctab[i].plimit);
            kprintf("\tstack pointer: 0x%08x\n\n", sp);
        }
    }
}
