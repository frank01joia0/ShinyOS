# ShinyOS ✦

**Português** • [English](README.en.md)

Uma distro Linux independente, feita do zero, com KDE Plasma e cara de sistema amigável.

![ShinyOS com KDE Plasma](docs/screenshot.png)

A ShinyOS não é baseada em nenhuma outra distro. Ela junta:

- o kernel Linux e o BusyBox, compilados aqui mesmo;
- um sistema base pequeno no estilo BSD (`/etc/rc.conf` + `/etc/rc.d`);
- o **Nix** para instalar programas e o desktop **KDE Plasma 6**.

Ela continua a **LunairOS**, a distro de uma amiga que foi descontinuada. Obrigado pela base. 

**Versão atual:** 0.3.0 "Sparkle"

---

## Destaques

- **Kernel Linux 7.3**
- **KDE Plasma 6** (Wayland) com Dolphin, Konsole, Kate, Okular, Gwenview, Firefox e o tema Oxygen
- **Wi-Fi** com o comando `wifi`, com WPA2 e WPA3. Funciona com placas Intel, Realtek, MediaTek, Atheros e Broadcom
- **sudo** para quem é administrador (grupo `wheel`)
- **Mais de 100 mil programas** pelo Nix: `pkg install htop`
- **Instalador gráfico em português**, dentro do KDE do modo live:
  - escolhe o teclado, o disco, o usuário e o fuso com o mouse;
  - copia o KDE do pendrive: **não precisa de internet**;
  - funciona em computadores **UEFI e BIOS**.
- **Menu `shiny`** para Wi-Fi, usuários, senhas, rede, teclado, fuso, serviços e pacotes
- **Disco em ext4**, verificado sozinho a cada boot
- **Modo live com KDE Plasma**: experimente a distro pelo pendrive sem instalar nada

## Instalando

1. Baixe a ISO no [BuzzHeavier](https://buzzheavier.com/g41tp70i6e8a) (arquivo único) ou na release do GitHub em 2 partes (veja [iso/ISO.md](iso/ISO.md)), ou compile (veja abaixo).
2. Grave num pendrive. **Confira o `/dev/sdX`**: o disco escolhido é apagado.

   ```sh
   sudo dd if=ShinyOS-Sparkle-0.3.0.iso of=/dev/sdX bs=4M status=progress conv=fsync
   ```

3. Dê boot pelo pendrive. O KDE Plasma abre sozinho, já com o instalador.
4. Siga os passos do instalador (se fechar, ele está no ícone **Instalar a ShinyOS** da área de trabalho).
5. No fim, clique em **Reiniciar agora** e tire o pendrive.
6. Reinicie e entre com seu usuário. O KDE Plasma abre sozinho.

**Requisitos:**
- 64 bits (x86_64);
- 4 GB de RAM;
- 20 GB de disco;
- pendrive de 4 GB ou mais.

Tem suporte a notebooks Intel de 8ª geração em diante, como o **Lenovo IdeaPad S145 (2019, i5-8265U)**: touchpad I2C, Wi-Fi Realtek/Intel/Qualcomm, som, webcam, leitor de cartão, teclas Fn e economia de bateria.

## Usando

| Quero… | Comando |
| --- | --- |
| Abrir o menu de configurações | `shiny` |
| Conectar ao Wi-Fi | `wifi` |
| Instalar um programa | `pkg install vlc` |
| Procurar, listar ou remover programas | `pkg search editor` · `pkg list` · `pkg remove vlc` |
| Rodar algo como administrador | `sudo comando` |
| Instalar o KDE depois | `sudo shiny-desktop install` |
| Abrir o KDE à mão | `shiny-session` |
| Ver informações do sistema | `shinyfetch` |
| Ver e controlar serviços | `service -l` · `sudo service wifi restart` |
| Desligar ou reiniciar | `poweroff` · `reboot` |

As configurações do sistema ficam em `/etc/rc.conf`, no estilo dos BSDs:

```sh
hostname="brilho"
keymap="br-abnt2"
timezone="America/Sao_Paulo"
wifi_enable="YES"
desktop_autostart="YES"
```

## Limitações conhecidas

- Não há tela de login gráfica: o Plasma abre quando você entra no `tty1`.
- Placas **NVIDIA** usam o driver proprietário 580 (legacy), que vai da GTX 750 e GTX 900 às RTX 40, incluindo as MX110/MX250 de notebook. As RTX 50 ainda não funcionam. Em notebooks com Intel + NVIDIA, a tela fica na Intel e você roda um programa na NVIDIA com `prime-run programa`.
- Redes Wi-Fi corporativas (eduroam) precisam ser configuradas à mão.
- Bluetooth ainda não funciona.
- Até agora, só foi testada em máquinas virtuais. Relatos de hardware de verdade são muito bem-vindos!

---

## Compilando

Não precisa de root. Primeiro instale as dependências:

```sh
make install-deps-arch     # Arch, CachyOS, Manjaro
make install-deps-debian   # Debian, Ubuntu, Mint
```

Depois:

```sh
make release
```

Isso baixa e compila o kernel, o BusyBox, o sudo, o wpa_supplicant e o resto do sistema base. Também monta o KDE Plasma com o Nix, sem instalar o Nix no seu computador (ele roda isolado com o `bwrap`, em `build/nixroot`; uns 6 GB e 3 GB de download). O resultado é `build/ShinyOS-Sparkle-0.3.0.iso`. Todos os downloads têm o SHA-256 conferido. A primeira compilação demora bastante; as seguintes são rápidas.

### Testando no QEMU

```sh
make run            # modo live, BIOS
make run-uefi       # modo live, UEFI
make run-install    # live + disco virtual de 20 GB, para testar o instalador
make run-disk       # dá boot no disco virtual já instalado
```

A VM usa 4 GB de memória (o KDE precisa). Para mudar: `make run QEMU_MEM=6G`.

### Como o projeto é organizado

```text
configs/      configuração do kernel e do BusyBox (+ fragmentos da ShinyOS)
kernel/       compilação do kernel Linux
busybox/      compilação do BusyBox (estático, com musl)
ports/        sudo, wpa_supplicant (+OpenSSL, libnl), e2fsprogs e firmware
userland/     programas da ShinyOS: shinyfetch, shiny-install, shiny-efiboot
rootfs/       arquivos do sistema: /etc, rc.d, menus, Nix, o desktop e o instalador gráfico
initramfs/    o /init de boot (modo live e sistema instalado)
iso/          GRUB e geração da ISO
scripts/      scripts auxiliares de build (mknix.sh monta o /nix com o KDE)
```

## Roadmap

- [x] Sistema de terminal instalável (UEFI e BIOS)
- [x] Gerenciador de pacotes (`pkg`, sobre o Nix)
- [x] Wi-Fi e sudo
- [x] KDE Plasma 6
- [ ] Testes em hardware real
- [ ] Tela de login gráfica
- [ ] Bluetooth e eduroam pelo menu
- [x] Driver NVIDIA (580 legacy)
- [ ] Tema esqueumórfico próprio da ShinyOS

## Licença

ShinyOS é software livre, sob a [GNU GPL v3.0](LICENSE).

Programas de terceiros incluídos ou baixados:

- Linux e BusyBox (GPLv2)
- GRUB (GPLv3)
- musl (MIT)
- Nix (LGPL-2.1)
- sudo (ISC)
- wpa_supplicant (BSD)
- OpenSSL (Apache-2.0)
- libnl (LGPL-2.1)
- e2fsprogs (GPLv2)
- linux-firmware (várias licenças; veja o arquivo `WHENCE`)
- KDE Plasma e aplicativos (GPL/LGPL, vindos do nixpkgs)
