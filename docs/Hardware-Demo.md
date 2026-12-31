# Final Linux image generation, board testing and demonstration

## 1. Prepare the Ubuntu host

Official reference: [Yocto 4.0.17 system requirements and documentation](https://docs.yoctoproject.org/4.0.17/). Ubuntu 20.04 is listed for this release. The reference build example recommends substantial disk capacity (90 GB) and can run on an 8 GB host; actual requirements and build time vary. Use a native/VM Linux filesystem, not an NTFS shared folder. Reserve at least 90 GiB and preferably more.

```sh
# Ordinary user, inside your project repo
./scripts/sprint3-verify.sh
./scripts/install-host-deps.sh
./bootstrap.sh
./scripts/sprint1-host-check.sh
./scripts/sprint3-build.sh
```

The first BitBake build clones pinned Poky (yocto-4.0.17), configures `beaglebone-yocto`, adds the layer and prompts for a unique root-console password. Do not use your GitHub password. It stores only an escaped hash in the ignored build config; never publish that file, the image, or unreviewed logs. The wrapper records host, source commit/status, Poky commit and deployment provenance. It requires a real interactive terminal for the first build. Ensure the project commit is clean before building.

Output folder:
```sh
ls -lh build-bbb/tmp/deploy/images/beaglebone-yocto/
./scripts/sprint3-image-evidence.sh
```

Find the verified `.wic` and matching `.manifest`. The script verifies package presence and reports both SHA-256 checksums. Save the actual successful log in private `local-evidence/`, review/redact sensitive data, and copy suitable portions to `docs/evidence/` for publication. If multiple candidates are detected, match the image/manifest from the **same** successful BitBake run; do not flash an unrelated artifact. If an old build folder exists, verify effective image settings; use a fresh build directory only if needed, preserving existing evidence.

If BitBake fails, inspect the first ERROR and corresponding task log rather than deleting the entire cache. Check disk, release, networking, and recipe paths. Re-run after correction; no success is recorded until BitBake exits successfully.

## 2. Flash the microSD and boot

**Flashing completely erases the selected removable device.** Back up that card and disconnect unnecessary storage. Do not flash the system drive or on-board eMMC.

```sh
lsblk -o NAME,SIZE,MODEL,RM,MOUNTPOINT
```

Run before/after inserting a microSD (8–16 GB or larger recommended, depending on actual image size). Identify exact device, verify capacity and removable status; use GNOME Disks → selected removable card → Restore Disk Image → select the verified `.wic`. Confirm selected disk before proceeding. Safely eject once complete. Do not manually erase eMMC.

1. Turn off the BeagleBone and disconnect power.
2. Insert the microSD; connect Ethernet to trusted private DHCP-enabled network and the PC to the same LAN.
3. Hold USER/BOOT while applying power as described in [the official board manual](https://docs.beagleboard.org/boards/beaglebone/black/ch04.html).
4. Use the debug serial UART (3.3 V TTL adapter only, correct pinout, 115200 8N1) or a supported local console/display/keyboard. Do not connect a 5 V or RS-232 signal to the board. In a terminal emulator, enable session logging on the PC, but begin the captured session only after entering credentials.
5. Log in at the local console as root using the password chosen during build. The current image removes passwordless/debug features and does not enable SSH; do not expose root SSH. If the board has no usable local console or adapter, obtain the correct adapter, not an insecure passwordless workaround.

## 3. First hardware acceptance

At the board console:
```sh
date -u
cat /etc/os-release
tr -d '\000' </proc/device-tree/model; echo
uname -m
cat /proc/cmdline
ls /sys/block
ip -4 addr show
health-target-accept
```

Expected: physical BeagleBone Black model, ARM architecture, Poky OS, installed binaries, `health-monitor.service` enabled and active, current timestamped status, production log within fixed bound, and isolated forced rotation test passing using temporary port 19091 / 256-byte files. Verify the shown OS/root filesystem and SD boot source with the boot console; avoid claiming a run on old Debian/eMMC firmware. Production service normally uses port 9000 and logs to `/var/lib/health-monitor/health.log` with 65,536-byte active and rotated files.

If the clock is plainly wrong, set the correct current UTC using your approved local time source before collecting acceptance evidence; document it. Inspect actual Ethernet link and IP with:
```sh
systemctl status systemd-networkd --no-pager
networkctl status
ip -4 addr show
```
If needed, set up DHCP on the lab LAN rather than exposing the device to the Internet. Record the board's actual IPv4. Do not expose TCP 9000 publicly; this protocol is not authenticated or encrypted.

On the PC:
```sh
make all
./scripts/sprint3-accept.sh BOARD_IPV4 before
```
Replace BOARD_IPV4 with actual private LAN address, not localhost or a public IP. The script captures two JSON responses seven seconds apart and checks valid finite metric ranges plus increasing uptime and timestamps. Independently preserve the board console's identity, Boot ID and MainPID. PC script is not proof of board identity by itself.

## 4. Service restart and board reboot

On the board, perform:
```sh
systemctl restart health-monitor.service
health-target-accept
```
On PC:
```sh
./scripts/sprint3-accept.sh BOARD_IPV4 after-restart
```
Compare Boot ID unchanged, MainPID normally different, service enabled/active, and valid responses.

Now reboot safely:
```sh
sync
systemctl reboot
```
If reboot returns to old eMMC OS, do not erase it. Power off normally when possible, use the board BOOT button during a power cycle to select microSD again. Verify board boots the custom OS. Relogin, check actual IP (DHCP may change) and run `health-target-accept`. On PC:
```sh
./scripts/sprint3-accept.sh BOARD_IPV4 after-reboot
```
Confirm different Boot ID, auto-started service without manual start, working network response, log present and bounded, and actual image identity. Record any unexpected result rather than marking it passed.

## 5. Troubleshooting

| Symptom | Check |
|---|---|
| Build lacks Wic/manifest | Check BitBake success; machine and image recipe; list deploy artifacts. |
| No board boot | Check verified image checksum, SD health, proper power, BOOT procedure and serial output. |
| Wrong OS | Confirm SD boot and custom image; do not erase eMMC. |
| No DHCP address | Check link/cable/router DHCP and systemd-networkd journal. |
| No TCP response | Check board IP, service state, firewall in PC/lab, `ss -lnt` on board and `journalctl -u health-monitor.service -b`. Do not open public firewall ports. |
| Failed log test | Check `StateDirectory`, `healthmon` ownership, free space, and service journal. |
| Time not progressing/incorrect | Verify actual board clock and wait for a new 5-second sample. |

## 6. Real demonstration video (suggested 3–4 minutes; optional supporting evidence under supplied Sprint 3 rubric)

| Time | Show actual evidence / explain |
|---|---|
| 0:00–0:25 | Physical board, microSD, power and Ethernet, project objective |
| 0:25–0:55 | Repository, architecture, actual successful BitBake and image SHA-256 |
| 0:55–1:25 | Actual serial console: model, ARM architecture, OS, IP and boot ID |
| 1:25–2:05 | PC queries real target twice; explain CPU/RAM/uptime JSON |
| 2:05–2:35 | Board logs, forced rotation test, service enabled and active |
| 2:35–3:05 | Actual restart and reboot evidence, auto-start and remote query |
| 3:05–3:30 | GitHub issue status, evidence and known limitations |

Record with your own camera/screen recorder. You may record a genuine lengthy build/reboot separately and show the actual resulting output; never substitute host-only footage for board execution or fabricate successful results. Do not display passwords or unnecessary sensitive network data. Review video and evidence before publishing. Submit only accessible links required by the course.

Fill [FINAL_EVIDENCE.md](FINAL_EVIDENCE.md) and link the actual artifacts/evidence and demo URL.
