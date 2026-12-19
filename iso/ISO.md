# ISO in releases

## Download

- **Arquivo único / single file:** [https://buzzheavier.com/g41tp70i6e8a](https://buzzheavier.com/g41tp70i6e8a)
- **Ou em 2 partes / or in 2 parts:** [release 0.3.0](https://github.com/frank01joia0/ShinyOS/releases/tag/0.3.0) (veja abaixo como juntar / see below how to join)

Confira o SHA-256 no fim desta página / Check the SHA-256 at the end of this page.

## Por que não está aqui / Why it isn't here

A ISO não fica no código: ela tem 3,5 GB e o GitHub só aceita até 100 MB por
arquivo no repositório (e 2 GB por arquivo nas releases). Por isso ela está no
BuzzHeavier (link acima) e na **[release 0.3.0](https://github.com/frank01joia0/ShinyOS/releases/tag/0.3.0)**,
dividida em 2 partes.

*The ISO isn't in the source tree: it's 3.5 GB, so it's on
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
0a012d50642cf062323890325898fd730b0eec4aca6c0b2609bdb42e04754d07  ShinyOS-Sparkle-0.3.0.iso
0f38fd1f7e348f915f0834cc9580817a74ec70eec00345133d09d975ffbf80b8  ShinyOS-Sparkle-0.3.0.iso.part1
73442696bd251c083762bbb68c419fd9ea887d0b8d71cda9729a6627e056750c  ShinyOS-Sparkle-0.3.0.iso.part2
```

Depois grave a ISO num pendrive de 4 GB ou mais (veja o [README](../README.md#instalando)).
