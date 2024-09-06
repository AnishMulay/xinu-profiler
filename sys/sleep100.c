/* sleep100.c - sleep100 */

#include <conf.h>
#include <kernel.h>
#include <proc.h>
#include <q.h>
#include <sleep.h>
#include <stdio.h>

/*------------------------------------------------------------------------
 * sleep100  --  delay the caller for a time specified in 1/100 of seconds
 *------------------------------------------------------------------------
 */

int track;
int counts[NPROC][27];
unsigned long time_taken[NPROC][27];
unsigned long ctr1000;
unsigned long start_time;

SYSCALL sleep100(int n)
{
	if(track) {
		counts[currpid][20]++;
		start_time = ctr1000;
	}
	
	STATWORD ps;    

	if (n < 0  || clkruns==0)
			 if(track) {
				 time_taken[currpid][20] += (ctr1000 - start_time);
			 }
	         return(SYSERR);
	disable(ps);
	if (n == 0) {		/* sleep100(0) -> end time slice */
	        ;
	} else {
		insertd(currpid,clockq,n*10);
		slnempty = TRUE;
		sltop = &q[q[clockq].qnext].qkey;
		proctab[currpid].pstate = PRSLEEP;
	}
	resched();
        restore(ps);

	if(track) {
		time_taken[currpid][20] += (ctr1000 - start_time);
	}

	return(OK);
}
