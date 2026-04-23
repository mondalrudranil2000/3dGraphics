#!/usr/bin/env python3
import subprocess
import os

# List your source files here (like Python imports!)
sources = [
    "src/test.cpp",
    "src/graphics.cpp", 
]

# Build command
cmd = ["clang++"] + sources + ["-o", "game"] + [
    "-I/data/data/ru.iiec.cxxdroid/files/sysroot/include/SDL2",
    "/data/data/ru.iiec.cxxdroid/files/sysroot/lib/libSDL2.a",
    "-lGLESv2", "-lEGL", "-llog", "-landroid", "-lz"
]

# Compile
result = subprocess.run(cmd)
if result.returncode == 0:
    print("✅ Build successful! Running...")
    subprocess.run(["./game"])
else:
    print("❌ Build failed")