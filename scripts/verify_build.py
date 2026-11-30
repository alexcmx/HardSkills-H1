#!/usr/bin/env python3
"""Static binary checks; not a substitute for a hardware test."""
from pathlib import Path
import struct
import subprocess

root = Path(__file__).resolve().parents[1]
elf = root / 'build/firmware.elf'
blob = (root / 'build/firmware.bin').read_bytes()
symbols = {}
for line in subprocess.check_output(['arm-none-eabi-nm', str(elf)], text=True).splitlines():
    fields = line.split()
    if len(fields) == 3:
        symbols[fields[2]] = (int(fields[0], 16), fields[1])
vectors = struct.unpack_from('<16I', blob)
assert vectors[0] == 0x20010000, hex(vectors[0])
for index, name in [(1, 'Reset_Handler'), (11, 'SVC_Handler'), (14, 'PendSV_Handler'), (15, 'SysTick_Handler')]:
    address, kind = symbols[name]
    assert kind in ('T', 'W') if name == 'Reset_Handler' else kind == 'T', (name, kind)
    assert vectors[index] == address | 1, (name, hex(vectors[index]), hex(address))
    assert 0x08000000 <= address < 0x08080000
assert len(blob) < 512 * 1024
assert symbols['_ebss'][0] <= 0x20010000 - 2048
print('PASS: flash image, initial SP, Reset/SVC/PendSV/SysTick vectors, SRAM stack reserve')
print(f'BIN: {len(blob)} bytes; hardware execution NOT tested')
