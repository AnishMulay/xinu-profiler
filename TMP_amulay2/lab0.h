extern char* syscalls[27];

extern int track;
extern int counts[NPROC][27];
extern unsigned long time_taken[NPROC][27];

void syscallsummary_start();
void syscallsummary_stop();
void printsyscallsummary();