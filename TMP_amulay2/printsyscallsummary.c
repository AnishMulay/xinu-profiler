#include <conf.h>
#include <kernel.h>
#include <proc.h>
#include <stdio.h>
#include <lab0.h>

extern char* syscalls[27] = {
    "freemem",
    "chprio",
    "getpid",
    "getprio",
    "gettime",
    "kill",
    "receive",
    "recvclr",
    "recvtim",
    "resume",
    "scount",
    "sdelete",
    "send",
    "setdev",
    "setnok",
    "screate",
    "signal",
    "signaln",
    "sleep",
    "sleep10",
    "sleep100",
    "sleep1000",
    "sreset",
    "stacktrace",
    "suspend",
    "unsleep",
    "wait"
};

int track = 0;
int counts[NPROC][27];
unsigned long time_taken[NPROC][27];

void syscallsummary_start() {
    int i, j;
    for(i=0; i<NPROC; i++) {
        for(j=0; j<27; j++) {
            counts[i][j] = 0;
            time_taken[i][j] = 0;
        }
    }
    track = 1;
}

void syscallsummary_stop() {
    track = 0;
}

void printsyscallsummary() {
    int i, j;
    kprintf("\nvoid printsyscallsummary()\n");
    for(i=0; i<NPROC; i++) {
        int empty = 27;
        for(j=0; j<27; j++) {
            if(counts[i][j] != 0) {
                empty--;
            }
        }
        if(empty == 27) {
            continue;
        }
        else {
            kprintf("Process [pid:%d] [%s]\n", i, proctab[i].pname);
            for(j=0; j<27; j++) {
                if(counts[i][j] != 0) {
                    kprintf("\tSyscall: sys_%s, count: %d, average execution time: %lu (ms)\n", syscalls[j], counts[i][j], (time_taken[i][j]/counts[i][j]));
                }
            }
            kprintf("\n");
        }
    }
}