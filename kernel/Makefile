.RECIPEPREFIX := >
.NOTPARALLEL:

TOP ?= ..
BUILD ?= $(TOP)/build
KERNEL_VERSION ?= 7.3.7
KERNEL_URL ?= https://cdn.kernel.org/pub/linux/kernel/v$(firstword $(subst ., ,$(KERNEL_VERSION))).x/linux-$(KERNEL_VERSION).tar.xz
JOBS ?= $(shell nproc 2>/dev/null || echo 1)

DL_DIR ?= $(BUILD)/distfiles
KBUILD ?= $(BUILD)/kernel
CONFIG ?= $(TOP)/configs/kernel.config
FRAGMENT ?= $(TOP)/configs/kernel.fragment
KSRC ?= $(KBUILD)/linux-$(KERNEL_VERSION)
TARBALL ?= $(DL_DIR)/linux-$(KERNEL_VERSION).tar.xz
KERNEL_IMAGE ?= $(KBUILD)/bzImage
MODULES_DIR ?= $(KBUILD)/modules
KHEADERS ?= $(BUILD)/kheaders
GEN_INIT_CPIO ?= $(BUILD)/tools/gen_init_cpio

# Driver proprietário da NVIDIA (580 legacy: GTX 750/900 até RTX 40, MX110/MX250...).
# Aqui só o módulo do kernel; o OpenGL/Vulkan vem do Nix, no desktop.nix, e a
# versão tem que ser a mesma: ela é lida de lá.
DESKTOP_NIX ?= $(TOP)/rootfs/usr/lib/shinyos/desktop/desktop.nix
NVIDIA_VERSION := $(shell sed -n 's/.*nvidiaVersion = "\(.*\)";.*/\1/p' "$(DESKTOP_NIX)")
NVIDIA_SHA256 := 5975a86ee45bffcb626f51ae33d1169b108186a2ea47ad651e72f13fa4b6d6f9
NVIDIA_RUN := $(DL_DIR)/NVIDIA-Linux-x86_64-$(NVIDIA_VERSION).run
NVIDIA_SRC := $(KBUILD)/nvidia-$(NVIDIA_VERSION)

.PHONY: all config menuconfig headers tools clean distclean mrproper

all: $(KERNEL_IMAGE) $(MODULES_DIR)/.stamp $(MODULES_DIR)/.nvidia-stamp headers tools

$(TARBALL):
>mkdir -p "$(DL_DIR)"
>echo "[*] Baixando Linux $(KERNEL_VERSION)..."
>wget -c -O "$@.part" "$(KERNEL_URL)"
>mv "$@.part" "$@"

$(KSRC)/Makefile: $(TARBALL)
>echo "[*] Extraindo kernel em $(KBUILD)..."
>rm -rf "$(KSRC)"
>mkdir -p "$(KBUILD)"
>tar -C "$(KBUILD)" -xf "$(TARBALL)"
>touch "$@"

$(KSRC)/.config: $(CONFIG) $(FRAGMENT) $(TOP)/scripts/apply-fragment.sh $(KSRC)/Makefile
>echo "[*] Aplicando config do kernel..."
>cp "$(CONFIG)" "$@"
>sh "$(TOP)/scripts/apply-fragment.sh" "$@" "$(FRAGMENT)"
>$(MAKE) -C "$(KSRC)" olddefconfig

config: $(KSRC)/.config

menuconfig: $(KSRC)/.config
>$(MAKE) -C "$(KSRC)" menuconfig
>cp "$(KSRC)/.config" "$(CONFIG)"
>echo "[✓] Config salva em $(CONFIG) (o fragmento continua sendo aplicado por cima)"

$(KERNEL_IMAGE): $(KSRC)/.config
>echo "[*] Compilando kernel com $(JOBS) job(s)..."
>$(MAKE) -C "$(KSRC)" -j"$(JOBS)" bzImage modules
>mkdir -p "$(KBUILD)"
>cp "$(KSRC)/arch/x86/boot/bzImage" "$@"
>echo "[✓] Kernel pronto: $@"

$(MODULES_DIR)/.stamp: $(KERNEL_IMAGE)
>rm -rf "$(MODULES_DIR)"
>mkdir -p "$(MODULES_DIR)"
>$(MAKE) -C "$(KSRC)" INSTALL_MOD_PATH="$(MODULES_DIR)" INSTALL_MOD_STRIP=1 DEPMOD=/bin/true modules_install
>touch "$@"

$(MODULES_DIR)/.nvidia-stamp: $(MODULES_DIR)/.stamp $(DESKTOP_NIX)
>sh "$(TOP)/ports/fetch.sh" "https://download.nvidia.com/XFree86/Linux-x86_64/$(NVIDIA_VERSION)/NVIDIA-Linux-x86_64-$(NVIDIA_VERSION).run" "$(NVIDIA_RUN)" "$(NVIDIA_SHA256)"
>echo "[*] Compilando o módulo da NVIDIA $(NVIDIA_VERSION)..."
>rm -rf "$(NVIDIA_SRC)"
>sh "$(NVIDIA_RUN)" --extract-only --target "$(NVIDIA_SRC)" >/dev/null
>$(MAKE) -C "$(NVIDIA_SRC)/kernel" SYSSRC="$(KSRC)" SYSOUT="$(KSRC)" NV_EXCLUDE_KERNEL_MODULES=nvidia-peermem -j"$(JOBS)" modules
>kv=$$(cat "$(KSRC)/include/config/kernel.release"); d="$(MODULES_DIR)/lib/modules/$$kv/extra"; \
>mkdir -p "$$d" && for m in nvidia nvidia-modeset nvidia-drm nvidia-uvm; do \
>    strip --strip-debug -o "$$d/$$m.ko" "$(NVIDIA_SRC)/kernel/$$m.ko" || exit 1; done
># Firmware GSP (RTX 20 em diante); vai para o /firmware da ISO, não para a RAM
>fw="$(MODULES_DIR)/lib/firmware/nvidia/$(NVIDIA_VERSION)"; mkdir -p "$$fw" && cp "$(NVIDIA_SRC)"/firmware/gsp_*.bin "$$fw/"
>rm -rf "$(NVIDIA_SRC)"
>touch "$@"
>echo "[✓] Módulo da NVIDIA pronto"

# Headers da API do kernel, usados pelo musl-gcc para compilar o BusyBox
headers: $(KHEADERS)/.stamp

$(KHEADERS)/.stamp: $(KSRC)/Makefile
>rm -rf "$(KHEADERS)"
>$(MAKE) -C "$(KSRC)" INSTALL_HDR_PATH="$(KHEADERS)" headers_install
>touch "$@"

# gen_init_cpio monta a initramfs com donos/devices corretos sem precisar de root
tools: $(GEN_INIT_CPIO)

$(GEN_INIT_CPIO): $(KSRC)/Makefile
>mkdir -p "$(dir $@)"
>$(CC) -O2 -o "$@" "$(KSRC)/usr/gen_init_cpio.c"

clean:
>@if [ -d "$(KSRC)" ]; then $(MAKE) -C "$(KSRC)" clean || true; fi
>rm -rf "$(KERNEL_IMAGE)" "$(MODULES_DIR)"

mrproper:
>@if [ -d "$(KSRC)" ]; then $(MAKE) -C "$(KSRC)" mrproper || true; fi
>rm -rf "$(KERNEL_IMAGE)" "$(MODULES_DIR)"

distclean:
>rm -rf "$(KBUILD)" "$(KHEADERS)" "$(GEN_INIT_CPIO)"
