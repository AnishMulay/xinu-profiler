#include <conf.h>
#include <kernel.h>
#include <proc.h>
#include <stdio.h>

int prX[10];
void halt();

/*------------------------------------------------------------------------
*  main  --  user main program
*------------------------------------------------------------------------
*/
prch(c)
char c;
{
    int i;
    sleep(2);	
}
int main()
{
    int i;

    kprintf("Task 3 (printsyscallsummary)\n");
    syscallsummary_start();
    for(i=0; i<11;i++)
    {
        resume(prX[i] = create(prch,2000,20+i,"proc X",1,'A'));
    }        
    sleep(10);
    syscallsummary_stop();
    printprocstks(25);
    printsyscallsummary();
    return 0;
}