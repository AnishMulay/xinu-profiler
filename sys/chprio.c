/* chprio.c - chprio */

#include <conf.h>
#include <kernel.h>
#include <proc.h>
#include <q.h>
#include <stdio.h>

/*------------------------------------------------------------------------
 * chprio  --  change the scheduling priority of a process
 *------------------------------------------------------------------------
 */

int track;
int counts[NPROC][27];
unsigned long time_taken[NPROC][27];
unsigned long ctr1000;
unsigned long start_time;

SYSCALL chprio(int pid, int newprio)
{
	if(track) {
		counts[currpid][1]++;
		start_time = ctr1000;
	}

	STATWORD ps;    
	struct	pentry	*pptr;

	disable(ps);
	if (isbadpid(pid) || newprio<=0 ||
	    (pptr = &proctab[pid])->pstate == PRFREE) {
		restore(ps);
		if(track) {
			time_taken[currpid][1] += (ctr1000 - start_time);
		}
		return(SYSERR);
	}
	pptr->pprio = newprio;
	restore(ps);

	if(track) {
		time_taken[currpid][1] += (ctr1000 - start_time);
	}

	return(newprio);
}
