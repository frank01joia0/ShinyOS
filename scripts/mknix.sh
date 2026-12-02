#!/bin/sh
# mknix.sh — monta o /nix que vai dentro da ISO live: Nix + KDE Plasma +
# instalador gráfico, já prontos (o live abre no KDE e instala sem internet).
#
# Não precisa de root nem de Nix no computador: o Nix do tarball oficial roda
# dentro do bwrap, com $BUILD/nixroot/nix montado em /nix.
#
#   $BUILD/nixroot/nix/store                       pacotes
#   $BUILD/nixroot/nix/var/nix/profiles/default     Nix + certificados
#   $BUILD/nixroot/nix/var/nix/profiles/shiny-desktop   KDE Plasma
set -eu

: "${TOP:?}" "${BUILD:?}" "${NIX_TARBALL:?}" "${NIX_VERSION:?}"
NIXROOT=$BUILD/nixroot
DESKTOP_DIR=$TOP/rootfs/usr/lib/shinyos/desktop
SRC=$BUILD/nix-src/nix-$NIX_VERSION-x86_64-linux

log() { echo "[NIX] $*"; }

if [ "${1:-}" != --inside ]; then
    # Já pronto e nada mudou no desktop.nix/instalador: não refaz
    if [ -f "$NIXROOT/.stamp" ] && [ -z "$(find "$DESKTOP_DIR" "$0" -newer "$NIXROOT/.stamp" | head -n1)" ]; then
        log "/nix da ISO em dia"
        exit 0
    fi
    command -v bwrap >/dev/null || { echo "[!] bwrap ausente (Arch: pacman -S bubblewrap)"; exit 1; }
    if [ ! -d "$SRC" ]; then
        mkdir -p "$BUILD/nix-src"
        tar -xJf "$NIX_TARBALL" -C "$BUILD/nix-src"
    fi
    mkdir -p "$NIXROOT/nix" "$BUILD/nixhome"
    # Raiz nova em tmpfs com tudo do sistema + o /nix do build (o / real não tem /nix)
    set -- --die-with-parent --tmpfs /
    for e in /*; do
        case $e in /nix|/proc|/dev|/tmp) continue ;; esac
        if [ -L "$e" ]; then set -- "$@" --symlink "$(readlink "$e")" "$e"
        else set -- "$@" --bind "$e" "$e"; fi
    done
    set -- "$@" --proc /proc --dev /dev --bind /tmp /tmp --bind "$NIXROOT/nix" /nix
    exec env HOME="$BUILD/nixhome" XDG_CACHE_HOME="$BUILD/nixhome/.cache" \
        bwrap "$@" /bin/sh "$0" --inside
fi

# --- dentro do bwrap: /nix é o $NIXROOT/nix ------------------------------------
mkdir -p /nix/store /nix/var/nix
if [ ! -f /nix/var/nix/.tarball-loaded ]; then
    log "Copiando o Nix $NIX_VERSION para /nix/store"
    for p in "$SRC"/store/*; do
        [ -e "/nix/store/${p##*/}" ] || cp -a "$p" /nix/store/
    done
fi
nix=$(ls -d /nix/store/*-nix-"$NIX_VERSION" | head -n1)
cacert=$(ls -d /nix/store/*-nss-cacert-* | grep -v '\.drv$' | head -n1)
if [ ! -f /nix/var/nix/.tarball-loaded ]; then
    "$nix/bin/nix-store" --load-db < "$SRC/.reginfo"
    touch /nix/var/nix/.tarball-loaded
fi

export NIX_SSL_CERT_FILE=$cacert/etc/ssl/certs/ca-bundle.crt
# sandbox e usuários nixbld não funcionam dentro do bwrap sem root
export NIX_CONFIG="sandbox = false
build-users-group =
experimental-features = nix-command
max-jobs = auto"
export PATH="$nix/bin:$PATH"

log "Montando o KDE Plasma (baixa uns 3 GB na primeira vez)..."
out=$(nix-build --no-out-link "$DESKTOP_DIR/desktop.nix")
nix-env -p /nix/var/nix/profiles/shiny-desktop --set "$out"
nix-env -p /nix/var/nix/profiles/default -i "$nix" "$cacert" >/dev/null

log "Limpando o que só serviu para compilar"
nix-collect-garbage -d >/dev/null
rm -rf /nix/var/nix/profiles/per-user /nix/var/nix/gcroots/per-user /nix/var/nix/temproots \
       /nix/var/log /nix/var/nix/userpool
touch "$NIXROOT/.stamp"
log "Pronto: $(du -sh /nix/store | cut -f1) em /nix/store"
