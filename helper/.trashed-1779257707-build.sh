#!/data/data/ru.iiec.cxxdroid/files/usr/bin/bash

# Define macro to disable GLES 1.x, forcing GLES 2.0 only
DEFINES="-DSDL_VIDEO_RENDER_OGL_ES=0 -DSDL_VIDEO_RENDER_OGL_ES2=1"

# Include path
INCLUDE="-I/data/data/ru.iiec.cxxdroid/files/sysroot/include/SDL2"

# Linker flags
LIBS=" \
    /data/data/ru.iiec.cxxdroid/files/sysroot/lib/libSDL2.a \
    /data/data/ru.iiec.cxxdroid/files/sysroot/lib/libSDL2_image.a \
    -lGLESv2 -lEGL -llog -landroid -lz -ljnigraphics \
    -ljpeg -lpng -ltiff -lwebp \
"

clang++ test.cxx graphics.cpp $DEFINES $INCLUDE $LIBS -o my_program && ./my_program