# Optional Problem A: Linux Kernel /proc Process Inspector Module

**Course:** CSE315 / CSC413 — Design of Operating Systems  
**Assignment:** Programming Assignment — Autumn 2026 (Optional Section)  
**Type:** Group project (up to 3 students)

## Overview

A loadable kernel module (LKM) that exposes live kernel process statistics to
user space through a virtual file at `/proc/os_stats` using the Linux `seq_file`
interface. The module runs in kernel space (Ring 0) and traverses the global
`task_struct` linked list to report process counts, CPU states, and virtual
memory usage.

## Files

| File | Description |
|------|-------------|
| `proc_inspector.c` | Kernel module source code |
| `Makefile` | Kernel module build rules |
| `README.md` | This file |

## Prerequisites (Kali Linux)

```bash
sudo apt update
sudo apt install -y build-essential linux-headers-$(uname -r)
```

## Build

```bash
cd /home/kali/Desktop/Optional_A_Proc_Inspector
make
```

This produces `proc_inspector.ko`.

## Load the Module

```bash
sudo insmod proc_inspector.ko
```

## Read Process Statistics

```bash
cat /proc/os_stats
```

### Example Output

```
=== CSC413 Kernel Process Inspector ===
Total Active Processes : 264
  TASK_RUNNING   : 2
  sleeping       : 262
Current Caller PID     : 17091 (cat)
Kernel Jiffies Uptime  : 4295249459
Total VM Pages (user)  : 2157442515
```

## View Kernel Log

```bash
dmesg | tail
```

### Example Output

```
proc_inspector: loading out-of-tree module taints kernel.
proc_inspector: module verification failed: signature and/or required key missing - tainting kernel
proc_inspector: Loaded module into kernel space.
proc_inspector: /proc/os_stats created (read-only, 0444).
proc_inspector: /proc/os_stats queried by PID 17091.
```

## Unload the Module

```bash
sudo rmmod proc_inspector
```

Verify clean unload:
```bash
dmesg | tail -1
# proc_inspector: Unloaded module cleanly.
```

## Implementation Details

- **Interface:** `seq_file` (`single_open`, `seq_read`, `seq_lseek`, `single_release`) — safe for large output, no fixed-size buffer limits.
- **Process traversal:** `for_each_process(task)` walks the global `task_struct` linked list protected by `rcu_read_lock()` / `rcu_read_unlock()`.
- **Process states:** Counts `TASK_RUNNING` separately from sleeping states (`TASK_INTERRUPTIBLE` / `TASK_UNINTERRUPTIBLE`).
- **VM memory:** Sums `task->mm->total_vm` across all user tasks (skips kernel threads which have `mm == NULL`).
- **Permissions:** `/proc/os_stats` is created with mode `0444` (read-only for all).
- **Logging:** Each `/proc/os_stats` read is logged via `printk(KERN_INFO ...)` and visible in `dmesg`.

## Viva Talking Points

1. **Ring 0 vs Ring 3:** Kernel modules execute in kernel space with direct access to `task_struct`; user-space programs use system calls and cannot touch kernel memory directly.
2. **Why `seq_file` instead of raw `read()`:** `seq_file` handles sequential reads, large outputs, and buffering safely without manual page management.
3. **Why `rcu_read_lock()`:** `for_each_process()` traverses a linked list that can be modified concurrently; RCU protects against use-after-free during traversal.
4. **Why `task->mm == NULL` check:** Kernel threads (e.g., `kthreadd`, `rcu_sched`) have no memory context (`mm == NULL`); accessing `mm->total_vm` on them would crash.
5. **`MODULE_LICENSE("GPL")`:** Required to load the module without taint warnings for GPL-only symbols; also marks the module as open source.

## Group Members

| Name | Student ID |
|------|------------|
| MD. Mahmudul Hasan | 2311960 |
| Opi Mojumder | |
| Fauzia Abida | |

*(All group members must attend the viva together.)*

## Notes

- Requires root privileges (`insmod` / `rmmod`).
- Must be built against the running kernel's headers (`/lib/modules/$(uname -r)/build`).
- Tested on Kali Linux 2026.3 (kernel 7.2.15+kali-amd64).
- The module taints the kernel because it is an out-of-tree, unsigned module — expected for student LKM development.