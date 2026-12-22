#include "types.h"
#include "x86.h"
#include "defs.h"
#include "date.h"
#include "param.h"
#include "memlayout.h"
#include "mmu.h"
#include "proc.h"

int
sys_fork(void)
{
  return fork();
}

int
sys_exit(void)
{
  exit();
  return 0;  // not reached
}

int
sys_wait(void)
{
  return wait();
}

int
sys_kill(void)
{
  int pid;

  if(argint(0, &pid) < 0)
    return -1;
  return kill(pid);
}

int
sys_getpid(void)
{
  return myproc()->pid;
}

int
sys_sbrk(void)
{
  int addr;
  int n;

  if(argint(0, &n) < 0)
    return -1;
  addr = myproc()->sz;
  if(growproc(n) < 0)
    return -1;
  return addr;
}

int
sys_sleep(void)
{
  int n;
  uint ticks0;

  if(argint(0, &n) < 0)
    return -1;
  acquire(&tickslock);
  ticks0 = ticks;
  while(ticks - ticks0 < n){
    if(myproc()->killed){
      release(&tickslock);
      return -1;
    }
    sleep(&ticks, &tickslock);
  }
  release(&tickslock);
  return 0;
}

// return how many clock tick interrupts have occurred
// since start.
int
sys_uptime(void)
{
  uint xticks;

  acquire(&tickslock);
  xticks = ticks;
  release(&tickslock);
  return xticks;
}

int
sys_yield(void)
{
  yield();
  return 0;
}

// 사용자에게 인자 받고 커널의  setnice 호출 
int sys_setnice(void) {
  int pid, nice;
  if (argint(0, &pid) < 0 || argint(1, &nice) < 0) 
	  // 이게 각 인자를 정수로 가져와서 각 변수에 저장하는 것
    return -1;	// 실패 반환
  return setnice(pid, nice); // setnice 호출
}

// 사용자에게 인자 받고 커널의 getnice 호출
int sys_getnice(void) {
  int pid;
  if (argint(0, &pid) < 0) // 첫 번째 인자를 정수로 가져와서 pid에 저장
    return -1;		   // 실패 반환
  return getnice(pid);	   // getnice 호출
}

