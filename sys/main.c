/* test.c - main */

#include <conf.h>
#include <kernel.h>
#include <proc.h>
#include <stdio.h>
#include <lab0.h>

int prX;
void halt();

/*------------------------------------------------------------------------
*  main  --  user main program
*------------------------------------------------------------------------
*/
prch(c)
char c;
{
    int i;
    sleep(5);   
}

void printprocstks(int priority);

int main()
{
    kprintf("Task 3 (printsyscallsummary)\n");
    int i;
    int prx[10];
    for(i=0; i<10; i++) {
        resume(prx[i] = create(prch, 2000, 20+i, "prox x", 1, 'A'));
    }
    printprocstks(25);
    // syscallsummary_start();        
    // resume(prX = create(prch,2000,20,"proc X",1,'A'));
    // sleep(10);
    // syscallsummary_stop();
    // printsyscallsummary();
    return 0;
}