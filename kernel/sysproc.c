#include "types.h"
#include "riscv.h"
#include "defs.h"
#include "param.h"
#include "memlayout.h"
#include "spinlock.h"
#include "proc.h"
#include "vm.h"

uint64
sys_exit(void)
{
  int n;
  argint(0, &n);
  kexit(n);
  return 0; // not reached
}

uint64
sys_getpid(void)
{
  return myproc()->pid;
}

uint64
sys_fork(void)
{
  return kfork();
}

uint64
sys_wait(void)
{
  uint64 p;
  argaddr(0, &p);
  return kwait(p);
}

uint64
sys_sbrk(void)
{
  uint64 addr;
  int t;
  int n;

  argint(0, &n);
  argint(1, &t);
  addr = myproc()->sz;

  if (t == SBRK_EAGER || n < 0) {
    if (growproc(n) < 0) {
      return -1;
    }
  } else {
    // Lazily allocate memory for this process: increase its memory
    // size but don't allocate memory. If the processes uses the
    // memory, vmfault() will allocate it.
    if (addr + n < addr)
      return -1;
    if (addr + n > TRAPFRAME)
      return -1;
    myproc()->sz += n;
  }
  return addr;
}

uint64
sys_pause(void)
{
  int n;
  uint ticks0;

  argint(0, &n);
  if (n < 0)
    n = 0;
  acquire(&tickslock);
  ticks0 = ticks;
  while (ticks - ticks0 < n) {
    if (killed(myproc())) {
      release(&tickslock);
      return -1;
    }
    sleep_prepare(&ticks);
    release(&tickslock);
    sleep();
    acquire(&tickslock);
  }
  release(&tickslock);
  return 0;
}

uint64
sys_kill(void)
{
  int pid;

  argint(0, &pid);
  return kkill(pid);
}

// return how many clock tick interrupts have occurred
// since start.
uint64
sys_uptime(void)
{
  uint xticks;

  acquire(&tickslock);
  xticks = ticks;
  release(&tickslock);
  return xticks;
}

uint64
sys_fortune(void)
{
  static const char *fortunes[] = {
    "A smooth sea never made a skilled sailor.",
    "The early bird gets the worm, but the second mouse gets the cheese.",
    "Do not worry about tomorrow; it may bring its own coffee.",
    "A byte saved is a byte earned.",
    "If at first you do not succeed, call it version 1.0.",
    "The best way out is always through.",
    "A little progress each day adds up to big results.",
    "There are 10 kinds of people: those who understand binary and those who do not."
  };
  static uint sequence;
  uint64 p;
  uint seed;
  int n;
  int len;
  int copied;
  int count = sizeof(fortunes) / sizeof(fortunes[0]);
  struct proc *pr = myproc();

  argaddr(0, &p);
  argint(1, &n);
  if (n <= 0)
    return -1;

  // Mix the clock with a changing sequence so consecutive calls within
  // one tick do not always choose the same entry.
  acquire(&tickslock);
  seed = ticks ^ (++sequence) ^ (uint)pr->pid;
  release(&tickslock);
  seed ^= seed << 13;
  seed ^= seed >> 17;
  seed ^= seed << 5;

  const char *quote = fortunes[seed % count];
  len = strlen(quote);
  copied = len < n - 1 ? len : n - 1;
  if (copied > 0 && copyout(pr->pagetable, pr->sz, p, (char *)quote, copied) < 0)
    return -1;
  if (copyout(pr->pagetable, pr->sz, p + copied, "", 1) < 0)
    return -1;
  return copied;
}
