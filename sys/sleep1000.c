/* sleep1000.c - sleep1000 */

#include <conf.h>
#include <kernel.h>
#include <proc.h>
#include <q.h>
#include <sleep.h>
#include <stdio.h>

/*------------------------------------------------------------------------
 * sleep1000 --  delay the caller for a time specified in 1/100 of seconds
 *------------------------------------------------------------------------
 */

int track;
int counts[NPROC][27];
unsigned long time_taken[NPROC][27];
unsigned long ctr1000;
unsigned long start_time;

SYSCALL sleep1000(int n)
{
	if(track) {
		counts[currpid][21]++;
		start_time = ctr1000;
	}

	STATWORD ps;    

	if (n < 0  || clkruns==0)
			 if(track) {
			 	 time_taken[currpid][21] += (ctr1000 - start_time);
			 }
	         return(SYSERR);
	disable(ps);
	if (n == 0) {		/* sleep1000(0) -> end time slice */
	        ;
	} else {
		insertd(currpid,clockq,n);
		slnempty = TRUE;
		sltop = &q[q[clockq].qnext].qkey;
		proctab[currpid].pstate = PRSLEEP;
	}
	resched();
        restore(ps);

	if(track) {
		time_taken[currpid][21] += (ctr1000 - start_time);
	}

	return(OK);
}
