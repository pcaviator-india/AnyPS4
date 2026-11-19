import struct

elf_path = r'C:\PS4\export_Limbo.elf'
with open(elf_path, 'rb') as f:
    d = f.read()

e_shoff = struct.unpack_from('<Q', d, 40)[0]
e_shentsize = struct.unpack_from('<H', d, 58)[0]
e_shnum = struct.unpack_from('<H', d, 60)[0]
e_shstrndx = struct.unpack_from('<H', d, 62)[0]
shstr_off = e_shoff + e_shstrndx * e_shentsize
shstr_off2 = struct.unpack_from('<Q', d, shstr_off + 16)[0]

for i in range(e_shnum):
    off = e_shoff + i * e_shentsize
    sh_name = struct.unpack_from('<I', d, off)[0]
    sh_type = struct.unpack_from('<I', d, off + 4)[0]
    sh_offset = struct.unpack_from('<Q', d, off + 16)[0]
    sh_size = struct.unpack_from('<Q', d, off + 24)[0]
    sh_addr = struct.unpack_from('<Q', d, off + 8)[0]
    end = d.index(b'\x00', shstr_off2 + sh_name)
    name = d[shstr_off2 + sh_name:end].decode()
    tname = {4:'RELA', 9:'REL', 11:'DYNSYM', 6:'DYNAMIC', 5:'HASH', 0x6ffffffb:'GNU_HASH'}.get(sh_type, f'T{sh_type}')
    print(f'{name:30s} {tname:12s} addr=0x{sh_addr:08x} off=0x{sh_offset:06x} size=0x{sh_size:06x}')
