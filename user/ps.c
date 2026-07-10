#include "kernel/types.h"
#include "kernel/param.h"
#include "user/user.h"

static char *states[] = {
  "UNUSED",
  "USED",
  "SLEEPING",
  "RUNNABLE",
  "RUNNING",
  "ZOMBIE"
};

int
main(void)
{
  struct pinfo info[NPROC];

  if(getpinfo(info) < 0){
    printf("ps: getpinfo failed\n");
    exit(1);
  }

  printf("PID\tSTATE\t\tPRIORITY\tTICKETS\n");

  for(int i = 0; i < NPROC; i++){
    if(info[i].pid == 0)
      continue;

    char *state = "UNKNOWN";

    if(info[i].state >= 0 && info[i].state < 6)
      state = states[info[i].state];

    printf("%d\t%s\t%d\t\t%d\n",
           info[i].pid,
           state,
           info[i].priority,
           info[i].tickets);
  }

  exit(0);
}
