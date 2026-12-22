# Building the SM-T230 kernel source preview

Use a Linux host with Git, an ARM hard-float cross compiler, make, flex, bison, libssl development headers and bc. Start in the extracted directory. Verify the files with `sha256sum -c SHA256SUMS` before cloning.

```sh
git clone https://github.com/samsung-goya/android_kernel_samsung_goyawifi.git linux
git -C linux checkout --detach fff6a2c04d4d8d19cb189ecb8eef61d17c5cfac8
git -C linux apply --index ../kernel/degaswifi.patch
git -C linux write-tree
```

The expected Git tree is `897fe53ca98ce53dbe206873662f1bb49c070d10`. Applying the patch to the local upstream reference reproduced this tree. The original build used commit `f1f1c5b401db4d6e5d3c1708e455b5cfbb349cb3`.

```sh
cp kernel/kernel.config linux/.config
make -C linux ARCH=arm CROSS_COMPILE=arm-linux-gnueabihf- olddefconfig
make -C linux ARCH=arm CROSS_COMPILE=arm-linux-gnueabihf- -j4 zImage pxa1088-samsung-degaswifi.dtb
```

Check the tree ID before building. The outputs under `linux/arch/arm/boot/` are a kernel and a device tree. They lack the boot ramdisk, firmware, Samsung packaging and desktop filesystem. Do not flash either file directly. The tree comparison verifies source identity only. A fresh build from this archive still needs a hardware test.

## Optional diagnostics

Check the Wi-Fi instrumentation against the patched source with `git -C linux apply --check ../diagnostics/wifi-counters.patch`. Read [the testing plan](docs/wifi.md) before changing the baseline.

The config starts CPU0 alone with `maxcpus=1 nohz=off`. The reference script in `tools/smp/` requires the original demo layout, native probes and exact tested kernel build strings. It brings up one core per second, checks clocks and workloads, then repeats checks after 30 seconds. A failed attempt can leave a pending marker to prevent retries. A rebuild will normally fail the version guard. Preserve the guard until timing has been independently validated.

The kernel license and syscall exception are in `kernel/`. Preserve upstream file notices, including the QR encoder notice. Review kernel debugging interfaces before using this code on any system containing private data.
