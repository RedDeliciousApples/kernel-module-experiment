#include <linux/init.h>
#include <linux/module.h>
#include <linux/kernel.h>
#include <linux/proc_fs.h>
#include <linux/seq_file.h>

MODULE_LICENSE("GPL");
MODULE_AUTHOR("Christian Saliba");
MODULE_DESCRIPTION("A Simple Hello World Kernel Module");
MODULE_VERSION("1.0");

static int sysmon_show(struct seq_file *m, void *v)
{
        seq_printf(m, "Hello from kernel space!\n");
        return 0;
}

static int sysmon_open(struct inode *inode, struct file *file)
{
    return single_open(file, sysmon_show, NULL);
}
static const struct proc_ops sysmon_ops = {
    .proc_open    = sysmon_open,
    .proc_read    = seq_read,
    .proc_lseek   = seq_lseek,
    .proc_release = single_release,
};

static int __init hello_init(void) {
    printk(KERN_INFO "Hello, kernel module loaded!\n");
    proc_create("sysmon_test", 0, NULL, &sysmon_ops);
    return 0;
}


static void __exit hello_exit(void) {
    remove_proc_entry("sysmon_test", NULL);
    printk(KERN_INFO "Goodbye, kernel module unloaded!\n");
}


module_init(hello_init);
module_exit(hello_exit);
