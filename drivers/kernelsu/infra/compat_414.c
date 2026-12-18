// SPDX-License-Identifier: GPL-2.0
/*
 * 4.14 compatibility shims for symbols that only exist on GKI 5.x/6.x.
 * Weak definitions are overridden automatically when the kernel provides
 * a strong implementation.
 */
#include <linux/version.h>
#include <linux/errno.h>
#include <linux/fs.h>
#include <linux/mount.h>
#include <linux/path.h>
#include <linux/sched.h>
#include <linux/syscalls.h>
#include <linux/uaccess.h>

#include "arch.h"
#include "klog.h" // IWU pragma: keep

/* Not declared in this kernel's <linux/syscalls.h>. */
extern int ksys_close(unsigned int fd);
extern long ksys_unshare(unsigned long unshare_flags);
extern int ksys_setns(int fd, int nstype);

#if LINUX_VERSION_CODE < KERNEL_VERSION(5, 9, 0)
__weak int path_mount(const char *dev_name, struct path *path,
                      const char *type_page, unsigned long flags, void *data_page)
{
        char *buf;
        char *realpath;
        mm_segment_t old_fs;
        long ret;

        buf = kmalloc(PATH_MAX, GFP_KERNEL);
        if (!buf)
                return -ENOMEM;

        realpath = d_path(path, buf, PATH_MAX);
        if (IS_ERR(realpath) || realpath == buf) {
                kfree(buf);
                return -ENOENT;
        }

        old_fs = get_fs();
        set_fs(KERNEL_DS);
        ret = do_mount(dev_name, (const char __user *)realpath,
                       type_page, flags, data_page);
        set_fs(old_fs);
        kfree(buf);
        return ret;
}
#endif

#if defined(__aarch64__)
__weak long __arm64_sys_close(const struct pt_regs *regs)
{
        return ksys_close(PT_REGS_PARM1(regs));
}

__weak long __arm64_sys_unshare(const struct pt_regs *regs)
{
        return ksys_unshare(PT_REGS_PARM1(regs));
}

__weak long __arm64_sys_setns(const struct pt_regs *regs)
{
        return ksys_setns(PT_REGS_PARM1(regs), PT_REGS_PARM2(regs));
}
#endif

__weak void seccomp_filter_release(struct task_struct *tsk)
{
        /* 4.14 kernel either provides this or needs no explicit release. */
}
