#!/usr/bin/env python3
import serial
from evdev import UInput, AbsInfo, ecodes as e

AXES = [e.ABS_X, e.ABS_Y, e.ABS_Z, e.ABS_RX, e.ABS_RY, e.ABS_RZ]
cap = {e.EV_ABS: [(a, AbsInfo(1500, 1000, 2000, 0, 0, 0)) for a in AXES]}
ui = UInput(cap, name="FS-CT6B Trainer")
ser = serial.Serial("/dev/ttyUSB0", 115200, timeout=1)

buf = bytearray()
while True:
    buf += ser.read(64)
    while len(buf) >= 18:
        if buf[0] != 0x55 or buf[1] != 0xFC:
            del buf[0]
            continue
        f = buf[2:18]
        if sum(f[:14]) != (f[14] << 8 | f[15]):
            del buf[0]
            continue
        ch = [(f[i] << 8) | f[i + 1] for i in range(0, 12, 2)]
        del buf[:18]
        for a, v in zip(AXES, ch):
            ui.write(e.EV_ABS, a, max(1000, min(2000, v)))
        ui.syn()
