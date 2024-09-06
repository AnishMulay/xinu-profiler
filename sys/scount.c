/* scount.c - scount */

#include <conf.h>
#include <kernel.h>
#include <sem.h>
#include <proc.h>
/*------------------------------------------------------------------------
 *  scount  --  return a semaphore count
 *------------------------------------------------------------------------
 */

int track;
int counts[NPROC][27];
unsigned long time_taken[NPROC][27];
unsigned long ctr1000;
unsigned long start_time;

SYSCALL scount(int sem)
{
	if(track) {
		counts[currpid][10]++;
		start_time = ctr1000;
	}
extern	struct	sentry	semaph[];

	if (isbadsem(sem) || semaph[sem].sstate==SFREE)
		if(track) {
			time_taken[currpid][10] += (ctr1000 - start_time);
		}
		return(SYSERR);

	if(track) {
		time_taken[currpid][10] += (ctr1000 - start_time);
	}

	return(semaph[sem].semcnt);
}
