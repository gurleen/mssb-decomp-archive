# `splits.txt`

Each entry maps one source file to the section ranges it contributes to the executable or a REL module. Paths are relative to [`src/`](../src/) and correspond to the compiler and assembler settings in [`configure.py`](../configure.py).

In the [main DOL](../config/GYQE01/splits.txt), the DSP program occupies 0x1EC0 bytes of `.data`.

```text
Musyx/dsp_slave.s:
	.data       start:0x80115900 end:0x801177C0
```

In the [game REL](../config/GYQE01/game/splits.txt), each range starts at an offset from the beginning of its own section. The [symbol table](symbols.md) uses the same convention.

```text
game/stadium_scoreboard.c:
	.text       start:0x0016D810 end:0x0016E3A4
	.rodata     start:0x00004138 end:0x000041B8
	.data       start:0x0002A448 end:0x0002A4A8
	.bss        start:0x0000D6E0 end:0x0000D708
```

## File attributes

A `comment:` value following the filename overrides `mw_comment_version` in [`config.yml`](../config/GYQE01/config.yml). A value of zero disables [`.comment` generation](comment_section.md) for that reference object.

## Section attributes

- `start:` The first byte in the range, given as an absolute DOL address or a section-relative REL offset.
- `end:` The first byte after the range.
- `align:` Specifies the alignment of the section. If not specified, the default alignment for the section is used.
- `rename:` Writes this section under a different name when generating the split object. Used for `.ctors$10`, etc.
- `common` Only valid for `.bss`. See [Common BSS](common_bss.md).
- `skip` Skips this data when writing the object file. Used for ignoring data that's linker-generated.
