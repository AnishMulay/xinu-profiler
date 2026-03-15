/* profiler.h - syscall tracing and stack inspection interfaces */

#ifndef _PROFILER_H_
#define _PROFILER_H_

#include <proc.h>

#define NSYSCALLS 27

extern const char *syscalls[NSYSCALLS];

extern int track;
extern int counts[NPROC][NSYSCALLS];
extern unsigned long time_taken[NPROC][NSYSCALLS];

void syscallsummary_start(void);
void syscallsummary_stop(void);
void printsyscallsummary(void);

#endif
