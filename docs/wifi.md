# SM-T230 Wi-Fi driver review • 22 December 2026

## What the tests established

At five meters, signal rose to about −60 to −63 dBm. The idle tablet received 12/12 replies each from its gateway and an internet host. During a Wikipedia transfer only 6/18 large gateway probes and 7/18 small external probes returned. The gateway's maximum observed delay was 7.08 seconds. A small-packet gateway test then lost 40%. After reassociation, 10/15 small gateway probes returned and the 962 KiB download completed. Power save was off. The path to the local router stalls independently of Firefox. These tests do not isolate the AP, interference, firmware, driver or host.

## Source and artifacts

Reviewed the 4.19.325 build #6 tree wt-periodic (HEAD f1f1c5b40), kbuild-t230-periodic and the verified recovery image 004306458d1789d2a3430a2ff40c2729fede0c8390e4be68312e736c05e73c47. The Xfce candidate is a different ramdisk.

* The board DTS names SD8887, four-bit SDIO, 26 MHz maximum, 52 MHz assigned parent and 15 delay cycles. Confirm the live SDIO function reports 02df:9135 before modifying chip-specific behavior. The handoff's SD8777 answer conflicts with the original hardware record and firmware. The driver binds by SDIO ID.
* Under drivers/net/wireless/marvell/mwifiex, sdio.h:480–503 disables multi-port aggregation and extended scans for SD8777. The SD8887 table at 581 enables extended scans and permits aggregation of up to 16 ports. Do not copy the SD8777 descriptor format. The aggr_ctrl module setting is for USB.
* Both mwifiex and btmrvl request mrvl/sd8887_uapsta.bin. The recovery initramfs default is the original test variant (645784 bytes, d53c12442aa875983bfdb9f4518736a5894326062111115fb24435eda65bdb5b). The private Xfce candidate's boot image uses the recovery image's .A2 variant at the default path (616840 bytes, 5ee2f2e654772044929729730ca2089f34005dfd7e70fe0dea9014b4514345f8). Calibration files match. File identity alone does not establish which firmware was running or which variant is better. Resolve the packaging difference before release testing.

## Driver lead

In sdio.c:858–948 and 996–1000 the IRQ path and a delayed worker both read 1024 bytes into card->mp_regs. The worker starts after 10 ms and schedules itself every 20 ms for up to 180000 runs, nominally at least an hour of scheduled polling. Both paths use the MMC host lock for the transfer. The deferred consumer at 1591–1744 takes int_lock for the status flags but uses the shared buffer later for lengths and bitmaps. A read can replace the snapshot during processing. This is a timing hypothesis. The earlier 3.10 vendor driver analysis cannot establish a 4.19 cause.

## Diagnostic patch and test order

[wifi-counters.patch](../diagnostics/wifi-counters.patch) applies cleanly to the reviewed tree. All three modified ARM objects compiled using build #6 compiler settings. Both baseline and patched builds emit the existing mixed declaration and unused helper warnings in sdio.c. No full kernel link, flash or runtime test. Counters are global for this single-radio device. Sampling changes timing.

1. With no upload in progress, compare repeated identical file transfers against the same LAN endpoint and gateway pings, using identical ping sizes at idle and under load. Compare another device on that AP. Keep the firmware, channel, location and power policy fixed. Compare before and after the polling window. Check actual counter deltas to establish when polling ends.
2. On a separately prepared diagnostic boot, read /sys/module/mwifiex/parameters/rx_{bad_header,bad_length,old_seq,duplicate} and /sys/module/mwifiex_sdio/parameters/{sdio_read_err,sdio_write_err,sdio_bad_aggregate,sdio_bad_len,reg_reads,reg_pending,reg_worker_overlap,poll_nonzero,irq_nonzero}. Record deltas over each run. These counters do not cover every network-stack drop. reg_worker_overlap counts reads started during the worker, not proof of corrupt data. reg_pending counts reads starting with unconsumed status. poll_nonzero counts polling reads that found status and does not count idle polls.
3. If overlap coincides with invalid lengths, compare a separate build using synchronized register snapshots. If aggregate errors dominate, test RX multi-port aggregation disabled alone. Do not change clocks, firmware and aggregation together. Retain the recovery image.
