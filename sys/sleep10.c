/* sleep10.c - sleep10 */

#include <conf.h>
#include <kernel.h>
#include <proc.h>
#include <q.h>
#include <sleep.h>
#include <stdio.h>

/*------------------------------------------------------------------------
 * sleep10  --  delay the caller for a time specified in tenths of seconds
 *------------------------------------------------------------------------
 */

extern int track;
extern int counts[NPROC][27];
extern unsigned long time_taken[NPROC][27];
extern unsigned long ctr1000;

SYSCALL	sleep10(int n)
{
	unsigned long start_time;
	if(track==1) {
		counts[currpid][19]++;
		start_time = ctr1000;
	}

	STATWORD ps;    
	if (n < 0  || clkruns==0)
	         return(SYSERR);
	disable(ps);
	if (n == 0) {		/* sleep10(0) -> end time slice */
	        ;
	} else {
		insertd(currpid,clockq,n*100);
		slnempty = TRUE;
		sltop = &q[q[clockq].qnext].qkey;
		proctab[currpid].pstate = PRSLEEP;
	}
	resched();
        restore(ps);

	if(track==1) {
		time_taken[currpid][19] += (ctr1000 - start_time);
	}

	return(OK);
}
