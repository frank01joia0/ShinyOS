# ISO in releases

## Download

- **Arquivo único / single file:** [https://buzzheavier.com/g41tp70i6e8a](https://buzzheavier.com/g41tp70i6e8a) (ainda é a ISO de 18/12, sem as correções da NVIDIA / still the Dec 18 ISO, without the NVIDIA fixes)
- **Ou em 2 partes / or in 2 parts:** [release 0.3.0](https://github.com/frank01joia0/ShinyOS/releases/tag/0.3.0) (veja abaixo como juntar / see below how to join)

Confira o SHA-256 no fim desta página / Check the SHA-256 at the end of this page.

## Por que não está aqui / Why it isn't here

A ISO não fica no código: ela tem 3,6 GB e o GitHub só aceita até 100 MB por
arquivo no repositório (e 2 GB por arquivo nas releases). Por isso ela está no
BuzzHeavier (link acima) e na **[release 0.3.0](https://github.com/frank01joia0/ShinyOS/releases/tag/0.3.0)**,
dividida em 2 partes.

*The ISO isn't in the source tree: it's 3.6 GB, so it's on
BuzzHeavier (link above) and in the [0.3.0 release](https://github.com/frank01joia0/ShinyOS/releases/tag/0.3.0), split in 2 parts.*

## Como juntar as partes / How to join the parts

Baixe as duas partes para a mesma pasta e junte:

**Linux / macOS**

```sh
cat ShinyOS-Sparkle-0.3.0.iso.part1 ShinyOS-Sparkle-0.3.0.iso.part2 > ShinyOS-Sparkle-0.3.0.iso
sha256sum ShinyOS-Sparkle-0.3.0.iso
```

**Windows** (Prompt de Comando)

```bat
copy /b ShinyOS-Sparkle-0.3.0.iso.part1 + ShinyOS-Sparkle-0.3.0.iso.part2 ShinyOS-Sparkle-0.3.0.iso
certutil -hashfile ShinyOS-Sparkle-0.3.0.iso SHA256
```

O SHA-256 tem que dar / The SHA-256 must be:

```
fecddc211b314542fa8d1c4a56d7da7006ab8ac308c0e32ec1d9458cb4e52096  ShinyOS-Sparkle-0.3.0.iso
dfe23d09e32026a1c6f5d8054bfac59925cf7bd429f2e092614ffb58754fa22c  ShinyOS-Sparkle-0.3.0.iso.part1
24793671abe8fe5843838b395972726e24347c377a65d9a285784ec0f60ed428  ShinyOS-Sparkle-0.3.0.iso.part2
```

Depois grave a ISO num pendrive de 4 GB ou mais (veja o [README](../README.md#instalando)).
