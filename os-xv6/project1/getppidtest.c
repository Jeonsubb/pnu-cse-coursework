#include "types.h"
#include "stat.h"
#include "user.h"

int main() {
  int pid = fork();
  if (pid == 0) {
    // child
    printf(1,"[Child] My PID: %d, My parent`s PID: %d\n", getpid(), getppid());
  } else {
    // parent
    wait();
    printf(1,"[Parent] My PID: %d, My parent`s PID: %d\n", getpid(), getppid());
  }
  exit();
}

