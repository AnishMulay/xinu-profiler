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

int track;
int counts[NPROC][27];
unsigned long time_taken[NPROC][27];
unsigned long ctr1000;
unsigned long start_time;

SYSCALL	sleep(int n)
{
	if(track) {
		counts[currpid][18]++;
		start_time = ctr1000;
	}

	STATWORD ps;    
	if (n<0 || clkruns==0)
		if(track) {
			time_taken[currpid][18] += (ctr1000 - start_time);
		}
		return(SYSERR);
	if (n == 0) {
	        disable(ps);
		resched();
		restore(ps);
		if(track) {
			time_taken[currpid][18] += (ctr1000 - start_time);
		}
		return(OK);
	}
	while (n >= 1000) {
		sleep10(10000);
		n -= 1000;
	}
	if (n > 0)
		sleep10(10*n);

	if(track) {
		time_taken[currpid][18] += (ctr1000 - start_time);
	}

	return(OK);
}
