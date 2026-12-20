# ISO in releases

## Download

- **Arquivo único / single file:** [https://buzzheavier.com/isgpsp9xmt3l](https://buzzheavier.com/isgpsp9xmt3l) (versão anterior, sem o regulatory.db / previous build, without regulatory.db)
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
8648e7ed9b938f62e9fdf6c1d0aa007d6d67c3fe3c308c4a868a668ab97cd4a5  ShinyOS-Sparkle-0.3.0.iso
c6a5b599c07b6c62fa0c100c7f46ab564d9606749db5012eb7415ef5cb656c16  ShinyOS-Sparkle-0.3.0.iso.part1
3ac92721bbb16f43bd9835ff200103342b499b2f2ab2dc074a015be5c06a66f8  ShinyOS-Sparkle-0.3.0.iso.part2
```

Depois grave a ISO num pendrive de 4 GB ou mais (veja o [README](../README.md#instalando)).
