# SM-T230 v0.1.0-pre.1 — Native Linux 4.19 on the Galaxy Tab 4 7.0 Wi-Fi

On my SM-T230, I ran an Alpine 3.22 ARMv7 desktop with all four Cortex-A7 cores active and hardware-accelerated OpenGL through Mesa etnaviv. This is a **source preview** for developers. The results below come from my revision 3 tablet running Linux 4.19.325-degaswifi+ build #6. Other Galaxy Tab 4 variants are untested.

## What you can download

The source ZIP contains the board patch against the Samsung Goya kernel, the tested configuration, CPU probes, an optional Wi-Fi diagnostic patch, build instructions and a sample boot trace. The README credits earlier SM-T230 work and the sibling SM-T110 port.

There is **no flashable image** in this release. The demo uses the internal Samsung KERNEL partition and an external microSD root filesystem. Inserting a card alone cannot start it. Removing the card will not restore Android. Earlier eMMC tuning and flush errors make recovery uncertain. A clean boot test, recovery test and firmware redistribution review are still pending.

## What worked

- **Four cores.** Early attempts brought all cores online and then lost kernel timekeeping. A shared counter, periodic tick and staged CPU startup allowed pinned workloads to run on each core. The supplied config starts with one core. See BUILD.md for the guarded startup sequence.
- **Graphics.** GLX reported direct, accelerated rendering on Vivante GC1000 rev 5037 with Mesa 25.1.9. OpenGL 2.0 and GLES 2.0 worked. Xorg used glamor with software fallbacks. Adjusting the LCD clock divider brought the 800 × 1280 panel to about 60.8 Hz measured from vertical blanks. This measures display refresh, not application FPS.
- **Early debugging.** Before serial was reliable, the bootloader framebuffer displayed milestones. A 48-entry ring kept recent events and an on-screen QR code exported a short trace. A Mac camera shortcut in Raycast copied the trace for analysis. A separate logger collected kernel and system health data.
- **Desktop.** Touch, speaker playback, rear camera preview and still capture worked. The personal TapTile demo included Home, Back, a running-app switcher with individual close buttons, resource readouts, volume boost to 125%, larger Firefox controls and a custom X11 swipe keyboard. Keyboard focus detection varied by field. The launcher, keyboard, desktop files, personal utilities and firmware are excluded.

## Browser test on 22 December

The 3-minute 22-second recording shows Firefox playing Sky News Live on YouTube. Around 00:22–00:38 playback buffers. An advertisement appears around 00:42, followed by the actual broadcast around 00:52. Quick settings appear around 01:27, then the per-window close control around 01:47. The quality menu shows an attempted change from 240p to 720p60. Fullscreen playback returns around 02:42. The recording establishes neither sustained 720p60 nor uninterrupted playback. Third-party footage is omitted.

## Known issues and next tests

- **Wi-Fi stalls under load.** At roughly five metres and −60 to −63 dBm, all 12 idle probes to the router returned. During a download only 6 of 18 large router probes returned, with delays up to 7.08 seconds. A small-packet follow-up lost 40%. Reconnecting allowed a 962 KiB Wikipedia transfer to finish. The stalls affect traffic outside Firefox too. The driver may overwrite shared SDIO register data during processing. This remains a hypothesis. Two test ramdisks also differ in firmware. See docs/wifi.md for controlled tests. The optional counters compiled as ARM objects and require a diagnostic kernel boot for validation. They do not fix packet loss.
- **Video decoding uses the CPU.** The CODA7542 experiment encountered unavailable SRAM and later a register conflict with GC320 at `0xd420d000`. Experimental boots showed white screens and coloured bars. I restored build #6. GPU rendering works independently of video decoding.
- **Display and power.** Rotation or a playback mode change can leave the display black. Deep suspend, reliable wake, frequency scaling and battery percentage accuracy remain unverified.
- **Other hardware.** Bluetooth pairing worked intermittently, with firmware and reconnection failures. Front camera operation on 4.19 and reliable audio/video recording still need confirmation. Earlier 3.10 camera results do not establish 4.19 support.

Treat this as experimental board bring-up code. Keep personal data off test devices and review diagnostic output before sharing it.
