Optional Problem A: Linux Kernel /proc Process Inspector Module
===============================================================

Files:
  proc_inspector.c  - kernel module source
  Makefile          - builds proc_inspector.ko

Build (on Kali Linux, needs kernel headers):
  sudo apt install linux-headers-$(uname -r) build-essential
  make

Load / unload (root):
  sudo insmod proc_inspector.ko
  sudo rmmod proc_inspector

Read statistics:
  cat /proc/os_stats

View kernel log:
  dmesg | tail

Output example:
  === CSC413 Kernel Process Inspector ===
  Total Active Processes : 187
    TASK_RUNNING   : 3
    sleeping       : 184
  Current Caller PID     : 1420 (cat)
  Kernel Jiffies Uptime  : 4253129
  Total VM Pages (user)  : 582341

Group members (list all, up to 3):
  Name: __________________  ID: __________
  Name: __________________  ID: __________
  Name: __________________  ID: __________

Notes:
  - Requires root (insmod/rmmod).
  - Must be built against the running kernel's headers.
  - Demo during group viva; all members must attend together.