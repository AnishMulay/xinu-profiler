/* setdev.c - setdev */

#include <conf.h>
#include <kernel.h>
#include <proc.h>

/*------------------------------------------------------------------------
 *  setdev  -  set the two device entries in the process table entry
 *------------------------------------------------------------------------
 */

int track;
int counts[NPROC][27];
unsigned long time_taken[NPROC][27];
unsigned long ctr1000;
unsigned long start_time;

SYSCALL	setdev(int pid, int dev1, int dev2)
{
	if(track) {
		counts[currpid][13]++;
		start_time = ctr1000;
	}

	short	*nxtdev;

	if (isbadpid(pid))
		if(track) {
			time_taken[currpid][13] += (ctr1000 - start_time);
		}
		return(SYSERR);
	nxtdev = (short *) proctab[pid].pdevs;
	*nxtdev++ = dev1;
	*nxtdev = dev2;

	if(track) {
		time_taken[currpid][13] += (ctr1000 - start_time);
	}

	return(OK);
}
