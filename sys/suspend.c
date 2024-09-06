/* suspend.c - suspend */

#include <conf.h>
#include <kernel.h>
#include <proc.h>
#include <q.h>
#include <stdio.h>

/*------------------------------------------------------------------------
 *  suspend  --  suspend a process, placing it in hibernation
 *------------------------------------------------------------------------
 */

int track;
int counts[NPROC][27];
unsigned long time_taken[NPROC][27];
unsigned long ctr1000;
unsigned long start_time;

SYSCALL	suspend(int pid)
{
	if(track) {
		counts[currpid][24]++;
		start_time = ctr1000;
	}

	STATWORD ps;    
	struct	pentry	*pptr;		/* pointer to proc. tab. entry	*/
	int	prio;			/* priority returned		*/

	disable(ps);
	if (isbadpid(pid) || pid==NULLPROC ||
	 ((pptr= &proctab[pid])->pstate!=PRCURR && pptr->pstate!=PRREADY)) {
		restore(ps);
		if(track) {
			time_taken[currpid][24] += (ctr1000 - start_time);
		}
		return(SYSERR);
	}
	if (pptr->pstate == PRREADY) {
		pptr->pstate = PRSUSP;
		dequeue(pid);
	}
	else {
		pptr->pstate = PRSUSP;
		resched();
	}
	prio = pptr->pprio;
	restore(ps);

	if(track) {
		time_taken[currpid][24] += (ctr1000 - start_time);
	}

	return(prio);
}
