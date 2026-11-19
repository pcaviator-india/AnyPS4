#!/usr/bin/env python3
"""
ELF Relocation Diagnostic Tool

Analyzes PS4 ELF relocations and segment mappings to determine if relocation
targets fall inside valid PT_LOAD segments.

PS4 ELF binaries typically have no section headers, so relocations are found
via the PT_DYNAMIC segment using Orbis-specific dynamic tags (DT_OS_*).

Usage:
    python reloc_diagnostic.py <elf_file>
"""

import struct
import sys
import argparse

ELF_MAGIC = b'\x7fELF'

# Orbis/PS4 dynamic tags (from ElfConstants.hpp)
DT_OS_STRTAB = 0x61000035
DT_OS_STRSZ = 0x61000037
DT_OS_SYMTAB = 0x61000039
DT_OS_SYMENT = 0x6100003b
DT_OS_SYMTABSZ = 0x6100003f
DT_OS_PLTGOT = 0x61000027
DT_OS_JMPREL = 0x61000029
DT_OS_PLTREL = 0x6100002b
DT_OS_PLTRELSZ = 0x6100002d
DT_OS_RELA = 0x6100002f
DT_OS_RELASZ = 0x61000031
DT_OS_RELAENT = 0x61000033
DT_NEEDED = 1
DT_STRTAB = 5
DT_SYMTAB = 6
DT_STRSZ = 10
DT_SYMENT = 11
DT_PLTGOT = 24
DT_JMPREL = 23
DT_PLTREL = 17
DT_PLTRELSZ = 20
DT_RELA = 7
DT_RELASZ = 8
DT_RELAENT = 9
DT_PLTREL = 17


class ELFSegment:
    def __init__(self, p_type, p_offset, p_vaddr, p_paddr,
                 p_filesz, p_memsz, p_flags, p_align):
        self.p_type = p_type
        self.p_offset = p_offset
        self.p_vaddr = p_vaddr
        self.p_paddr = p_paddr
        self.p_filesz = p_filesz
        self.p_memsz = p_memsz
        self.p_flags = p_flags
        self.p_align = p_align
        self.is_executable = bool(p_flags & 1)
        self.is_writable = bool(p_flags & 2)
        self.is_readable = bool(p_flags & 4)

    def contains_vaddr(self, vaddr):
        return self.p_vaddr <= vaddr < self.p_vaddr + self.p_memsz


def parse_elf_segments(elf_path):
    with open(elf_path, 'rb') as f:
        data = bytearray(f.read())

    if data[:4] != ELF_MAGIC:
        print(f"Error: {elf_path} is not an ELF file")
        return None, None

    if data[4] != 2:
        print(f"Error: Only ELF64 supported, class={data[4]}")
        return None, None

    e_phoff = struct.unpack_from('<Q', data, 0x20)[0]
    e_phentsize = struct.unpack_from('<H', data, 0x36)[0]
    e_phnum = struct.unpack_from('<H', data, 0x38)[0]
    e_entry = struct.unpack_from('<Q', data, 0x18)[0]
    e_shoff = struct.unpack_from('<Q', data, 0x28)[0]
    e_shnum = struct.unpack_from('<H', data, 0x3C)[0]

    print(f"ELF Entry Point: 0x{e_entry:x}")
    print(f"Program headers: offset=0x{e_phoff:x}, count={e_phnum}, size={e_phentsize}")
    print(f"Section headers: offset=0x{e_shoff:x}, count={e_shnum}")
    print()

    segments = []
    dynamic_seg = None
    for i in range(e_phnum):
        phoff = e_phoff + i * e_phentsize
        p_type = struct.unpack_from('<I', data, phoff)[0]
        p_flags = struct.unpack_from('<I', data, phoff + 4)[0]
        p_offset = struct.unpack_from('<Q', data, phoff + 8)[0]
        p_vaddr = struct.unpack_from('<Q', data, phoff + 16)[0]
        p_paddr = struct.unpack_from('<Q', data, phoff + 24)[0]
        p_filesz = struct.unpack_from('<Q', data, phoff + 32)[0]
        p_memsz = struct.unpack_from('<Q', data, phoff + 40)[0]
        p_align = struct.unpack_from('<Q', data, phoff + 48)[0]

        seg = ELFSegment(p_type, p_offset, p_vaddr, p_paddr,
                         p_filesz, p_memsz, p_flags, p_align)
        segments.append(seg)

        if p_type == 1:
            print(f"PT_LOAD: vaddr=0x{p_vaddr:x}, memsz=0x{p_memsz:x}, "
                  f"offset=0x{p_offset:x}, filesz=0x{p_filesz:x}, "
                  f"flags={'R' if seg.is_readable else ''}"
                  f"{'W' if seg.is_writable else ''}"
                  f"{'X' if seg.is_executable else ''}")
        elif p_type == 2:
            print(f"PT_DYNAMIC: vaddr=0x{p_vaddr:x}, memsz=0x{p_memsz:x}, "
                  f"offset=0x{p_offset:x}, filesz=0x{p_filesz:x}")
            dynamic_seg = seg

    return segments, data, dynamic_seg


def find_segment_containing(segments, vaddr):
    for seg in segments:
        if seg.p_type == 1 and seg.contains_vaddr(vaddr):
            return seg
    return None


def vaddr_to_file_offset(segments, vaddr):
    """Translate a virtual address to a file offset using PT_LOAD segments."""
    seg = find_segment_containing(segments, vaddr)
    if seg is None:
        return None
    return seg.p_offset + (vaddr - seg.p_vaddr)


def read_dynamic_tags(data, dynamic_seg):
    """Read DT_* tags from the PT_DYNAMIC segment."""
    if dynamic_seg is None:
        return {}
    offset = dynamic_seg.p_offset
    size = dynamic_seg.p_filesz
    tags = {}
    for i in range(0, size, 16):
        tag = struct.unpack_from('<Q', data, offset + i)[0]
        val = struct.unpack_from('<Q', data, offset + i + 8)[0]
        tags[tag] = val
        if tag == 0:  # DT_NULL
            break
    return tags


def parse_relocations_from_dynamic(data, segments, dynamic_tags):
    """Parse relocations from DT_RELA/DT_JMPREL dynamic tags (no section headers needed)."""
    print("\n" + "=" * 70)
    print("RELOCATION DIAGNOSTIC (from PT_DYNAMIC)")
    print("=" * 70)

    # Determine which relocation tables to use
    rela_offset = dynamic_tags.get(DT_OS_RELA, dynamic_tags.get(DT_RELA, 0))
    rela_size = dynamic_tags.get(DT_OS_RELASZ, dynamic_tags.get(DT_RELASZ, 0))
    jmprel_offset = dynamic_tags.get(DT_OS_JMPREL, dynamic_tags.get(DT_JMPREL, 0))
    jmprel_size = dynamic_tags.get(DT_OS_PLTRELSZ, dynamic_tags.get(DT_PLTRELSZ, 0))

    strtab_offset = dynamic_tags.get(DT_OS_STRTAB, dynamic_tags.get(DT_STRTAB, 0))
    strtab_size = dynamic_tags.get(DT_OS_STRSZ, dynamic_tags.get(DT_STRSZ, 0))
    symtab_offset = dynamic_tags.get(DT_OS_SYMTAB, dynamic_tags.get(DT_SYMTAB, 0))
    symtab_size = dynamic_tags.get(DT_OS_SYMTABSZ, 0)
    sym_entry_size = dynamic_tags.get(DT_OS_SYMENT, dynamic_tags.get(DT_SYMENT, 24))

    print(f"DT_RELA: offset=0x{rela_offset:x}, size=0x{rela_size:x}")
    print(f"DT_JMPREL: offset=0x{jmprel_offset:x}, size=0x{jmprel_size:x}")
    print(f"DT_STRTAB: offset=0x{strtab_offset:x}, size=0x{strtab_size:x}")
    print(f"DT_SYMTAB: offset=0x{symtab_offset:x}, size=0x{symtab_size:x}, entry_size=0x{sym_entry_size:x}")

    def read_string(str_off):
        if strtab_offset == 0 or str_off >= strtab_size:
            return ""
        file_off = vaddr_to_file_offset(segments, strtab_offset + str_off)
        if file_off is None:
            return ""
        end = data.find(b'\x00', file_off)
        if end == -1:
            return ""
        return data[file_off:end].decode('ascii', errors='replace')

    def analyze_table(table_offset, table_size, label):
        if table_offset == 0 or table_size == 0:
            print(f"\n--- {label}: (none) ---")
            return 0, 0
        file_off = vaddr_to_file_offset(segments, table_offset)
        if file_off is None:
            print(f"\n--- {label}: offset 0x{table_offset:x} not in any PT_LOAD segment ---")
            return 0, 0
        count = table_size // 24
        print(f"\n--- {label} ({count} entries) ---")

        inside_count = 0
        outside_count = 0

        for j in range(min(count, 200)):
            roffset = file_off + j * 24
            r_offset = struct.unpack_from('<Q', data, roffset)[0]
            r_info = struct.unpack_from('<Q', data, roffset + 8)[0]
            r_addend = struct.unpack_from('<q', data, roffset + 16)[0]

            r_symbol = r_info >> 32
            r_type = r_info & 0xFFFFFFFF

            seg = find_segment_containing(segments, r_offset)
            inside = seg is not None

            if inside:
                inside_count += 1
                status = "INSIDE"
            else:
                outside_count += 1
                status = "OUTSIDE"

            if j < 20 or not inside:
                name = ""
                if symtab_offset and r_symbol > 0 and sym_entry_size > 0:
                    sym_file_off = vaddr_to_file_offset(segments, symtab_offset + r_symbol * sym_entry_size)
                    if sym_file_off is not None:
                        name_off = struct.unpack_from('<I', data, sym_file_off)[0]
                        name = read_string(name_off)
                print(f"  [{j:4d}] offset=0x{r_offset:016x} symbol={r_symbol:4d} ({name}) "
                      f"type=0x{r_type:08x} addend=0x{r_addend:016x} -> {status}"
                      + (f" (seg={seg.p_vaddr:x}+0x{seg.p_memsz:x})" if seg else ""))

        print(f"  Summary: {inside_count} inside segments, {outside_count} outside segments")
        return inside_count, outside_count

    inside_total = 0
    outside_total = 0
    in_r, out_r = analyze_table(rela_offset, rela_size, "DT_RELA")
    inside_total += in_r
    outside_total += out_r
    in_j, out_j = analyze_table(jmprel_offset, jmprel_size, "DT_JMPREL")
    inside_total += in_j
    outside_total += out_j

    print(f"\nTotal: {inside_total} inside segments, {outside_total} outside segments")
    return inside_total, outside_total


def parse_relocations_from_sections(data, segments):
    """Parse relocations from section headers (fallback for ELFs that have them)."""
    e_shoff = struct.unpack_from('<Q', data, 0x28)[0]
    e_shentsize = struct.unpack_from('<H', data, 0x3A)[0]
    e_shnum = struct.unpack_from('<H', data, 0x3C)[0]
    e_shstrndx = struct.unpack_from('<H', data, 0x3E)[0]

    if e_shoff == 0 or e_shnum == 0:
        print("\nNo section headers present; skipping section-based relocation analysis.")
        return

    print("\n" + "=" * 70)
    print("RELOCATION DIAGNOSTIC (from section headers)")
    print("=" * 70)

    shstrndx_off = e_shoff + e_shstrndx * e_shentsize
    shstr_offset = struct.unpack_from('<Q', data, shstrndx_off + 16)[0]

    def get_section_name(sh_name_off):
        if sh_name_off == 0:
            return ""
        end = data.find(b'\x00', shstr_offset + sh_name_off)
        if end == -1:
            return ""
        return data[shstr_offset + sh_name_off:end].decode('ascii', errors='replace')

    reloc_sections = []
    for i in range(e_shnum):
        shoff = e_shoff + i * e_shentsize
        sh_type = struct.unpack_from('<I', data, shoff)[0]
        sh_name = struct.unpack_from('<I', data, shoff)[0]
        sh_offset = struct.unpack_from('<Q', data, shoff + 16)[0]
        sh_size = struct.unpack_from('<Q', data, shoff + 40)[0]
        sh_name_str = get_section_name(sh_name)

        if sh_type in (4, 9):  # SHT_RELA or SHT_REL
            reloc_sections.append({
                'index': i,
                'name': sh_name_str,
                'type': sh_type,
                'offset': sh_offset,
                'size': sh_size,
            })
            print(f"\nSection[{i}]: {sh_name_str} (type=0x{sh_type:x}, "
                  f"offset=0x{sh_offset:x}, size=0x{sh_size:x})")

    for sec in reloc_sections:
        print(f"\n--- Relocations in {sec['name']} ---")
        count = sec['size'] // 24
        print(f"Total relocations: {count}")

        inside_count = 0
        outside_count = 0

        for j in range(min(count, 200)):
            roffset = sec['offset'] + j * 24
            r_offset = struct.unpack_from('<Q', data, roffset)[0]
            r_info = struct.unpack_from('<Q', data, roffset + 8)[0]
            r_addend = struct.unpack_from('<q', data, roffset + 16)[0]

            r_symbol = r_info >> 32
            r_type = r_info & 0xFFFFFFFF

            seg = find_segment_containing(segments, r_offset)
            inside = seg is not None

            if inside:
                inside_count += 1
                status = "INSIDE"
            else:
                outside_count += 1
                status = "OUTSIDE"

            if j < 20 or not inside:
                print(f"  [{j:4d}] offset=0x{r_offset:016x} symbol={r_symbol:4d} "
                      f"type=0x{r_type:08x} addend=0x{r_addend:016x} -> {status}"
                      + (f" (seg={seg.p_vaddr:x}+0x{seg.p_memsz:x})" if seg else ""))

        print(f"  Summary: {inside_count} inside segments, {outside_count} outside segments")


def check_addresses(segments):
    print("\n" + "=" * 70)
    print("ADDRESS DIAGNOSTIC - Specific Addresses of Interest")
    print("=" * 70)

    test_addresses = [
        0xD15851E8,
        0x5C4DEE52D,
        0x60F4C0,
        0xAF31C7,
        0xAFDDAB,
        0xAFDDAC,
        0xAFDDAD,
    ]

    for addr in test_addresses:
        seg = find_segment_containing(segments, addr)
        if seg:
            offset_in_seg = addr - seg.p_vaddr
            file_offset = seg.p_offset + offset_in_seg
            print(f"  0x{addr:016x}: INSIDE segment (vaddr=0x{seg.p_vaddr:x}, "
                  f"memsz=0x{seg.p_memsz:x}), offset_in_seg=0x{offset_in_seg:x}, "
                  f"file_offset=0x{file_offset:x}")
        else:
            print(f"  0x{addr:016x}: OUTSIDE all PT_LOAD segments")

    print("\n" + "=" * 70)
    print("DIAGNOSTIC COMPLETE")
    print("=" * 70)


def main():
    parser = argparse.ArgumentParser(description='ELF Relocation Diagnostic Tool')
    parser.add_argument('elf_file', help='Path to PS4 ELF file')
    args = parser.parse_args()

    segments, data, dynamic_seg = parse_elf_segments(args.elf_file)
    if segments is None:
        sys.exit(1)

    print("\n" + "=" * 70)
    print("CRASH ADDRESS ANALYSIS")
    print("=" * 70)

    crash_addrs = [
        0xD15851E8,
        0x5C4DEE52D,
        0x60F4C0,
        0xAF31C7,
        0xAFDDAB,
        0xAFDDAC,
        0xAFDDAD,
    ]

    for addr in crash_addrs:
        seg = find_segment_containing(segments, addr)
        if seg:
            offset_in_seg = addr - seg.p_vaddr
            print(f"  0x{addr:016x}: INSIDE segment at offset 0x{offset_in_seg:x}"
                  f" (seg vaddr=0x{seg.p_vaddr:x})")
        else:
            print(f"  0x{addr:016x}: OUTSIDE all PT_LOAD segments")

    # Try dynamic-tag-based relocation analysis first (works without section headers)
    if dynamic_seg is not None:
        dynamic_tags = read_dynamic_tags(data, dynamic_seg)
        parse_relocations_from_dynamic(data, segments, dynamic_tags)

    # Also try section-header-based analysis if available
    e_shoff = struct.unpack_from('<Q', data, 0x28)[0]
    e_shnum = struct.unpack_from('<H', data, 0x3C)[0]
    if e_shoff != 0 and e_shnum != 0:
        parse_relocations_from_sections(data, segments)

    check_addresses(segments)


if __name__ == '__main__':
    main()