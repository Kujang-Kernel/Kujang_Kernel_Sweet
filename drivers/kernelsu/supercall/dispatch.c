/*
 * KernelSU IOCTL Dispatcher
 * UAPI 7 compatible - based on tiann/KernelSU
 *
 * Handles all KSU_IOCTL_* commands from userspace (manager, ksud, etc.)
 */

#include <linux/fs.h>
#include <linux/uaccess.h>
#include <linux/slab.h>
#include <linux/kernel.h>
#include <linux/errno.h>

#include "supercall.h"
#include "../include/uapi/supercall.h"
#include "../include/uapi/app_profile.h"

/* Forward declarations - implemented in supercall.c */
int ksu_ioctl_grant_root(void __user *arg);
int ksu_ioctl_get_info(void __user *arg);
int ksu_ioctl_report_event(void __user *arg);
int ksu_ioctl_set_sepolicy(void __user *arg);
int ksu_ioctl_check_safemode(void __user *arg);
int ksu_ioctl_new_get_allow_list(void __user *arg);
int ksu_ioctl_new_get_deny_list(void __user *arg);
int ksu_ioctl_uid_granted_root(void __user *arg);
int ksu_ioctl_uid_should_umount(void __user *arg);
int ksu_ioctl_get_manager_appid(void __user *arg);
int ksu_ioctl_get_app_profile(void __user *arg);
int ksu_ioctl_set_app_profile(void __user *arg);
int ksu_ioctl_get_feature(void __user *arg);
int ksu_ioctl_set_feature(void __user *arg);
int ksu_ioctl_get_wrapper_fd(void __user *arg);
int ksu_ioctl_manage_mark(void __user *arg);
int ksu_ioctl_nuke_ext4_sysfs(void __user *arg);
int ksu_ioctl_add_try_umount(void __user *arg);
int ksu_ioctl_set_init_pgrp(void);
int ksu_ioctl_get_sulog_fd(void __user *arg);
int ksu_ioctl_disable_escape_to_root(void);
int ksu_ioctl_lookup_symbols(void __user *arg);
int ksu_ioctl_get_hook_mode(void __user *arg);
int ksu_ioctl_get_version_tag(void __user *arg);
int ksu_ioctl_get_full_version(void __user *arg);
int ksu_ioctl_hook_type(void __user *arg);
int ksu_ioctl_get_managers(void __user *arg);
int ksu_ioctl_get_full_version_finasu(void __user *arg);

/* UAPI 7 new handlers */
int ksu_ioctl_check_fastbootd(void __user *arg);
int ksu_ioctl_get_uid_policy_snapshot(void __user *arg);
int ksu_ioctl_get_uid_policy_event_fd(void __user *arg);

/*
 * Main IOCTL entry point.
 * Called by kernel when userspace issues an IOCTL on the KSU device fd.
 */
long ksu_ioctl_handler(struct file *filp, unsigned int cmd, unsigned long arg)
{
    switch (cmd) {
    case KSU_IOCTL_GRANT_ROOT:
        return ksu_ioctl_grant_root((void __user *)arg);
    case KSU_IOCTL_GET_INFO:
        return ksu_ioctl_get_info((void __user *)arg);
    /* deprecated */
    case KSU_IOCTL_GET_INFO_LEGACY:
        return -EINVAL;
    case KSU_IOCTL_REPORT_EVENT:
        return ksu_ioctl_report_event((void __user *)arg);
    case KSU_IOCTL_SET_SEPOLICY:
        return ksu_ioctl_set_sepolicy((void __user *)arg);
    case KSU_IOCTL_CHECK_SAFEMODE:
        return ksu_ioctl_check_safemode((void __user *)arg);
    /* deprecated */
    case KSU_IOCTL_GET_ALLOW_LIST:
        return -EINVAL;
    /* deprecated */
    case KSU_IOCTL_GET_DENY_LIST:
        return -EINVAL;
    case KSU_IOCTL_NEW_GET_ALLOW_LIST:
        return ksu_ioctl_new_get_allow_list((void __user *)arg);
    case KSU_IOCTL_NEW_GET_DENY_LIST:
        return ksu_ioctl_new_get_deny_list((void __user *)arg);
    case KSU_IOCTL_UID_GRANTED_ROOT:
        return ksu_ioctl_uid_granted_root((void __user *)arg);
    case KSU_IOCTL_UID_SHOULD_UMOUNT:
        return ksu_ioctl_uid_should_umount((void __user *)arg);
    case KSU_IOCTL_GET_MANAGER_APPID:
        return ksu_ioctl_get_manager_appid((void __user *)arg);
    case KSU_IOCTL_GET_APP_PROFILE:
        return ksu_ioctl_get_app_profile((void __user *)arg);
    case KSU_IOCTL_SET_APP_PROFILE:
        return ksu_ioctl_set_app_profile((void __user *)arg);
    case KSU_IOCTL_GET_FEATURE:
        return ksu_ioctl_get_feature((void __user *)arg);
    case KSU_IOCTL_SET_FEATURE:
        return ksu_ioctl_set_feature((void __user *)arg);
    case KSU_IOCTL_GET_WRAPPER_FD:
        return ksu_ioctl_get_wrapper_fd((void __user *)arg);
    case KSU_IOCTL_MANAGE_MARK:
        return ksu_ioctl_manage_mark((void __user *)arg);
    case KSU_IOCTL_NUKE_EXT4_SYSFS:
        return ksu_ioctl_nuke_ext4_sysfs((void __user *)arg);
    case KSU_IOCTL_ADD_TRY_UMOUNT:
        return ksu_ioctl_add_try_umount((void __user *)arg);
    case KSU_IOCTL_SET_INIT_PGRP:
        return ksu_ioctl_set_init_pgrp();
    case KSU_IOCTL_GET_SULOG_FD:
        return ksu_ioctl_get_sulog_fd((void __user *)arg);
    case KSU_IOCTL_DISABLE_ESCAPE_TO_ROOT:
        return ksu_ioctl_disable_escape_to_root();
    case KSU_IOCTL_LOOKUP_SYMBOLS:
        return ksu_ioctl_lookup_symbols((void __user *)arg);

    /* version and hook */
    case KSU_IOCTL_GET_HOOK_MODE:
        return ksu_ioctl_get_hook_mode((void __user *)arg);
    case KSU_IOCTL_GET_VERSION_TAG:
        return ksu_ioctl_get_version_tag((void __user *)arg);

    /* BakaSU/KazeSU/KernelSU-Next downstream ABI */
    case KSU_IOCTL_GET_FULL_VERSION:
        return ksu_ioctl_get_full_version((void __user *)arg);
    case KSU_IOCTL_HOOK_TYPE:
        return ksu_ioctl_hook_type((void __user *)arg);
    case KSU_IOCTL_GET_MANAGERS:
        return ksu_ioctl_get_managers((void __user *)arg);

    /* FinaSU downstream ABI */
    case KSU_IOCTL_GET_FULL_VERSION_FINASU:
        return ksu_ioctl_get_full_version_finasu((void __user *)arg);

    /* ===== UAPI 7 NEW IOCTL ===== */
    case KSU_IOCTL_CHECK_FASTBOOTD:
        return ksu_ioctl_check_fastbootd((void __user *)arg);
    case KSU_IOCTL_GET_UID_POLICY_SNAPSHOT:
        return ksu_ioctl_get_uid_policy_snapshot((void __user *)arg);
    case KSU_IOCTL_GET_UID_POLICY_EVENT_FD:
        return ksu_ioctl_get_uid_policy_event_fd((void __user *)arg);

    default:
        pr_err("[KSU] unknown IOCTL cmd=%u\n", cmd);
        return -EINVAL;
    }
}
