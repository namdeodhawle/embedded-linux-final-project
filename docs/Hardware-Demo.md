# Physical BeagleBone Black demo guide

**Important:** Host tests and host-demo recordings are not evidence of a physical BeagleBone test. Record this demonstration yourself on the actual Rev C board. Do not submit an illustrative video as hardware evidence.

## A. Deployment

1. Run the native tests, then build the Yocto image with `./build.sh`. Preserve the actual successful build output and the exact source commit ID.
2. Inspect the image artifacts:

   ```sh
   ls -lh build-bbb/tmp/deploy/images/beaglebone-yocto/
   ```

3. Identify the produced health-monitor image ending in `.wic`. Use GNOME Disks or another trusted disk image writing utility to restore that image to the **removable microSD card**.

   **This erases the selected device.** Back up the microSD card. Use `lsblk -o NAME,SIZE,MODEL,RM,MOUNTPOINT` before and after inserting the card to confirm the specific device. Never select the PC's system drive or eMMC. Do not erase the BeagleBone's eMMC to change boot order.

4. Power off the BeagleBone, insert the microSD card, connect Ethernet to a trusted local DHCP-enabled network, then use the board's USER/BOOT button while applying power (refer to the official manual for board-specific boot procedure). Keep any existing eMMC contents intact.
5. Use a serial console (3.3 V TTL, correct board pinout) or a locally configured SSH session. Confirm you are running the new Yocto image, not the previous Debian image on eMMC.

   On the board:

   ```sh
   tr -d '\000' </proc/device-tree/model; echo
   uname -m
   uname -r
   cat /etc/os-release
   ip -br addr
   systemctl is-enabled health-monitor.service
   systemctl is-active health-monitor.service
   ```

6. Allow at least five seconds for sampling. On the board run:

   ```sh
   health-client 127.0.0.1 9000
   tail -n 3 /var/lib/health-monitor/health.log
   ```

7. On the Ubuntu PC use the board's actual IP (not 127.0.0.1):

   ```sh
   make
   ./out/health-client BOARD_IP 9000
   ./scripts/demo-target.sh BOARD_IP
   ```

   Replace BOARD_IP with the real IP. The second script uses ordinary SSH authentication; do not share credentials or private keys. If SSH is unavailable, do the hardware identity, service and logging checks from the serial console and use the first client command from the PC. If DHCP is missing, ensure Ethernet link and DHCP server are available; inspect `networkctl status` and `systemctl status systemd-networkd` on the board. If the service fails, inspect `journalctl -u health-monitor.service -b`.

## B. Suggested real demo storyboard (3–4 minutes)

| Time | Show on camera or screen | What to explain in your own words |
| --- | --- | --- |
| 0:00–0:25 | Physical board, microSD, power and Ethernet cable | Project objective and selected hardware |
| 0:25–0:55 | Your repository, diagram and actual build command/output | Yocto machine configuration and custom layer |
| 0:55–1:25 | Board boot console, model, ARM architecture and OS | This confirms execution on the physical target |
| 1:25–2:05 | Network address and PC's C client querying the board twice | Metrics change over time; TCP returns JSON |
| 2:05–2:35 | Board log tail, service active/enabled | Periodic logging and automatic startup |
| 2:35–3:05 | Restart the service or reboot the board; confirm service and response recover | Record the actual test outcome, including any failure |
| 3:05–3:30 | GitHub issues, sprint progress and actual test evidence | Explain individual work, known limitations and future improvements |

Record with your preferred screen recorder/camera. Show the physical target clearly. Do not record the password or disclose sensitive network information; review and redact evidence as appropriate before making it public.

## C. Test evidence worksheet

Fill out only after performing each real test:

| Test | Observed result | Evidence link/commit |
| --- | --- | --- |
| BitBake target image build | Not yet verified | |
| Board model and ARM architecture | Not yet verified | |
| Custom Yocto OS boot | Not yet verified | |
| Ethernet connectivity | Not yet verified | |
| TCP query from PC | Not yet verified | |
| Logging on board | Not yet verified | |
| Automatic startup after reboot | Not yet verified | |
| Shutdown/restart | Not yet verified | |

Actual demo video URL: add after recording.
