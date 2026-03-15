/* getpid.c - getpid */

#include <conf.h>
#include <kernel.h>
#include <proc.h>
#include <profiler.h>

/*------------------------------------------------------------------------
 * getpid  --  get the process id of currently executing process
 *------------------------------------------------------------------------
 */
unsigned long ctr1000;

SYSCALL getpid()
{
	unsigned long start_time;
	if(track) {
		counts[currpid][2]++;
		start_time = ctr1000;
	}

	if(track) {
		time_taken[currpid][2] += (ctr1000 - start_time);
	}

	return(currpid);
}
