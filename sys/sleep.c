/* sleep.c - sleep */

#include <conf.h>
#include <kernel.h>
#include <proc.h>
#include <q.h>
#include <sleep.h>
#include <stdio.h>

/*------------------------------------------------------------------------
 * sleep  --  delay the calling process n seconds
 *------------------------------------------------------------------------
 */

extern int track;
extern int counts[NPROC][27];
extern unsigned long time_taken[NPROC][27];
extern unsigned long ctr1000;

SYSCALL	sleep(int n)
{
	unsigned long start_time;
	if(track==1) {
		counts[currpid][18]++;
		start_time = ctr1000;
	}

	STATWORD ps;    
	if (n<0 || clkruns==0)
		return(SYSERR);
	if (n == 0) {
	        disable(ps);
		resched();
		restore(ps);
		return(OK);
	}
	while (n >= 1000) {
		sleep10(10000);
		n -= 1000;
	}
	if (n > 0)
		sleep10(10*n);

	if(track==1) {
		time_taken[currpid][18] += (ctr1000 - start_time);
	}

	return(OK);
}
