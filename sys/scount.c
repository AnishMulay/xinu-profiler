/* scount.c - scount */

#include <conf.h>
#include <kernel.h>
#include <sem.h>
#include <proc.h>
#include <profiler.h>
/*------------------------------------------------------------------------
 *  scount  --  return a semaphore count
 *------------------------------------------------------------------------
 */
unsigned long ctr1000;

SYSCALL scount(int sem)
{
	unsigned long start_time;
	if(track) {
		counts[currpid][10]++;
		start_time = ctr1000;
	}
extern	struct	sentry	semaph[];

	if (isbadsem(sem) || semaph[sem].sstate==SFREE)
		return(SYSERR);

	if(track) {
		time_taken[currpid][10] += (ctr1000 - start_time);
	}

	return(semaph[sem].semcnt);
}
