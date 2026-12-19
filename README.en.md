# ShinyOS ✦

[Português](README.md) • **English**

An independent Linux distro built from scratch, with KDE Plasma and a friendly face.

![ShinyOS with KDE Plasma](docs/screenshot.png)

ShinyOS isn't based on any other distro. It brings together:

- the Linux kernel and BusyBox, compiled right here;
- a small BSD-style base system (`/etc/rc.conf` + `/etc/rc.d`);
- **Nix** for installing software, and the **KDE Plasma 6** desktop.

It carries on **LunairOS**, a friend's distro that was discontinued. Thank you for the foundation. 💜

**Current release:** 0.3.0 "Sparkle"

---

## Highlights

- 🐧 **Linux kernel 7.3**
- 🖥️ **KDE Plasma 6** (Wayland) with Dolphin, Konsole, Kate, Okular, Gwenview, Firefox and the Oxygen theme
- 📶 **Wi-Fi** through the `wifi` command, with WPA2 and WPA3. Works with Intel, Realtek, MediaTek, Atheros and Broadcom cards
- 🔐 **sudo** for administrators (the `wheel` group)
- 📦 **100k+ programs** through Nix: `pkg install htop`
- 💿 **Graphical installer** (in Portuguese), inside the live KDE session:
  - pick the keyboard, disk, user and time zone with the mouse;
  - copies KDE from the USB stick: **no internet needed**;
  - works on **UEFI and BIOS** machines.
- ⚙️ **`shiny` menu** for Wi-Fi, users, passwords, network, keyboard, time zone, services and packages
- 🛟 **ext4 disk**, checked automatically on every boot
- 🌙 **Live mode with KDE Plasma**: try it from a USB stick without installing anything

## Installing

1. Download the ISO from [BuzzHeavier](https://buzzheavier.com/g41tp70i6e8a) (single file) or from the GitHub release in 2 parts (see [iso/ISO.md](iso/ISO.md)), or build it (see below).
2. Write it to a USB stick. **Double-check `/dev/sdX`**: the chosen disk gets erased.

   ```sh
   sudo dd if=ShinyOS-Sparkle-0.3.0.iso of=/dev/sdX bs=4M status=progress conv=fsync
   ```

3. Boot from the stick. KDE Plasma starts by itself, with the installer open.
4. Follow the installer's steps (if you close it, use the **Instalar a ShinyOS** icon on the desktop).
5. At the end, click **Reiniciar agora** and remove the stick.
6. Reboot and log in with your user. KDE Plasma starts by itself.

**Requirements:**
- 64-bit (x86_64);
- 4 GB of RAM;
- 20 GB of disk;
- a USB stick of 4 GB or more.

It supports 8th-gen and newer Intel laptops, such as the **Lenovo IdeaPad S145 (2019, i5-8265U)**: I2C touchpad, Realtek/Intel/Qualcomm Wi-Fi, sound, webcam, card reader, Fn keys and battery saving.

## Using it

| I want to… | Command |
| --- | --- |
| Open the settings menu | `shiny` |
| Connect to Wi-Fi | `wifi` |
| Install a program | `pkg install vlc` |
| Search, list or remove programs | `pkg search editor` · `pkg list` · `pkg remove vlc` |
| Run something as administrator | `sudo command` |
| Install KDE later | `sudo shiny-desktop install` |
| Start KDE by hand | `shiny-session` |
| Show system info | `shinyfetch` |
| List and control services | `service -l` · `sudo service wifi restart` |
| Power off or reboot | `poweroff` · `reboot` |

System settings live in `/etc/rc.conf`, BSD-style:

```sh
hostname="brilho"
keymap="br-abnt2"
timezone="America/Sao_Paulo"
wifi_enable="YES"
desktop_autostart="YES"
```

## Known limitations

- There's no graphical login screen: Plasma starts when you log in on `tty1`.
- **NVIDIA** GPUs use the proprietary 580 (legacy) driver, from the GTX 750 and GTX 900 series to RTX 40, including the MX110/MX250 laptop chips. RTX 50 cards don't work yet. On Intel + NVIDIA laptops the screen stays on Intel and you run a program on NVIDIA with `prime-run program`.
- Enterprise Wi-Fi (eduroam) must be configured by hand.
- Bluetooth doesn't work yet.
- So far it has only been tested in virtual machines. Reports from real hardware are very welcome!

---

## Building

No root needed. First install the dependencies:

```sh
make install-deps-arch     # Arch, CachyOS, Manjaro
make install-deps-debian   # Debian, Ubuntu, Mint
```

Then:

```sh
make release
```

This downloads and compiles the kernel, BusyBox, sudo, wpa_supplicant and the rest of the base system, It also builds KDE Plasma with Nix without installing Nix on your machine (it runs isolated with `bwrap`, in `build/nixroot`; about 6 GB, 3 GB download). The result is `build/ShinyOS-Sparkle-0.3.0.iso`. Every download is SHA-256 checked. The first build takes a while; later builds are quick.

### Testing in QEMU

```sh
make run            # live mode, BIOS
make run-uefi       # live mode, UEFI
make run-install    # live + a 20 GB virtual disk, to try the installer
make run-disk       # boot the installed virtual disk
```

The VM gets 4 GB of memory (KDE needs it). To change it: `make run QEMU_MEM=6G`.

### Project layout

```text
configs/      kernel and BusyBox configs (+ ShinyOS fragments)
kernel/       Linux kernel build
busybox/      BusyBox build (static, musl)
ports/        sudo, wpa_supplicant (+OpenSSL, libnl), e2fsprogs and firmware
userland/     ShinyOS programs: shinyfetch, shiny-install, shiny-efiboot
rootfs/       system files: /etc, rc.d, menus, Nix, desktop setup and the graphical installer
initramfs/    the boot /init (live mode and installed system)
iso/          GRUB and ISO generation
scripts/      build helper scripts (mknix.sh builds the /nix with KDE)
```

## Roadmap

- [x] Installable terminal system (UEFI and BIOS)
- [x] Package manager (`pkg`, on top of Nix)
- [x] Wi-Fi and sudo
- [x] KDE Plasma 6
- [ ] Testing on real hardware
- [ ] Graphical login screen
- [ ] Bluetooth and eduroam from the menu
- [x] NVIDIA driver (580 legacy)
- [ ] ShinyOS's own skeuomorphic theme

## License

ShinyOS is free software under the [GNU GPL v3.0](LICENSE).

Third-party software included or downloaded:

- Linux and BusyBox (GPLv2)
- GRUB (GPLv3)
- musl (MIT)
- Nix (LGPL-2.1)
- sudo (ISC)
- wpa_supplicant (BSD)
- OpenSSL (Apache-2.0)
- libnl (LGPL-2.1)
- e2fsprogs (GPLv2)
- linux-firmware (various licenses; see `WHENCE`)
- KDE Plasma and apps (GPL/LGPL, from nixpkgs)
