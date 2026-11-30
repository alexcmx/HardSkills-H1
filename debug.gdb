file build/firmware.elf
target extended-remote localhost:3333
monitor reset halt
# Firmware is NOT flashed automatically. Use `load` explicitly if needed.
tbreak main
continue
