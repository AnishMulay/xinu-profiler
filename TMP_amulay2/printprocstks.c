#include <conf.h>
#include <kernel.h>
#include <proc.h>
#include <stdio.h>

static unsigned long	*esp;

void printprocstks(int priority) {
    int i;
    for(i=0; i<NPROC; i++) {
        if(proctab[i].pprio > priority) {
            unsigned long* sp;

            if(i == currpid) {
                asm("movl %esp,esp");
                sp = esp;
            }
            else {
                sp = (unsigned long*)proctab[i].pesp;
            }

            kprintf("Process [%s]\n", proctab[i].pname);
            kprintf("\tpid: %d\n", i);
            kprintf("\tpriority: %d\n", proctab[i].pprio);
            kprintf("\tbase: 0x%08x\n", proctab[i].pbase);
            kprintf("\tsize: %lu\n", proctab[i].pstklen);
            kprintf("\tlimit: 0x%08x\n", proctab[i].plimit);
            kprintf("\tpointer: 0x%08x\n\n", sp);
        }
    }
}