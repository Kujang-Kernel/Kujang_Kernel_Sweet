# Quirks / Adaptations
## differences

### C-style
- GNU23, but written in a way compatible to GNU17/GNU11 compilers.
- pointer-heavy. assumes little endian on everything.
- metaprogramming is actually happening: compile-time overloading/reflection/contracts, RAII-like cleanup, template-like type trickery
- compat and backports are also done through that metaprogramming (mostly redefinitions)
- heavy use of compiler attributes / builtins, this is intended.
- minimum is GCC 4.9 / Clang 9

### build system
- unity build, single unit
- causes heavy inlining (high stack overflow risk)
- ensure inlining control (inline, noinline attributes)
- stack safety is disabled
- redefines str/mem fn's to builtins

### hooking
- wired up for aarch64 and armeabi, k3.0 ~ mainline (7.2 as of current)
- prefer syscalls and LSM always
- syscall table hooking is implemented
- ARM64 'branch-link', callsite inline hooking support for sucompat and 6.8+ LSM.
- real-deal-but-brittle kallsyms bruteforcer to hunt ksyms.
- manual hooking is still supported and will be kept forever.

### sucompat
- tweaked for downstream
- simd-like, last word first, per word compare
- sucompat gate is tweaked too

### LSM framework
- pure function pointer on sub 6.8
- 3.x LSM scans the whole kernel to hunt for selinux_ops.
- 4.2 ~ 6.8 relies on first list member hijack.
- 6.8+ LSM relies on branch link hooking. ARM64 only.
- manual hooking also available.
#### task_fix_setuid LSM
- upstream was on this before
- for seccomp disabling and umount feature
- we don't have seccomp filter caching
- we just disable seccomp on setuid LSM
- we also reuse this seccomp status as sucompat gate
- we do this regardless of kernel version
#### pkg_observer is on inode_rename LSM
- upstream was on this before
- this is faster, we filter uid
- we dont watch a full folder for shit
- throne_tracker's first run is synchronous by default due to FDE/FBEv1
- kthreaded on successive runs
#### security_file_permission LSM
- we use this to avoid hooking sys_read for manual hooks
- after all we just need file pointer
- however if theres syscall table hook, we hook it on there instead
- we also use this for "second stage apply" instead of execve_ksud

### selinux_hide
- we have a thin implementation downstream
- no kallsyms reliance, we hunt file operations instead, we try to keep this if possible.

### safe mode
- the implementation accepts 3x VOLUME_UP or 3x VOLUME_DOWN to trigger safemode
- we have a dedicated input handler for this
- this will be disabled once ksud runs on_post_fs_data / ksu_is_safe_mode
- if theres no ksud to call it, it will disable itself 30s after init.rc load
- this should be enough allowance time from init.rc to post-fs-data

### kthreads
- theres a lot of these on the codebase even for mundane tasks
- turning off hooks, watchdogs, garbage collection basically

## 'We need to see the compiler as an enemy' section.
- constexpr is broken on clang <19 even on -std=gnu23. IR generation fails.
- gcc 4.9 has issues on casted designated init. [related](https://github.com/torvalds/linux/commit/e8c07082a810fbb9db303a2b66b66b8d7e588b53)
- some have autistic inlining which will oom compilation for \__attribute\_\_((flatten)) (e.g. sultan). avoid.
- some kernel+compiler combo reads \__attribute\_\_((cold, noinline)) as __init, which evicts our fn. avoid.
- static_assert on fn ptr (e.g. static_assert(!!&fn);) on clang <14? fails. compiler thinks it has to prove constness, it works like assert(!!\__builtin_constant_p(fn)) NOT assert(__builtin_constant_p(!!fn))
- static initialization on fn ptr w/ _Generic fails compilation on custom clang 17~20 (e.g. neutron 17), workaround is to declare as nullptr and then init before use. codegen is same.




## Selective port audit — 18 Des 2026 (OpenCode)

- Upstream tiann main: `6f02d301` (15 Des), tag terbaru `v3.3.2` / versionCode `32767`, UAPI masih **7**.
- Commit kernel terbaru (`6f02d301` — pisahkan KSU mark dari `TIF_SYSCALL_TRACEPOINT`) **tidak diterapkan**: menyentuh `hook/tp_marker.c/.h`, `hook/syscall_hook_manager.c`, `hook/syscall_event_bridge.c`, yang **tidak ada** di snapshot 4.14 106-file kita (driver memakai syscall-table / branch-link hook).
- Audit per-file: 64 file bernama sama antara upstream `kernel/` dan `drivers/kernelsu/`, hanya 4 yang identik; selisih selebihnya adalah SUSFS glue + struktur lama. Full swap sudah terbukti gagal di SELinux 4.14 (`struct selinux_state.policy`) pada 14 Des.
- Fix penting v3.3.2 (UID policy/UAPI 7, init.rc bind-mount, SELinux hide parsing, file ref balance, symbol lookup) **sudah ada** di snapshot produksi sesuai audit 9–14 Des.
- **Kesimpulan: tidak ada patch selective yang aman & belum hadir untuk 4.14 saat ini.** Driver produksi sengaja tidak diubah.
- Branch ini dipakai hanya untuk baseline build verifikasi `v2.4.1-33602` bertanggal 18 Des. Produksi tetap `no_kprofil` / `kujang_susfs_full` / `Kujang-X-Personal` / `kujang_miui`.
