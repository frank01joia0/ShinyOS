# Desktop KDE Plasma da ShinyOS, montado com o Nix.
# Instalado em /nix/var/nix/profiles/shiny-desktop pelo comando: shiny-desktop install
#
# O nixpkgs é fixado numa versão estável, então todo mundo recebe exatamente
# os mesmos pacotes. Para atualizar o desktop, troque a URL abaixo.
let
  nixpkgs = builtins.fetchTarball
    "https://releases.nixos.org/nixos/26.05/nixos-26.05.13050.08d3a97586f6/nixexprs.tar.xz";
  pkgs = import nixpkgs {
    # Só o driver da NVIDIA é proprietário
    config.allowUnfreePredicate = pkg: builtins.match "nvidia.*" (pkg.pname or "") != null;
  };
  kde = pkgs.kdePackages;

  # OpenGL/Vulkan da NVIDIA (580 legacy). O módulo do kernel é compilado no
  # kernel/Makefile, que lê esta versão daqui: as duas têm que ser iguais.
  nvidiaVersion = "580.178.04";
  nvidia = pkgs.linuxPackages.nvidiaPackages.legacy_580.override {
    libsOnly = true;
    disable32Bit = true;
  };

  # O pacote libsOnly não traz os programas: o nvidia-smi sai do mesmo instalador
  nvidia-smi = pkgs.stdenv.mkDerivation {
    pname = "nvidia-smi";
    version = nvidiaVersion;
    src = nvidia.src;
    unpackPhase = "sh $src --extract-only --target nv >/dev/null; cd nv";
    nativeBuildInputs = [ pkgs.autoPatchelfHook ];
    runtimeDependencies = [ nvidia ];  # ele abre a libnvidia-ml com dlopen
    installPhase = "install -Dm755 nvidia-smi $out/bin/nvidia-smi";
  };

  # Instalador gráfico do modo live (código em ./installer)
  shiny-installer = pkgs.stdenv.mkDerivation {
    pname = "shiny-installer";
    version = "1";
    src = ./installer;
    nativeBuildInputs = [ pkgs.cmake pkgs.qt6.wrapQtAppsHook ];
    buildInputs = [ pkgs.qt6.qtbase ];
  };
in
assert nvidia.version == nvidiaVersion;
pkgs.buildEnv {
  name = "shiny-desktop";
  ignoreCollisions = true;
  pathsToLink = [ "/" ];
  extraOutputsToInstall = [ "out" "bin" "lib" "man" ];

  paths = with pkgs; [
    # Infraestrutura que o NixOS normalmente forneceria
    dbus
    elogind       # logind sem systemd: sessões, acesso à GPU/entrada para o KWin
    shadow        # login com PAM (registra a sessão no elogind)
    eudev
    mesa
    libglvnd
    nvidia
    nvidia-smi
    vulkan-loader
    mesa-demos    # glxinfo, eglinfo
    vulkan-tools  # vulkaninfo
    xwayland
    fontconfig
    shared-mime-info
    desktop-file-utils
    hicolor-icon-theme
    xdg-utils
    xdg-user-dirs
    linux-pam
    glibcLocales
    pipewire
    wireplumber
    libinput

    # Fontes
    noto-fonts
    noto-fonts-color-emoji
    dejavu_fonts
    liberation_ttf

    # Plasma
    kde.plasma-workspace
    kde.plasma-desktop
    kde.kwin
    kde.kscreen
    kde.kscreenlocker
    kde.kdecoration
    kde.kglobalacceld
    kde.kactivitymanagerd
    kde.plasma-integration
    kde.plasma-pa
    kde.plasma-workspace-wallpapers
    kde.plasma5support
    kde.libplasma
    kde.milou
    kde.kmenuedit
    kde.systemsettings
    kde.kinfocenter
    kde.kde-cli-tools
    kde.kde-gtk-config
    kde.ksystemstats
    kde.libksysguard
    kde.plasma-systemmonitor
    kde.powerdevil
    kde.xdg-desktop-portal-kde
    xdg-desktop-portal
    kde.qtwayland
    kde.qtsvg
    kde.qtimageformats
    kde.qtmultimedia
    kde.kirigami
    kde.qqc2-desktop-style
    kde.qqc2-breeze-style
    kde.kio
    kde.kio-extras
    kde.kservice

    # Visual: Breeze padrão + Oxygen (o tema esqueumórfico, como na LunairOS)
    kde.breeze
    kde.breeze-icons
    kde.breeze-gtk
    kde.oxygen
    kde.oxygen-icons
    kde.oxygen-sounds
    kde.ocean-sound-theme

    # Aplicativos
    kde.dolphin
    kde.konsole
    kde.kate
    kde.ark
    kde.gwenview
    kde.okular
    kde.spectacle
    kde.kcalc
    firefox

    shiny-installer
  ];
}
