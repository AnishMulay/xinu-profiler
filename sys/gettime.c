/* gettime.c - gettime */

#include <conf.h>
#include <kernel.h>
#include <date.h>
#include <proc.h>

extern int getutim(unsigned long *);

/*------------------------------------------------------------------------
 *  gettime  -  get local time in seconds past Jan 1, 1970
 *------------------------------------------------------------------------
 */

int track;
int counts[NPROC][27];
unsigned long time_taken[NPROC][27];
unsigned long ctr1000;

SYSCALL	gettime(long *timvar)
{
	unsigned long start_time;
    if(track) {
		counts[currpid][4]++;
		start_time = ctr1000;
	}
    /* long	now; */

	/* FIXME -- no getutim */
    if(track) {
		time_taken[currpid][4] += (ctr1000 - start_time);
	}

    return OK;
}
