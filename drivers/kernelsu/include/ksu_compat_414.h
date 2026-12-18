#ifndef __KSU_COMPAT_414_H
#define __KSU_COMPAT_414_H

#include <linux/compiler.h>
#include <linux/init.h>
#include <linux/kernel.h>
#include <linux/mutex.h>
#include <linux/percpu.h>
#include <linux/random.h>
#include <linux/sched.h>
#include <linux/slab.h>
#include <linux/spinlock.h>
#include <linux/stddef.h>
#include <linux/string.h>
#include <linux/types.h>

#include "uapi/selinux.h"

/* C23-ish helpers used by the downstream SUSFS glue. */
#ifndef nullptr
#define nullptr ((void *)0)
#endif

#ifndef __cleanup
#define __cleanup(x) __attribute__((cleanup(x)))
#endif

#ifndef constexpr
#define constexpr const
#endif

#ifndef memcmp_inline
#define memcmp_inline(cs, ct, count) __builtin_memcmp((cs), (ct), (count))
#endif

#ifdef TIF_SECCOMP
#define ksu_is_seccomp_enabled() test_thread_flag(TIF_SECCOMP)
#else
#define ksu_is_seccomp_enabled() (!!current->seccomp.mode)
#endif

/* Stubs for downstream helpers whose full implementation is not ported yet. */
static inline int patch_ro_slot(uintptr_t slot, uintptr_t new_ptr) { return -ENOSYS; }
static inline void ksu_init_slow_avc_audit_hook(void) { }
static bool ksu_vfs_read_hook;

#ifndef assume
#define assume(x) do { if (!(x)) __builtin_unreachable(); } while (0)
#endif

static __always_inline void *ksu_memset_explicit(void *s, int c, size_t count)
{
	static typeof(memset) *volatile memset_fnptr = memset;
	return memset_fnptr(s, c, count);
}
#define memset_explicit(s, c, n) ksu_memset_explicit((s), (c), (n))

/* Scoped lock / scoped allocation helpers (from old kernel_includes.h). */
static inline void ksu_mutex_unlock_byref(struct mutex **m) { mutex_unlock(*m); }
#define deferred_mutex_unlock(lock) \
	struct mutex *__ksu_dummy_mutex __cleanup(ksu_mutex_unlock_byref) = (lock)
#define guarded_mutex_lock(lock) do { mutex_lock(lock); deferred_mutex_unlock(lock); } while (0)

static inline void ksu_spin_unlock_byref(spinlock_t **lock) { spin_unlock(*lock); }
#define deferred_spin_unlock(lock) \
	spinlock_t *__ksu_dummy_spin __cleanup(ksu_spin_unlock_byref) = (lock)
#define guarded_spin_lock(lock) do { spin_lock(lock); deferred_spin_unlock(lock); } while (0)

static inline void ksu_kfree_byref(void *buf) { kfree(*(void **)buf); }
#define __scoped_kmalloc(size, flags) __cleanup(ksu_kfree_byref) = kmalloc((size), (flags))
#define __offstack_flags(size, flags) __scoped_kmalloc((size), (flags))
#define __offstack(size) __scoped_kmalloc((size), GFP_KERNEL | __GFP_NOFAIL)
#define __zoffstack(size) __scoped_kmalloc((size), GFP_KERNEL | __GFP_NOFAIL | __GFP_ZERO)

#endif
