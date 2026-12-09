# NOTE: unity build. single unit.

obj-$(CONFIG_KSU) := kernelsu.o
kernelsu-y := core/init.o
kernelsu-y += feature/kernel_umount.o feature/module_blacklist.o feature/netisolate.o
kernelsu-y += feature/sulog.o feature/sucompat.o feature/uts_view.o feature/adb_root.o
kernelsu-y += feature/selinux_hide.o feature/shell_su_adb_only.o feature/avc_spoof.o feature/mount_view_filter.o
kernelsu-y += hook/lsm_hook.o hook/setuid_hook.o hook/tp_marker.o hook/init_module_filter.o
kernelsu-y += hook/arm64/patch_memory.o hook/arm64/syscall_hook.o
kernelsu-y += infra/file_wrapper.o infra/event_queue.o infra/seccomp_cache.o infra/su_mount_ns.o infra/symbol_resolver.o
kernelsu-y += manager/apk_sign.o manager/pkg_observer.o manager/throne_tracker.o manager/dynamic_manager.o
kernelsu-y += policy/allowlist.o policy/app_profile.o policy/feature.o
kernelsu-y += runtime/boot_event.o runtime/ksud_integration.o
kernelsu-y += infra/btf_parser.o
kernelsu-y += selinux/inode.o selinux/selinux.o selinux/rules.o selinux/sepolicy.o
kernelsu-y += sulog/event.o sulog/fd.o
kernelsu-y += supercall/dispatch.o supercall/perm.o supercall/supercall.o
kernelsu-$(CONFIG_KSU_SUSFS) += extension/susfs.o
ifndef CONFIG_KSU_HOOK_SUSFS_INLINE
kernelsu-y += hook/syscall_event_bridge.o hook/syscall_hook_manager.o
endif

# --- adaptasi FinaSU/tiann untuk 4.14 (preinit & BTF runner tidak dipakai) ---
ccflags-y += -DKSU_NO_PREINIT -DKSU_NEW_DCACHE_FLUSH=1
ccflags-y += -DEXPECTED_SIZE=0x2cc
ccflags-y += -DEXPECTED_HASH=\"2d89b50aaf1db013c2b6738f973f48b62ea21a3a8d7216bfec3521065d448458\"
ccflags-y += -DFINASU_TRUSTED_SIZE=0x2cc
ccflags-y += -DFINASU_TRUSTED_HASH=\"2d89b50aaf1db013c2b6738f973f48b62ea21a3a8d7216bfec3521065d448458\"
ccflags-y += -DKSU_PRESET_MANAGER_MASK=0xff
ccflags-y += -I$(srctree)/drivers/kernelsu -I$(srctree)/drivers/kernelsu/include
ccflags-y += -include $(srctree)/include/uapi/asm-generic/errno.h
ccflags-y += -Wno-declaration-after-statement -Wno-int-conversion -Wno-missing-prototypes
ccflags-y += -Wno-strict-prototypes -Wno-unused-function

ccflags-y += -I$(srctree)/security/selinux -I$(srctree)/security/selinux/include
ccflags-y += -I$(objtree)/security/selinux

KDIR := $(KDIR)
MDIR := $(realpath $(dir $(abspath $(lastword $(MAKEFILE_LIST)))))

$(info -- KDIR: $(KDIR))
$(info -- MDIR: $(MDIR))

# compliant to last upstream kernel change as of 4fa3fc726
# Base version = KernelSU official. Downstream versions are derived from it
# with an offset, so bumping KSU_VERSION moves every manager together.
# Change an individual *_OFFSET only if one fork needs a different bump.
KSU_VERSION := 32747
KSU_VERSION_TAG := v3.3.1
KSU_VERSION_FULL := $(KSU_VERSION_TAG)-$(KSU_VERSION)

KSU_KSUN_OFFSET := 670
KSU_BKSU_OFFSET := 2575
KSU_KAZESU_OFFSET := 2410
KSU_FINASU_OFFSET := 514
KSU_SUKISU_OFFSET := 2350

# KernelSU-Next
KSU_KSUN_VERSION := $(shell echo $$(($(KSU_VERSION) + $(KSU_KSUN_OFFSET))))
KSU_KSUN_TAG := v3.4.2
KSU_KSUN_VERSION_FULL := $(KSU_KSUN_TAG)-$(KSU_KSUN_VERSION)

# BakaSU
KSU_BKSU_VERSION := $(shell echo $$(($(KSU_VERSION) + $(KSU_BKSU_OFFSET))))
KSU_BKSU_TAG := v4.2.0
KSU_BKSU_VERSION_FULL := $(KSU_BKSU_TAG)-$(KSU_BKSU_VERSION)-backslashxx

# KAZESU
KSU_KAZESU_VERSION := $(shell echo $$(($(KSU_VERSION) + $(KSU_KAZESU_OFFSET))))
KSU_KAZESU_TAG := v1.0.1
KSU_KAZESU_VERSION_FULL := $(KSU_KAZESU_TAG)-$(KSU_KAZESU_VERSION)

# FinaSU
KSU_FINASU_VERSION := $(shell echo $$(($(KSU_VERSION) + $(KSU_FINASU_OFFSET))))
KSU_FINASU_TAG := v1.8.4
KSU_FINASU_VERSION_FULL := $(KSU_FINASU_TAG)-$(KSU_FINASU_VERSION)

# SukiSU
KSU_SUKISU_VERSION := $(shell echo $$(($(KSU_VERSION) + $(KSU_SUKISU_OFFSET))))
KSU_SUKISU_TAG := v3.0.0
KSU_SUKISU_VERSION_FULL := $(KSU_SUKISU_TAG)-$(KSU_SUKISU_VERSION)

ccflags-y += -DKSU_VERSION=$(KSU_VERSION) -DKSU_VERSION_TAG=\"$(KSU_VERSION_TAG)\" \
                -DKSU_VERSION_FULL=\"$(KSU_VERSION_FULL)\" \
                -DKSU_KSUN_VERSION=$(KSU_KSUN_VERSION) -DKSU_KSUN_TAG=\"$(KSU_KSUN_TAG)\" \
                -DKSU_KSUN_VERSION_FULL=\"$(KSU_KSUN_VERSION_FULL)\" \
                -DKSU_BKSU_VERSION=$(KSU_BKSU_VERSION) -DKSU_BKSU_TAG=\"$(KSU_BKSU_TAG)\" \
                -DKSU_BKSU_VERSION_FULL=\"$(KSU_BKSU_VERSION_FULL)\" \
                -DKSU_KAZESU_VERSION=$(KSU_KAZESU_VERSION) -DKSU_KAZESU_TAG=\"$(KSU_KAZESU_TAG)\" \
                -DKSU_KAZESU_VERSION_FULL=\"$(KSU_KAZESU_VERSION_FULL)\" \
                -DKSU_FINASU_VERSION=$(KSU_FINASU_VERSION) -DKSU_FINASU_TAG=\"$(KSU_FINASU_TAG)\" \
                -DKSU_FINASU_VERSION_FULL=\"$(KSU_FINASU_VERSION_FULL)\" \
                -DKSU_SUKISU_VERSION=$(KSU_SUKISU_VERSION) -DKSU_SUKISU_TAG=\"$(KSU_SUKISU_TAG)\" \
                -DKSU_SUKISU_VERSION_FULL=\"$(KSU_SUKISU_VERSION_FULL)\"

$(info -- KernelSU tag: $(KSU_VERSION_TAG))
$(info -- KernelSU version: $(KSU_VERSION))
$(info -- KernelSU full version: $(KSU_VERSION_FULL))
$(info -- KernelSU-Next tag: $(KSU_KSUN_TAG))
$(info -- KernelSU-Next version: $(KSU_KSUN_VERSION))
$(info -- KernelSU-Next full version: $(KSU_KSUN_VERSION_FULL))
$(info -- BakaSU tag: $(KSU_BKSU_TAG))
$(info -- BakaSU version: $(KSU_BKSU_VERSION))
$(info -- KAZESU tag: $(KSU_KAZESU_TAG))
$(info -- KAZESU version: $(KSU_KAZESU_VERSION))
$(info -- FinaSU tag: $(KSU_FINASU_TAG))
$(info -- FinaSU version: $(KSU_FINASU_VERSION))
$(info -- SukiSU tag: $(KSU_SUKISU_TAG))
$(info -- SukiSU version: $(KSU_SUKISU_VERSION))

ifeq ($(CONFIG_KSU_KPROBES_KSUD),y)
KSU_HOOK_TYPE := Kprobes
else ifeq ($(CONFIG_KSU_TAMPER_SYSCALL_TABLE),y)
KSU_HOOK_TYPE := Manipulated
else ifeq ($(CONFIG_KSU_HACK_ARM64_BRANCH_LINK),y)
KSU_HOOK_TYPE := Manipulated
else
KSU_HOOK_TYPE := Manual
endif

$(info -- KernelSU hook type: $(KSU_HOOK_TYPE))

KSU_PACKAGE_NAME := me.weishu.kernelsu
KSU_EXPECTED_SIZE := 0x033b
KSU_EXPECTED_HASH := c371061b19d8c7d7d6133c6a9bafe198fa944e50c1b31c9d8daa8d7f1fc2d2d6

$(info -- KernelSU Manager package name: $(KSU_PACKAGE_NAME))
$(info -- KernelSU Manager signature size: $(KSU_EXPECTED_SIZE))
$(info -- KernelSU Manager signature hash: $(KSU_EXPECTED_HASH))

ccflags-y += -DKSU_PACKAGE_NAME=\"$(KSU_PACKAGE_NAME)\"
ccflags-y += -DEXPECTED_SIZE=$(KSU_EXPECTED_SIZE)
ccflags-y += -DEXPECTED_HASH=\"$(KSU_EXPECTED_HASH)\"

ifeq ($(shell grep -q " current_sid(void)" $(srctree)/security/selinux/include/objsec.h; echo $$?),0)
ccflags-y += -DKSU_COMPAT_HAS_CURRENT_SID
endif

ifeq ($(shell grep -q "struct selinux_state " $(srctree)/security/selinux/include/security.h; echo $$?),0)
ccflags-y += -DKSU_COMPAT_HAS_SELINUX_STATE
endif

# UL, look for iterate_dir on ‎fs/readdir.c
ifeq ($(shell grep -q "^int iterate_dir" $(srctree)/fs/readdir.c 2>/dev/null; echo $$?),0)
$(info -- KernelSU/compat: iterate_dir found!)
ccflags-y += -DKSU_HAS_ITERATE_DIR
endif

ifeq ($(shell grep -q "struct type_datum \*\*type_val_to_struct;" $(srctree)/security/selinux/ss/policydb.h; echo $$?),0)
ccflags-y += -DKSU_TYPE_VAL_TO_STRUCT
endif

# half-assed-backport from 5.1
ifeq ($(shell grep -q "struct type_datum \*\*type_val_to_struct_array;" $(srctree)/security/selinux/ss/policydb.h; echo $$?),0)
ccflags-y += -DKSU_TYPE_VAL_TO_STRUCT_ARRAY
endif

# branch link hook vfs_statx, this newer version uses struct filename
ifeq ($(shell grep "int vfs_statx" $(srctree)/fs/stat.c 2>/dev/null | grep -q "struct filename" 2>/dev/null; echo $$?),0)
# $(info -- KernelSU/compat: vfs_statx has struct filename argument!)
ccflags-y += -DKSU_HAS_VFS_STATX2
endif

# branch link hook, do_faccessat
ifeq ($(shell grep "long do_faccessat" $(srctree)/fs/open.c 2>/dev/null | grep -q "flags" 2>/dev/null; echo $$?),0)
# $(info -- KernelSU/compat: do_faccessat has flags argument!)
ccflags-y += -DKSU_HAS_FACCESSAT2
endif

# UL, look for read_iter on f_op struct
ifeq ($(shell grep -q "read_iter" $(srctree)/include/linux/fs.h 2>/dev/null; echo $$?),0)
$(info -- KernelSU/compat: f_op->read_iter found!)
ccflags-y += -DKSU_HAS_FOP_READ_ITER
endif

ccflags-y += $(call cc-option, -Wno-declaration-after-statement)
ccflags-y += $(call cc-option, -Wno-implicit-function-declaration)
ccflags-y += $(call cc-option, -Wno-missing-prototypes)
ccflags-y += $(call cc-option, -Wno-strict-prototypes)
ccflags-y += $(call cc-option, -Wno-int-conversion)
ccflags-y += $(call cc-option, -Wno-int-to-pointer-cast)
ccflags-y += $(call cc-option, -Wno-pointer-to-int-cast)
ccflags-y += $(call cc-option, -Wno-unused-variable)
ccflags-y += $(call cc-option, -Wno-unused-function)
ccflags-y += $(call cc-option, -Wno-unused-label)
ccflags-y += $(call cc-option, -Wno-format)
ccflags-y += $(call cc-option, -Wno-macro-redefined)
ccflags-y += $(call cc-option, -Wno-incompatible-pointer-types-discards-qualifiers)
ccflags-y += $(call cc-option, -Wno-discarded-qualifiers)
ccflags-y += $(call cc-option, -Wno-deprecated-octal-literals)
ccflags-y += $(call cc-option, -Wno-constant-logical-operand)
ccflags-y += $(call cc-option, -Wno-alloca)

# dont be too strict
CFLAGS_REMOVE_kernelsu.o += -Werror

# so we can see stack use atleast, as we disable all stack safety here
ccflags-y += $(call cc-option, -Wframe-larger-than=1024)

# to make sure we can use builtins
CFLAGS_REMOVE_kernelsu.o += -fno-builtin

# Os to O2, we dont care for anything else. O3 vs O2 codegen on hotpath is same.
ifeq ($(CONFIG_CC_OPTIMIZE_FOR_SIZE),y)
CFLAGS_REMOVE_kernelsu.o += -Oz
CFLAGS_REMOVE_kernelsu.o += -Os
ccflags-y += -O2
endif

# attempt to enable gnu11 up to gnu2y
# we skip gnu2x here due to its inconsistency
ccflags-y += $(call cc-option, -std=gnu11)
ccflags-y += $(call cc-option, -std=gnu17)
ccflags-y += $(call cc-option, -std=gnu23)
ccflags-y += $(call cc-option, -std=gnu2y)

#ifeq ($(shell $(CC) -v 2>&1 | grep -q 'clang'; echo $$?),0)
# $(info -- KernelSU/CC: clang!)
#endif

# always inline atomics
# clang and gcc CAN try to drop a runtime C11 atomics detector
# https://github.com/llvm/llvm-project/blob/main/llvm/test/CodeGen/AArch64/atomic-ops.ll
# however this is problematic to us as those cannot be linked to the kernel (e.g. __aarch64_cas4_acq, __aarch64_cas4_rel)
# so for LKM they just get plain ARMv8.0 atomics, not LSE / LSE2, even when the device is capable of LSE.
ifeq ($(CONFIG_ARM64),y)
ccflags-y += $(call cc-option, -mno-outline-atomics)
endif

# Optional: for LKM users, I recommend users to build it themselves with optimizations.
# you can get optimized codegen especially around atomics.
# hint: decode your own /proc/cpuinfo and check it here https://github.com/llvm/llvm-project/blob/main/llvm/lib/TargetParser/Host.cpp
# comment it out and put your cpu / arch here
# ccflags-y += -mcpu=cortex-a76 -mtune=cortex-a76

ifneq ($(CONFIG_KSU_DEBUG),y)
# strip, remove tracing / profiling
# comment out if proper backtrace is needed
ccflags-y += -g0 -fno-unwind-tables -fno-asynchronous-unwind-tables -fomit-frame-pointer
ccflags-y += $(call cc-option, -momit-leaf-frame-pointer)

# no profiling
CFLAGS_REMOVE_kernelsu.o += $(CC_FLAGS_FTRACE)
CFLAGS_REMOVE_kernelsu.o += -pg

# no need for stack init
CFLAGS_REMOVE_kernelsu.o += -ftrivial-auto-var-init=pattern
CFLAGS_REMOVE_kernelsu.o += -ftrivial-auto-var-init=zero
CFLAGS_REMOVE_kernelsu.o += -enable-trivial-auto-var-init-zero-knowing-it-will-be-removed-from-clang

# if cflags can be macro'd, this will be called 'TRUST_ME'
ccflags-y += -fno-stack-protector -fno-stack-check
CFLAGS_REMOVE_kernelsu.o += -fsanitize=shadow-call-stack
endif # CONFIG_KSU_DEBUG

# Native fallback targets matching the traditional out-of-tree build method
all:
	$(MAKE) -C $(KDIR) M=$(MDIR) modules
clean:
	$(MAKE) -C $(KDIR) M=$(MDIR) clean

## For susfs stuff ##
ifeq ($(shell test -e $(srctree)/fs/susfs.c; echo $$?),0)
$(eval SUSFS_VERSION=$(shell cat $(srctree)/include/linux/susfs.h | grep -E '^#define SUSFS_VERSION' | cut -d' ' -f3 | sed 's/"//g'))
$(info )
$(info -- SUSFS_VERSION: $(SUSFS_VERSION))
else
$(info -- You have not integrated susfs in your kernel yet.)
$(info -- Read: https://gitlab.com/simonpunk/susfs4ksu)
endif

# Keep a new line here!! Because someone may append config
