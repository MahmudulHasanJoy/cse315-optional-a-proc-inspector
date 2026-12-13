/*
 * Optional Problem A: Linux Kernel /proc Process Inspector Module
 * CSE315 / CSC413 Design of Operating Systems, Programming Assignment Autumn 2026
 *
 * A loadable kernel module that exposes live kernel process statistics to
 * user space through /proc/os_stats using the seq_file interface.
 *
 * Build:
 *   make
 *
 * Load / unload (requires root):
 *   sudo insmod proc_inspector.ko
 *   sudo rmmod proc_inspector
 *
 * Read stats:
 *   cat /proc/os_stats
 *   dmesg | tail
 */

#include <linux/init.h>
#include <linux/module.h>
#include <linux/kernel.h>
#include <linux/proc_fs.h>
#include <linux/seq_file.h>
#include <linux/sched/signal.h>
#include <linux/sched/task.h>
#include <linux/jiffies.h>

#define PROC_NAME "os_stats"

MODULE_LICENSE("GPL");
MODULE_AUTHOR("CSE315 Student");
MODULE_DESCRIPTION("Linux /proc Process Inspector LKM");

/* seq_file show callback: called when /proc/os_stats is read. */
static int os_stats_show(struct seq_file *m, void *v)
{
	struct task_struct *task;
	int process_count = 0;
	int running_count = 0;
	int sleeping_count = 0;
	unsigned long total_vm_pages = 0;

	rcu_read_lock();
	for_each_process(task) {
		process_count++;

		/* Extension: distinguish runnable vs sleeping */
		if (task->__state == TASK_RUNNING)
			running_count++;
		else if (task->__state & TASK_INTERRUPTIBLE ||
			 task->__state & TASK_UNINTERRUPTIBLE)
			sleeping_count++;

		/* Extension: total allocated virtual memory pages (user tasks only) */
		if (task->mm)
			total_vm_pages += task->mm->total_vm;
	}
	rcu_read_unlock();

	seq_printf(m, "=== CSC413 Kernel Process Inspector ===\n");
	seq_printf(m, "Total Active Processes : %d\n", process_count);
	seq_printf(m, "  TASK_RUNNING   : %d\n", running_count);
	seq_printf(m, "  sleeping       : %d\n", sleeping_count);
	seq_printf(m, "Current Caller PID     : %d (%s)\n", current->pid, current->comm);
	seq_printf(m, "Kernel Jiffies Uptime  : %lu\n", jiffies);
	seq_printf(m, "Total VM Pages (user)  : %lu\n", total_vm_pages);

	printk(KERN_INFO "proc_inspector: /proc/%s queried by PID %d.\n",
	       PROC_NAME, current->pid);

	return 0;
}

static int os_stats_open(struct inode *inode, struct file *file)
{
	return single_open(file, os_stats_show, NULL);
}

static const struct proc_ops os_stats_fops = {
	.proc_open    = os_stats_open,
	.proc_read    = seq_read,
	.proc_lseek   = seq_lseek,
	.proc_release = single_release,
};

static int __init proc_inspector_init(void)
{
	proc_create(PROC_NAME, 0444, NULL, &os_stats_fops);
	printk(KERN_INFO "proc_inspector: Loaded module into kernel space.\n");
	printk(KERN_INFO "proc_inspector: /proc/%s created (read-only, 0444).\n", PROC_NAME);
	return 0;
}

static void __exit proc_inspector_exit(void)
{
	remove_proc_entry(PROC_NAME, NULL);
	printk(KERN_INFO "proc_inspector: Unloaded module cleanly.\n");
}

module_init(proc_inspector_init);
module_exit(proc_inspector_exit);