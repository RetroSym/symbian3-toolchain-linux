"""Marks every symbol defined in a static library (ELF32, little endian) as hidden, so that a DLL
linked with it does not export virtual tables and type information of the library."""
import struct, sys
path = sys.argv[1]
b = bytearray(open(path, "rb").read())
assert b[:8] == b"!<arch>\n"
pos, n = 8, 0
while pos < len(b):
    size = int(b[pos + 48:pos + 58])
    o = pos + 60
    if b[o:o + 6] == b"\x7fELF\x01\x01":
        shoff, = struct.unpack_from("<I", b, o + 32)
        shentsize, shnum = struct.unpack_from("<HH", b, o + 46)
        for i in range(shnum):
            sh = struct.unpack_from("<10I", b, o + shoff + i * shentsize)
            if sh[1] != 2:                              # SHT_SYMTAB
                continue
            for s in range(o + sh[4], o + sh[4] + sh[5], 16):
                info, other, shndx = struct.unpack_from("<BBH", b, s + 12)
                if info >> 4 and shndx and not other & 3:  # global or weak, defined, default
                    b[s + 13] = other | 2
                    n += 1
    pos = o + size + (size & 1)
open(path, "wb").write(b)
print("symbols hidden:", n)
