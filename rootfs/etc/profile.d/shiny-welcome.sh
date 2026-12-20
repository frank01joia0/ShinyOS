# Modo live sem KDE: abre o menu de boas-vindas no primeiro login do tty1 (root)
if [ -e /etc/shinyos/live ] && [ -z "${SHINY_WELCOMED:-}" ] && [ "$(tty)" = /dev/tty1 ] && [ "$(id -u)" -eq 0 ]; then
    export SHINY_WELCOMED=1
    shiny
fi
