# ⚡ Kujang Kernel

[![Telegram](https://img.shields.io/badge/Telegram-Kujang%20Project-2AABEE?logo=telegram&logoColor=white)](https://t.me/kujang_project)
[![Build](https://github.com/Kujang-Kernel/Kujang_Kernel_Sweet/actions/workflows/Kujang_Beta.yml/badge.svg?branch=Kujang_Beta)](https://github.com/Kujang-Kernel/Kujang_Kernel_Sweet/actions/workflows/Kujang_Beta.yml)

Custom kernel for **Redmi Note 10 Pro** (`sweet` / `sweetin`, M2101K6G) — Snapdragon 732G / **SM7150**, Android **11–17**.
Based on **Strixotic-personal** on the **Linux 4.14.357** tree.

## Current status

| Item | Value |
| --- | --- |
| Kernel version | `4.14.357-Kujang-X` |
| Toolchain | Neutron Clang `10032024` (**Clang 19**) + greenforce-project GCC |
| Defconfig | `arch/arm64/configs/vendor/sweet_defconfig` |
| SUSFS | **v2.4.0 full** (uid-filter), synced to 13 active branches |
| KernelSU | self-maintained 106-file snapshot, eight managers — source: `Kujang-Kernel/Kujang-KernelSU-SUSFS` |
| FinaSU reporting | pinned, not published here |
| Turbo charging | `K6_CHARGE` + Spiteful `cp_qc30` — in `kujang_susfs_full` and `kujang_miui` |

## Features

- **Kprofiles** — toggle via `/sys/kernel/kprofiles/kp_mode`; `0/1/2` → `schedutil` (ROM), `3` → `vorpal` + gaming mode; screen-off → `powersave`.
- **90 Hz DTBO** — selector inside the flashable ZIP via volume keys in recovery. The color fix is **still on the test branch `kujang_90hz`**, not propagated yet.
- **KernelSU / NoMount** — builds produce both `KSU-AOSP` and `Non-KSU` variants.
- **AnyKernel3** from [Kujang-Kernel/Anykernel3](https://github.com/Kujang-Kernel/Anykernel3) (branch `Kujang-Kernel`).
- **SSC sensors** — fix for AOSP A11/12/13 is being tested on branch `kujang_ssc_test`.

## Build

Workflow: `.github/workflows/Kujang_Beta.yml` (manual `workflow_dispatch`).
Output: `Kujang-X_<variant>-<branch>-<timestamp>.zip`.

## Flash

Flash the AnyKernel3 ZIP from recovery. For the first test, choose **stock** DTBO (not 90 Hz).

## Distribution & community

- Download: [SourceForge / Kujang Project](https://sourceforge.net/projects/kujang-project/files/Kernel%20Sweet/) — **manual upload**.
- Changelog and live tracker: Telegram group **Ngacapruk**; discussion: [@kujang_project](https://t.me/kujang_project).

## 6.1 port (experimental, separate repo)

`Kujang-Kernel/Kujang-6.1` — GKI 6.1.182. Panel, touch, audio, thermal, WiFi and BT compile successfully, but it **does not boot yet** (stuck at splashscreen). Not a daily-driver build.

## Credits

- **Strixotic-personal** — base kernel
- **osm0sis** — AnyKernel3
- **Dakkshesh** — Kprofiles
- **@MasMasBertelur** — contributions and support
- **@slipzsix** — contributions and support
- **Qualcomm / Xiaomi / LineageOS** — upstream kernel sources
