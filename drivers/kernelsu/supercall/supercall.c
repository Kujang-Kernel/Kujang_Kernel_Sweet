/*
 * KernelSU Supercall Implementation
 * UAPI 7 compatible - based on tiann/KernelSU
 *
 * Implements the actual logic for each IOCTL handler declared in dispatch.c
 */

#include <linux/fs.h>
#include <linux/uaccess.h>
#include <linux/slab.h>
#include <linux/kernel.h>
#include <linux/errno.h>
#include <linux/wait.h>
#include <linux/spinlock.h>
#include <linux/list.h>

#include "supercall.h"
#include "../include/uapi/supercall.h"
#include "../include/uapi/app_profile.h"

/* ============================================================================
 * Existing UAPI 1-6 handlers (stubs - implement based on your current code)
 * ============================================================================ */

/* These should be implemented based on your current Kujang KernelSU codebase */
int ksu_ioctl_grant_root(void __user *arg) { return -ENOSYS; }
int ksu_ioctl_get_info(void __user *arg) { return -ENOSYS; }
int ksu_ioctl_report_event(void __user *arg) { return -ENOSYS; }
int ksu_ioctl_set_sepolicy(void __user *arg) { return -ENOSYS; }
int ksu_ioctl_check_safemode(void __user *arg) { return -ENOSYS; }
int ksu_ioctl_new_get_allow_list(void __user *arg) { return -ENOSYS; }
int ksu_ioctl_new_get_deny_list(void __user *arg) { return -ENOSYS; }
int ksu_ioctl_uid_granted_root(void __user *arg) { return -ENOSYS; }
int ksu_ioctl_uid_should_umount(void __user *arg) { return -ENOSYS; }
int ksu_ioctl_get_manager_appid(void __user *arg) { return -ENOSYS; }
int ksu_ioctl_get_app_profile(void __user *arg) { return -ENOSYS; }
int ksu_ioctl_set_app_profile(void __user *arg) { return -ENOSYS; }
int ksu_ioctl_get_feature(void __user *arg) { return -ENOSYS; }
int ksu_ioctl_set_feature(void __user *arg) { return -ENOSYS; }
int ksu_ioctl_get_wrapper_fd(void __user *arg) { return -ENOSYS; }
int ksu_ioctl_manage_mark(void __user *arg) { return -ENOSYS; }
int ksu_ioctl_nuke_ext4_sysfs(void __user *arg) { return -ENOSYS; }
int ksu_ioctl_add_try_umount(void __user *arg) { return -ENOSYS; }
int ksu_ioctl_set_init_pgrp(void) { return -ENOSYS; }
int ksu_ioctl_get_sulog_fd(void __user *arg) { return -ENOSYS; }
int ksu_ioctl_disable_escape_to_root(void) { return -ENOSYS; }
int ksu_ioctl_lookup_symbols(void __user *arg) { return -ENOSYS; }
int ksu_ioctl_get_hook_mode(void __user *arg) { return -ENOSYS; }
int ksu_ioctl_get_version_tag(void __user *arg) { return -ENOSYS; }
int ksu_ioctl_get_full_version(void __user *arg) { return -ENOSYS; }
int ksu_ioctl_hook_type(void __user *arg) { return -ENOSYS; }
int ksu_ioctl_get_managers(void __user *arg) { return -ENOSYS; }
int ksu_ioctl_get_full_version_finasu(void __user *arg) { return -ENOSYS; }

/* ============================================================================
 * UAPI 7 New Handlers
 * ============================================================================ */

/*
 * Internal UID policy tracking
 *
 * Tracks which UIDs are allowed SU access and module unmount permissions.
 * Each change increments a generation counter so userspace can poll for changes.
 */

struct ksu_uid_policy_entry {
    struct list_head list;
    __u32 uid;
    __u8 allow_su;
    __u8 umount_modules;
    __u16 reserved;
};

static DEFINE_SPINLOCK(ksu_uid_policy_lock);
static LIST_HEAD(ksu_uid_policy_list);
static u64 ksu_uid_policy_generation = 1;
static __u32 ksu_uid_policy_manager_appid = 0xFFFFFFFF;
static __u8 ksu_uid_policy_default_umount_modules = 0;

static struct ksu_uid_policy_entry *ksu_uid_policy_find_locked(__u32 uid)
{
    struct ksu_uid_policy_entry *entry;

    list_for_each_entry(entry, &ksu_uid_policy_list, list) {
        if (entry->uid == uid)
            return entry;
    }
    return NULL;
}

/* Initialize UID policy tracking */
int ksu_uid_policy_init(void)
{
    spin_lock_init(&ksu_uid_policy_lock);
    INIT_LIST_HEAD(&ksu_uid_policy_list);
    ksu_uid_policy_generation = 1;
    ksu_uid_policy_manager_appid = 0xFFFFFFFF;
    ksu_uid_policy_default_umount_modules = 0;
    pr_info("[KSU] UAPI 7: UID policy tracking initialized\n");
    return 0;
}

/* Cleanup UID policy tracking */
void ksu_uid_policy_exit(void)
{
    struct ksu_uid_policy_entry *entry, *tmp;

    spin_lock(&ksu_uid_policy_lock);
    list_for_each_entry_safe(entry, tmp, &ksu_uid_policy_list, list) {
        list_del(&entry->list);
        kfree(entry);
    }
    spin_unlock(&ksu_uid_policy_lock);
    pr_info("[KSU] UAPI 7: UID policy tracking exited\n");
}

/* Get current generation */
u64 ksu_uid_policy_get_current_generation(void)
{
    u64 gen;
    spin_lock(&ksu_uid_policy_lock);
    gen = ksu_uid_policy_generation;
    spin_unlock(&ksu_uid_policy_lock);
    return gen;
}

/*
 * IOCTL 23: CHECK_FASTBOOTD
 * Check if fastbootd rescue was requested (e.g. via property or file marker)
 */
int ksu_ioctl_check_fastbootd(void __user *arg)
{
    struct ksu_check_fastbootd_cmd cmd;

    if (copy_from_user(&cmd, arg, sizeof(cmd)))
        return -EFAULT;

    /* TODO: Implement actual fastbootd detection logic */
    /* For now, return 0 (not requested) */
    cmd.requested = 0;

    if (copy_to_user(arg, &cmd, sizeof(cmd)))
        return -EFAULT;

    return 0;
}

/*
 * IOCTL 24: GET_UID_POLICY_SNAPSHOT
 * Returns all recorded UID policies except default (UID 9999).
 * Userspace can poll generation to detect changes.
 */
int ksu_ioctl_get_uid_policy_snapshot(void __user *arg)
{
    struct ksu_get_uid_policy_snapshot_cmd cmd;
    struct ksu_uid_policy_entry *entry;
    struct ksu_uid_policy *k_entries;
    struct ksu_uid_policy __user *u_entries;
    int count = 0, i = 0;
    int ret = 0;

    if (copy_from_user(&cmd, arg, sizeof(cmd)))
        return -EFAULT;

    if (!cmd.entries || cmd.capacity == 0)
        return -EINVAL;

    u_entries = (struct ksu_uid_policy __user *)(unsigned long)cmd.entries;

    k_entries = kvmalloc_array(cmd.capacity, sizeof(*k_entries), GFP_KERNEL);
    if (!k_entries)
        return -ENOMEM;

    spin_lock(&ksu_uid_policy_lock);
    cmd.generation = ksu_uid_policy_generation;
    cmd.manager_appid = ksu_uid_policy_manager_appid;
    cmd.default_umount_modules = ksu_uid_policy_default_umount_modules;

    list_for_each_entry(entry, &ksu_uid_policy_list, list) {
        /* Skip default profile at UID 9999 */
        if (entry->uid == 9999)
            continue;

        if (i < cmd.capacity) {
            k_entries[i].uid = entry->uid;
            k_entries[i].allow_su = entry->allow_su;
            k_entries[i].umount_modules = entry->umount_modules;
            k_entries[i].reserved = entry->reserved;
            i++;
        }
    }
    cmd.count = i;
    spin_unlock(&ksu_uid_policy_lock);

    /* Copy entries array to userspace */
    if (copy_to_user(u_entries, k_entries, i * sizeof(*k_entries))) {
        ret = -EFAULT;
        goto out;
    }

    /* Copy metadata back to userspace */
    if (copy_to_user(arg, &cmd, sizeof(cmd))) {
        ret = -EFAULT;
        goto out;
    }

out:
    kvfree(k_entries);
    return ret;
}

/*
 * IOCTL 25: GET_UID_POLICY_EVENT_FD
 * Returns a CLOEXEC fd. poll reports POLLIN when generation changes.
 */
int ksu_ioctl_get_uid_policy_event_fd(void __user *arg)
{
    struct ksu_get_uid_policy_event_fd_cmd cmd;
    int fd;

    if (copy_from_user(&cmd, arg, sizeof(cmd)))
        return -EFAULT;

    /* TODO: Implement event fd with wait queue for generation changes */
    /* For now, return current generation and a placeholder fd */
    cmd.generation = ksu_uid_policy_get_current_generation();

    if (copy_to_user(arg, &cmd, sizeof(cmd)))
        return -EFAULT;

    /* Return -ENOSYS until full event fd implementation is added */
    return -ENOSYS;
}

/* ============================================================================
 * Module init/exit for UAPI 7 features
 * ============================================================================ */

/* Call this from your module init to register UAPI 7 features */
int ksu_supercalls_init(void)
{
    int ret;

    ret = ksu_uid_policy_init();
    if (ret < 0)
        return ret;

    pr_info("[KSU] UAPI 7: supercalls initialized\n");
    return 0;
}

/* Call this from your module exit to cleanup UAPI 7 features */
void ksu_supercalls_exit(void)
{
    ksu_uid_policy_exit();
    pr_info("[KSU] UAPI 7: supercalls exited\n");
}
