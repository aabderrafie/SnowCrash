/* rife.c — Snow Crash bonus05 kernel module
 * Loaded via /opt/snowcrash/bonus05/rife (which carries CAP_SYS_MODULE).
 * Exposes /proc/rife whose read() returns the flag content.
 */
#include <linux/module.h>
#include <linux/kernel.h>
#include <linux/init.h>
#include <linux/proc_fs.h>
#include <linux/seq_file.h>
#include <linux/fs.h>
#include <linux/uaccess.h>
#include <linux/version.h>
#include <linux/cred.h>

#define FLAG_PATH  "/home/flagbonus05/.flag"
#define BUF_SZ     256

static char g_flag[BUF_SZ];
static ssize_t g_flag_len;

static void read_flag_from_disk(void)
{
    struct file *fp;
    loff_t pos = 0;
    ssize_t n;
    const struct cred *old_cred;
    struct cred *new_cred;

    /* Switch to root credentials so VFS permission checks pass. */
    new_cred = prepare_kernel_cred(&init_task);
    if (!new_cred) {
        g_flag_len = snprintf(g_flag, BUF_SZ, "rife: prepare_kernel_cred failed\n");
        return;
    }
    old_cred = override_creds(new_cred);

    fp = filp_open(FLAG_PATH, O_RDONLY, 0);
    if (IS_ERR(fp)) {
        g_flag_len = snprintf(g_flag, BUF_SZ, "rife: cannot open %s (err=%ld)\n",
                              FLAG_PATH, PTR_ERR(fp));
        goto restore;
    }
    n = kernel_read(fp, g_flag, BUF_SZ - 1, &pos);
    filp_close(fp, NULL);
    if (n < 0) {
        g_flag_len = snprintf(g_flag, BUF_SZ, "rife: read error %zd\n", n);
        goto restore;
    }
    g_flag[n] = '\0';
    g_flag_len = n;

restore:
    revert_creds(old_cred);
}

static int rife_show(struct seq_file *m, void *v)
{
    seq_write(m, g_flag, g_flag_len);
    return 0;
}

static int rife_open(struct inode *inode, struct file *file)
{
    return single_open(file, rife_show, NULL);
}

#if LINUX_VERSION_CODE >= KERNEL_VERSION(5,6,0)
static const struct proc_ops rife_ops = {
    .proc_open    = rife_open,
    .proc_read    = seq_read,
    .proc_lseek   = seq_lseek,
    .proc_release = single_release,
};
#else
static const struct file_operations rife_ops = {
    .owner   = THIS_MODULE,
    .open    = rife_open,
    .read    = seq_read,
    .llseek  = seq_lseek,
    .release = single_release,
};
#endif

static int __init rife_init(void)
{
    read_flag_from_disk();
    if (!proc_create("rife", 0444, NULL, &rife_ops))
        return -ENOMEM;
    pr_info("rife: /proc/rife registered (%zd bytes)\n", g_flag_len);
    return 0;
}

static void __exit rife_exit(void)
{
    remove_proc_entry("rife", NULL);
    pr_info("rife: unloaded\n");
}

module_init(rife_init);
module_exit(rife_exit);

MODULE_LICENSE("GPL");
MODULE_AUTHOR("snowcrash");
MODULE_DESCRIPTION("Snow Crash bonus05 flag reader");
