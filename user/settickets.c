#include "kernel/types.h"
#include "kernel/param.h"
#include "user/user.h"

int
main(int argc, char *argv[])
{
  if(argc != 3){
    fprintf(2, "usage: settickets pid tickets\n");
    exit(1);
  }

  int pid = atoi(argv[1]);
  int tickets = atoi(argv[2]);

  if(tickets < 1){
    fprintf(2, "settickets: tickets must be at least 1\n");
    exit(1);
  }

  if(settickets(pid, tickets) < 0){
    fprintf(2, "settickets: failed to change tickets for pid %d\n", pid);
    exit(1);
  }

  exit(0);
}
