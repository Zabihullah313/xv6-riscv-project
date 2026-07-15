#include "kernel/types.h"
#include "kernel/param.h"
#include "user/user.h"

#define HIGH_TICKETS   100
#define LOW_TICKETS     10

struct result {
  int pid;
  int tickets;
  int count;
};

static void
run_child(int tickets, int writefd)
{
  int pid = getpid();
  int start = uptime();
  int count = 0;

  if(settickets(pid, tickets) < 0){
    fprintf(2, "lotterytest: failed to set tickets for pid %d\n", pid);
    close(writefd);
    exit(1);
  }

  while(uptime() - start < 50){
    count++;
    if((count % 10000) == 0)
      uptime();
  }

  struct result r;
  r.pid = pid;
  r.tickets = tickets;
  r.count = count;

  write(writefd, &r, sizeof(r));
  close(writefd);
  exit(0);
}

int
main(void)
{
  int fd[2];

  if(pipe(fd) < 0){
    fprintf(2, "lotterytest: pipe failed\n");
    exit(1);
  }

  int p1 = fork();
  if(p1 < 0){
    fprintf(2, "lotterytest: fork failed\n");
    exit(1);
  }

  if(p1 == 0){
    close(fd[0]);
    run_child(HIGH_TICKETS, fd[1]);
  }

  int p2 = fork();
  if(p2 < 0){
    fprintf(2, "lotterytest: fork failed\n");
    exit(1);
  }

  if(p2 == 0){
    close(fd[0]);
    run_child(LOW_TICKETS, fd[1]);
  }

  // Parent
  close(fd[1]);

  wait(0);
  wait(0);

  struct result r;

  for(int i = 0; i < 2; i++){
    if(read(fd[0], &r, sizeof(r)) == sizeof(r)){
      printf("pid %d tickets %d count %d\n",
             r.pid,
             r.tickets,
             r.count);
    }
  }

  close(fd[0]);
  exit(0);
}
