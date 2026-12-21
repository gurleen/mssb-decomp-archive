#!/usr/bin/env python3
"""Pack the three rebuilt GYQE01 RELs back into a copy of aaaa.dat."""

from collections import deque
from pathlib import Path
from tempfile import TemporaryDirectory

from decompress import KNOWN_AAAA_FILES, US_INPUT_FILE


class _WordWriter:
    """Inverse of ArchiveDecompressor.__read_bits and the game's ReadBits."""

    def __init__(self):
        self.data = bytearray()
        self.word = 0
        self.used = 0

    def write(self, value: int, width: int) -> None:
        # Fields start at the low end of a big-endian word. A split field
        # puts its HIGH bits in the space left at the end of the old word.
        space = 32 - self.used
        if width >= space:
            width -= space
            self.word |= (value >> width) << self.used
            self.data.extend(self.word.to_bytes(4, "big"))
            self.word = 0
            self.used = 0
            value &= (1 << width) - 1
        self.word |= value << self.used
        self.used += width

    def finish(self) -> bytes:
        if self.used:
            self.data.extend(self.word.to_bytes(4, "big"))
        return bytes(self.data)


class _Node:
    """One distinct lookahead string in the sliding dictionary."""

    __slots__ = ("key", "offset", "parent", "left", "right")

    def __init__(self, key=b"", offset=-1, parent=None):
        self.key = key
        self.offset = offset
        self.parent = parent
        self.left = self.right = None

    def replace(self, other):
        if self.parent.left is self:
            self.parent.left = other
        else:
            self.parent.right = other
        if other is not None:
            other.parent = self.parent

    def remove(self):
        if self.left is None or self.right is None:
            self.replace(self.left or self.right)
            return
        # The predecessor keeps subsequent ties in the retail search order.
        prev = self.left
        while prev.right is not None:
            prev = prev.right
        if prev is not self.left:
            prev.replace(prev.left)
            prev.left = self.left
            prev.left.parent = prev
        prev.right = self.right
        prev.right.parent = prev
        self.replace(prev)


def compress(data: bytes, lookback_bits: int = 11, repetition_bits: int = 4) -> bytes:
    """Encode LZSS with the game's match selection and word layout."""
    if not (1 <= lookback_bits <= 16 and 1 <= repetition_bits <= 8):
        raise ValueError("Unsupported LZSS field widths")
    window = 1 << lookback_bits
    longest = (1 << repetition_bits) + 1
    writer = _WordWriter()
    roots = [_Node() for _ in range(256)]
    history = deque()
    next_token = 0

    # Insert every suffix, including positions covered by the last copy.
    # Search from the root for this first byte and keep the first longest
    # match. An identical key takes the older key's place in the tree.
    for pos, first in enumerate(data):
        if len(history) > window:
            expired = history.popleft()
            if expired.offset < pos - window:
                expired.remove()

        key = data[pos : pos + longest]
        parent = roots[first]
        node = parent.right
        length = 1
        while node is not None:
            if key == node.key:
                length = len(key)
                source = node.offset
                node.offset = pos
                break
            if pos == next_token and length < len(key) and key[:length + 1] == node.key[:length + 1]:
                length += 1
                while length < len(key) and key[length] == node.key[length]:
                    length += 1
                source = node.offset
            parent = node
            node = parent.left if key < parent.key else parent.right
        else:
            node = _Node(key, pos, parent)
            if key < parent.key:
                parent.left = node
            else:
                parent.right = node
        history.append(node)

        if pos == next_token:
            if length == 1:
                writer.write(1, 1)
                writer.write(first, 8)
            else:
                writer.write(0, 1)
                writer.write(pos - source - 1, lookback_bits)
                writer.write(length - 2, repetition_bits)
            next_token += length
    return writer.finish()


def pack_rels(build: Path, template: bytes) -> bytes:
    """Retain the disc's non-REL bytes, replacing every compressed module."""
    packed = bytearray(template)
    for entry in KNOWN_AAAA_FILES:
        if entry["Input"] != US_INPUT_FILE:
            continue
        name = Path(entry["Output"]).stem
        start = entry["offset"]
        end = start + entry["compressedSize"]
        data = (build / name / f"{name}.rel").read_bytes()
        if len(data) != entry["size"] or end > len(template):
            raise ValueError(f"Incorrect GYQE01 size for {name}.rel or aaaa.dat")
        block = compress(data, entry["lookbackBitSize"], entry["repetitionBitSize"])
        if block != template[start:end]:
            raise ValueError(f"Repacked {name}.rel differs from the original at disc file offset {start:#x}")
        packed[start:end] = block
    return bytes(packed)


def main():
    directory = Path("build/GYQE01")
    source = Path(US_INPUT_FILE)
    output = directory / "aaaa.dat"
    if output.exists() and output.samefile(source):
        raise ValueError(f"{output} refers to your original archive. Use a separate build directory.")
    archive = pack_rels(directory, source.read_bytes())
    # Replace the directory entry, never write through a symlink or hard link.
    with TemporaryDirectory(dir=directory) as tmp:
        staged = Path(tmp) / output.name
        staged.write_bytes(archive)
        staged.replace(output)
    print(f"{output} matches {US_INPUT_FILE}")


if __name__ == "__main__":
    main()
