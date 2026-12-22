# Native Linux on the Samsung Galaxy Tab 4 7.0 Wi-Fi

I brought up Linux 4.19.325 on the **SM-T230** (degaswifi, board revision 3, Marvell PXA1088). All four Cortex-A7 cores came online and ran pinned workloads. The tablet runs an Alpine ARMv7 desktop on X11 with hardware-accelerated 3D.

## Watch the tablet in action

- [Director’s Cut · 2m 15s](https://github.com/am-LLM/sm-t230-linux/releases/download/v0.1.0-pre.1/SM-T230-Directors-Cut-v3.mp4) — How I brought up Linux and debugged early boot with QR codes.
- [Hands-On · 1m 31s](https://github.com/am-LLM/sm-t230-linux/releases/download/v0.1.0-pre.1/SM-T230-Hands-On.mp4) — Accelerated graphics, TapTile and the system monitor.
- [YouTube Live · 1m 53s](https://github.com/am-LLM/sm-t230-linux/releases/download/v0.1.0-pre.1/SM-T230-YouTube-Live-0450.mp4) — Firefox playback over Wi-Fi, including stalls and a fullscreen test.

These MP4 downloads show my development tablet. TapTile and the custom keyboard are personal demos outside the source release.

To the best of my knowledge, this is the first publicly documented SM-T230 running native desktop Linux 4.19 with all four cores active and accelerated 3D through Mesa etnaviv. If you have an earlier example on this model, please open an issue with a build or project link.

## The screen became the boot console

The bootloader left a framebuffer available before the serial console was reliable. I used that memory to display kernel milestones and kept a 48-entry history in RAM. A QR code on the display carries a bounded snapshot of recent events. Scanning it with the Mac camera puts the trace on the clipboard through a Raycast utility. The development logger separately records kernel messages and system health.

Reconstructed example using the kernel encoder, newest event first. [Read the sample trace](docs/boot-sample.txt). Review real traces for private information before sharing. The Mac utility and system logger are separate development tools.

<img src="docs/boot-sample.png" width="300" alt="QR code for the sample boot trace">

## Results on my tablet

| Component | Observation |
| --- | --- |
| CPU | Four cores tested individually after staged startup with a shared counter and periodic tick |
| Graphics | Vivante GC1000 revision 5037, Mesa 25.1.9, OpenGL 2.0 and GLES 2.0. GLX reported direct rendering and acceleration |
| Display | About 60.8 Hz measured from vertical blanks. Application frame rate varies |
| Desktop | Touch, speaker output, rear camera preview and stills demonstrated |
| Network | 2.4 GHz Wi-Fi works intermittently. Bluetooth reconnection remains unreliable |
| Browser | Firefox loaded YouTube. Playback can stall. The CPU decodes video |
| Hardware video | Experimental CODA initialization failed on SRAM availability and an overlapping register range. I restored the working kernel |

## Scope

This source preview includes the board patch, kernel configuration, SMP probes and optional Wi-Fi counters. See [release notes](RELEASE_NOTES.md), [build instructions](BUILD.md) and [Wi-Fi investigation](docs/wifi.md). It contains no installation images or flashing instructions. The demo uses an internal boot partition and a microSD root filesystem. A stock tablet cannot boot it by inserting a card alone. The Xfce and Matchbox test images still need a clean physical boot test. TapTile and my swipe keyboard are personal demos and are excluded from distribution.

## Related work and credits

The [earlier postmarketOS device work](https://gitlab.com/postmarketOS/pmaports/-/merge_requests/4767) covers the SM-T230. The [Samsung Goya kernel project](https://github.com/samsung-goya/android_kernel_samsung_goyawifi) documents Linux 4.19 and GC1000 support on the related SM-T110.

Thanks to the Linux, Mesa etnaviv, Alpine, X.Org and Xfce contributors, the Samsung device porting community and [Project Nayuki](https://www.nayuki.io/page/qr-code-generator-library) for the QR encoder. Personal launcher references include [ztMETRO by Zerone Laboratories](https://github.com/Zerone-Laboratories/ztOS/tree/61b902b/ztmetro), [Omalauncher by Simon Schubert](https://github.com/SimonSchubert/omalauncher/tree/1d026c7) and the Omarchy Widgets contributors. I used AI tools during development and debugging.
