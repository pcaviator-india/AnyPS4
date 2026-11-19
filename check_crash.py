import struct
pe_path = r'C:\PS4\export_Limbo.PS4-PRELUDE\app_final.exe'
data = open(pe_path, 'rb').read()
pe_off = struct.unpack_from('<I', data, 0x3C)[0]
num_sec = struct.unpack_from('<H', data, pe_off + 6)[0]
opt_off = pe_off + 24
size_opt = struct.unpack_from('<H', data, pe_off + 20)[0]
sec_off = opt_off + size_opt
for i in range(num_sec):
    base = sec_off + i * 40
    name = data[base:base+8].rstrip(b'\x00').decode('ascii', errors='replace')
    vsize, vaddr, rsize, raddr = struct.unpack_from('<IIII', data, base + 8)
    if vaddr <= 0xe10000 < vaddr + vsize:
        file_off = raddr + (0xe10000 - vaddr)
        if file_off < len(data):
            code = data[file_off:file_off+32]
            print(f'{name} vaddr={hex(vaddr)} code={code.hex()}')
        break