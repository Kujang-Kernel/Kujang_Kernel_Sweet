# ⚡ Kujang Kernel

[![Telegram](https://img.shields.io/badge/Telegram-Kujang%20Project-2AABEE?logo=telegram&logoColor=white)](https://t.me/kujang_project)
[![Build](https://github.com/Kujang-Kernel/Kujang_Kernel_Sweet/actions/workflows/Kujang_Beta.yml/badge.svg?branch=Kujang_Beta)](https://github.com/Kujang-Kernel/Kujang_Kernel_Sweet/actions/workflows/Kujang_Beta.yml)

Custom kernel untuk **Redmi Note 10 Pro** (`sweet` / `sweetin`, M2101K6G) — Snapdragon 732G / **SM7150**, Android **11–17**.
Berdasarkan **Strixotic-personal** di tree **Linux 4.14.357**.

## Status saat ini

| Item | Nilai |
| --- | --- |
| Versi kernel | `4.14.357-Kujang-X` |
| Toolchain build | Neutron Clang `10032024` (**Clang 19**) + GCC greenforce-project |
| Defconfig | `arch/arm64/configs/vendor/sweet_defconfig` |
| SUSFS | **v2.4.0 full** (uid-filter), sudah di 13 branch aktif |
| KSU | snapshot mandiri 106 file, dukungan 8 manager — sumber: `Kujang-Kernel/Kujang-KernelSU-SUSFS` |
| Reporting FinaSU | dipin, tidak dipublikasikan di sini |
| Turbo charging | `K6_CHARGE` + `cp_qc30` Spiteful — ada di `kujang_susfs_full` & `kujang_miui` |

## Fitur

- **Kprofiles** — toggle via `/sys/kernel/kprofiles/kp_mode`; `0/1/2` → `schedutil` (ROM), `3` → `vorpal` + gaming mode; layar mati → `powersave`.
- **90 Hz DTBO** — pemilih di ZIP via volume key di recovery. Perbaikan warna **masih di branch uji `kujang_90hz`**, belum dipropagasi.
- **KernelSU / NoMount** — build menghasilkan varian `KSU-AOSP` dan `Non-KSU`.
- **AnyKernel3** dari [Kujang-Kernel/Anykernel3](https://github.com/Kujang-Kernel/Anykernel3) (branch `Kujang-Kernel`).
- **Sensor SSC** — perbaikan untuk AOSP A11/12/13 sedang diuji di branch `kujang_ssc_test`.

## Build

Workflow: `.github/workflows/Kujang_Beta.yml` (manual `workflow_dispatch`).
Output: `Kujang-X_<variant>-<branch>-<timestamp>.zip`.

## Flash

Flash ZIP AnyKernel3 dari recovery. Untuk uji pertama, pilih DTBO **stock** (bukan 90 Hz).

## Distribusi & komunikasi

- Download: [SourceForge / Kujang Project](https://sourceforge.net/projects/kujang-project/files/Kernel%20Sweet/) — **upload manual**.
- Changelog & live tracker: grup Telegram **Ngacapruk**; diskusi: [@kujang_project](https://t.me/kujang_project).

## Port 6.1 (eksperimen, terpisah)

`Kujang-Kernel/Kujang-6.1` — GKI 6.1.182, panel/touch/audio/thermal/WiFi/BT sudah ter-compile, tapi **belum boot** (mentok splashscreen). Bukan build harian.

## Credits

- **Strixotic-personal** — base kernel
- **osm0sis** — AnyKernel3
- **Dakkshesh** — Kprofiles
- **@MasMasBertelur** — kontribusi & dukungan
- **@slipzsix** — kontribusi & dukungan
- **Qualcomm / Xiaomi / LineageOS** — upstream kernel sources
