# `symbols.txt`

Each line describes a symbol in the [main DOL](../config/GYQE01/symbols.txt) or a REL module. The [section ranges](splits.md) use the same addresses. The [WebAssembly tests](../tests/wasm/harness.py) use these files to locate functions and globals in the original PowerPC binaries.

For example, `dspSlave` has an absolute address in the DOL. The second example gives a section-relative offset in the [game REL](../config/GYQE01/game/symbols.txt).

```text
dspSlave = .data:0x80115900; // type:object size:0x1EC0 align:32
StadiumScoreboardDrawDigit = .text:0x0016D810; // type:function size:0x1A0
```

## Format

Numbers can be written as decimal or hexadecimal. Hexadecimal numbers must be prefixed with `0x`.

Comment lines starting with `//` or `#` are permitted, but are currently **not** preserved when updating the file.

```
symbol_name = section:address; // [attributes]
```

- `symbol_name` - The linker symbol name. C++ symbols use their mangled names.
- `section` - The section the symbol is in.
- `address` - The address of the symbol. For DOLs, this is the absolute address (e.g. `0x80001234`). For RELs, this is the section-relative address (e.g. `0x1234`).

### Attributes

All attributes are optional, and are separated by spaces.

- `type:` The symbol type. `function`, `object`, or `label`.
- `size:` The size of the symbol.
- `scope:` The symbol's visibility. `global` (default), `local` or `weak`.
- `align:` The symbol's alignment.
- `data:` The data type used when writing disassembly. `byte`, `2byte`, `4byte`, `8byte`, `float`, `double`, `string`, `wstring`, `string_table`, or `wstring_table`.
- `hidden` Marks the symbol as hidden in the generated object. The GYQE01 exception tables use this flag.
- `force_active` Marked as ["exported"](comment_section.md) in the generated object, and added to `FORCEACTIVE` in the generated `ldscript.lcf`. Prevents the symbol from being deadstripped.
- `noreloc` Prevents the _contents_ of the symbol from being interpreted as addresses. Used for objects containing data that look like pointers, but aren't.
- `noexport` When `export_all` is enabled, this excludes the symbol from being exported. Used for symbols that are affected by linker `-code_merging`.
- `stripped` Indicates a symbol that was stripped by the linker. Used for symbols that affect the [common BSS inflation bug](common_bss.md#inflation-bug), despite not existing in the final binary.
