/* resume.c - resume */

#include <conf.h>
#include <kernel.h>
#include <proc.h>
#include <stdio.h>

/*------------------------------------------------------------------------
 * resume  --  unsuspend a process, making it ready; return the priority
 *------------------------------------------------------------------------
 */

int track;
int counts[NPROC][27];
unsigned long time_taken[NPROC][27];
unsigned long ctr1000;
unsigned long start_time;

SYSCALL resume(int pid)
{
	if(track) {
		counts[currpid][9]++;
		start_time = ctr1000;
	}

	STATWORD ps;    
	struct	pentry	*pptr;		/* pointer to proc. tab. entry	*/
	int	prio;			/* priority to return		*/

	disable(ps);
	if (isbadpid(pid) || (pptr= &proctab[pid])->pstate!=PRSUSP) {
		restore(ps);
		if(track) {
			time_taken[currpid][9] += (ctr1000 - start_time);
		}
		return(SYSERR);
	}
	prio = pptr->pprio;
	ready(pid, RESCHYES);
	restore(ps);

	if(track) {
		time_taken[currpid][9] += (ctr1000 - start_time);
	}

	return(prio);
}
