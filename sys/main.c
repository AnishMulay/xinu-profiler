#include <conf.h>
#include <kernel.h>
#include <proc.h>
#include <stdio.h>
#include <profiler.h>

int prX[10];

/*------------------------------------------------------------------------
*  main  --  profiler demonstration entry point
*------------------------------------------------------------------------
*/
prch(c)
char c;
{
    sleep(2);	
}
int main()
{
    int i;

    kprintf("Kernel profiler demo\n");
    syscallsummary_start();
    for(i=0; i<10;i++)
    {
        resume(prX[i] = create(prch,2000,20+i,"proc X",1,'A'));
    }        
    sleep(10);
    syscallsummary_stop();
    printprocstks(25);
    printsyscallsummary();
    return 0;
}
