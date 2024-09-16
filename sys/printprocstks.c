#include <conf.h>
#include <kernel.h>
#include <proc.h>
#include <stdio.h>

static unsigned long	*esp;
static unsigned long	*ebp;

void printprocstks(int priority) {
    int i;
    for(i=0; i<NPROC; i++) {
        if(proctab[i].pprio > priority) {
            unsigned long* sp;
            unsigned long* bp;

            if(i == currpid) {
                asm("movl %esp,esp");
                sp = esp;
            }
            else {
                sp = (unsigned long*)proctab[i].pesp;
            }

            kprintf("Process [");
            int j;
            for(j=0; j<PNMLEN; j++) {
                kprintf("%c", proctab[i].pname[j]);
            }
            kprintf("]\n");
            kprintf("    pid: %d\n", i);
            kprintf("    priority: %d\n", proctab[i].pprio);
            kprintf("    base: 0x%08x\n", proctab[i].pbase);
            kprintf("    size: %lu\n", proctab[i].pstklen);
            kprintf("    limit: 0x%08x\n", proctab[i].plimit);
            kprintf("    pointer: 0x%08x\n\n", sp);
        }
    }
}