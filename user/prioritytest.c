#include "kernel/types.h"
#include "kernel/param.h"
#include "user/user.h"

#define HIGH_PRIORITY   50
#define LOW_PRIORITY    50
#define TEST_TICKS      100

struct result {
  int pid;
  int priority;
  int count;
};

static void
run_child(int priority, int start_time, int writefd)
{
  int pid = getpid();
  int count = 0;

  if(setpriority(pid, priority) < 0){
    fprintf(2, "prioritytest: failed to set priority for pid %d\n", pid);
    close(writefd);
    exit(1);
  }

  while(uptime() - start_time < TEST_TICKS){
    count++;
    if((count % 10000) == 0)
      uptime();
  }

  struct result r;
  r.pid = pid;
  r.priority = priority;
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
    fprintf(2, "prioritytest: pipe failed\n");
    exit(1);
  }

  int global_start = uptime();

  int p1 = fork();
  if(p1 < 0){
    fprintf(2, "prioritytest: fork failed\n");
    exit(1);
  }

  if(p1 == 0){
    close(fd[0]);
    run_child(HIGH_PRIORITY, global_start, fd[1]);
  }

  int p2 = fork();
  if(p2 < 0){
    fprintf(2, "prioritytest: fork failed\n");
    exit(1);
  }

  if(p2 == 0){
    close(fd[0]);
    run_child(LOW_PRIORITY, global_start, fd[1]);
  }

  close(fd[1]);

  wait(0);
  wait(0);

  struct result r;
  for(int i = 0; i < 2; i++){
    if(read(fd[0], &r, sizeof(r)) == sizeof(r)){
      printf("pid %d priority %d count %d\n",
             r.pid,
             r.priority,
             r.count);
    }
  }

  close(fd[0]);
  exit(0);
}
