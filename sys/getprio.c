/* getprio.c - getprio */

#include <conf.h>
#include <kernel.h>
#include <proc.h>
#include <stdio.h>

/*------------------------------------------------------------------------
 * getprio -- return the scheduling priority of a given process
 *------------------------------------------------------------------------
 */

int track;
int counts[NPROC][27];
unsigned long time_taken[NPROC][27];
unsigned long ctr1000;
unsigned long start_time;

SYSCALL getprio(int pid)
{
	if(track) {
		counts[currpid][3]++;
		start_time = ctr1000;
	}

	STATWORD ps;    
	struct	pentry	*pptr;

	disable(ps);
	if (isbadpid(pid) || (pptr = &proctab[pid])->pstate == PRFREE) {
		restore(ps);
		if(track) {
			time_taken[currpid][3] += (ctr1000 - start_time);
		}
		return(SYSERR);
	}
	restore(ps);

	if(track) {
		time_taken[currpid][3] += (ctr1000 - start_time);
	}

	return(pptr->pprio);
}
