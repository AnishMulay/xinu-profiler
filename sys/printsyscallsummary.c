#include <conf.h>
#include <kernel.h>
#include <proc.h>
#include <stdio.h>
#include <profiler.h>

const char *syscalls[NSYSCALLS] = {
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
int counts[NPROC][NSYSCALLS];
unsigned long time_taken[NPROC][NSYSCALLS];

void syscallsummary_start(void)
{
    int i, j;
    for (i = 0; i < NPROC; i++) {
        for (j = 0; j < NSYSCALLS; j++) {
            counts[i][j] = 0;
            time_taken[i][j] = 0;
        }
    }
    track = 1;
}

void syscallsummary_stop(void)
{
    track = 0;
}

void printsyscallsummary(void)
{
    int i, j;
    kprintf("\nSystem call profile\n");
    for (i = 0; i < NPROC; i++) {
        int empty = NSYSCALLS;
        for (j = 0; j < NSYSCALLS; j++) {
            if (counts[i][j] != 0) {
                empty--;
            }
        }
        if (empty == NSYSCALLS) {
            continue;
        } else {
            kprintf("Process %s (pid=%d)\n", proctab[i].pname, i);
            for (j = 0; j < NSYSCALLS; j++) {
                if (counts[i][j] != 0) {
                    kprintf("\t%-10s calls=%d avg=%lu ms\n",
                        syscalls[j],
                        counts[i][j],
                        time_taken[i][j] / counts[i][j]);
                }
            }
            kprintf("\n");
        }
    }
}
