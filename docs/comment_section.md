# CodeWarrior `.comment` section

MWCC stores symbol alignment and export flags in each object's `.comment` section. MWLD uses this metadata when laying out symbols and removing unused ones. It also affects [common BSS allocation](common_bss.md#inflation-bug). Inspect a compiled object with `powerpc-eabi-readelf -x .comment` followed by its path.

[GYQE01's configuration](../config/GYQE01/config.yml) sets `mw_comment_version` to 8 for the reference objects that decomp-toolkit generates. The normal build links the objects compiled and assembled from source.

## Contents

### Header

`[0x0 size: 0xB]` Magic: `43 6F 64 65 57 61 72 72 69 6F 72` ("CodeWarrior")

`[0xB size: 0x1]` Version(?): `XX`

The effect of this byte on MWLD is uncertain. The following values occur in GameCube objects.

- `08` (8) - CodeWarrior for GameCube 1.0+
- `0A` (10) - CodeWarrior for GameCube 1.3.2+
- `0B` (11), `0C` (12) - CodeWarrior for GameCube 2.7+ (difference unknown)
- `0E` (14), `0F` (15) - CodeWarrior for GameCube 3.0a3+ (difference unknown)

`[0xC size: 0x4]` Compiler version: `XX XX XX XX`

First 3 bytes are major, minor, and patch version numbers.  
4th byte is unknown, but is always `01`.

Example: `Version 2.3.3 build 144` -> `02 03 00 01`  
Often the `.exe`'s properties (which `--help` reads from) and the internal version number (here) will differ.

`[0x10 size: 1]` Pool data: `XX`

- `00` - Data pooling disabled
- `01` - Data pooling enabled

`[0x11 size: 1]` Float type: `XX`

- `00` - Floating point disabled
- `01` - Software floating point
- `02` - Hardware floating point

`[0x12 size: 2]` Processor type: `00 16` (Gekko)

`[0x14 size: 1]` Unknown, always `2C`. Possibly the start of symbol entries.

`[0x15 size: 1]` "Quirk" flags: `XX`

Bitfield of miscellaneous flags. Known flags:

- `01` - "Incompatible return small structs"
- `02` - "Incompatible SFPE double params"
- `04` - "Unsafe global reg vars"

`[0x16 size: 22]` Padding until `0x2C`

### Symbol entry

At `0x2C` is the first symbol entry. There is one 8 byte entry per ELF symbol.

This includes the "null" ELF symbol, so the first entry will be all 0's.

`[0x0 size: 4]` Alignment: `XX XX XX XX`

`[0x4 size: 1]` Visibility flags(?): `XX`

Known values:

- `00` - Default
- `0D` - Weak
- `0E` - Unknown, also weak?

`[0x5 size: 1]` Active flags(?): `XX`

Known values:

- `00` - Default
- `08` - Force active / export. Prevents the symbol from being deadstripped.  
  When applied on a section symbol, the entire section is kept as-is. This is used
  by `mwcc` when data pooling is triggered (indicated by a symbol like `...data.0`), likely to prevent the hard-coded section-relative offsets from breaking.  
  Can also be set using `#pragma force_active on` or `__declspec(export)`.
- `10` - Unknown
- `20` - Unknown

`[0x6 size: 2]` Padding(?): `00 00`
