@echo off
setlocal
set PATH=%USERPROFILE%\.pico-sdk\tools\2.2.0\pioasm;%USERPROFILE%\.pico-sdk\toolchain\14_2_Rel1\bin;%USERPROFILE%\.pico-sdk\picotool\2.2.0-a4\picotool;%USERPROFILE%\.pico-sdk\cmake\v3.31.5\bin;%USERPROFILE%\.pico-sdk\ninja\v1.12.1;%USERPROFILE%\.pico-sdk\openocd\0.12.0+dev;C:\Program Files\Git\usr\bin;%PATH%
set MICROPY_MPYCROSS=..\..\..\mpy-cross\build\mpy-cross.exe
rd /s /q build
md build
cd build
cmake .. -G Ninja -DMICROPY_BOARD=RPI_PICO_W -DPICO_SDK_PATH=..\..\lib\pico-sdk -DPICO_TOOLCHAIN_PATH=%USERPROFILE%\.pico-sdk\toolchain\14_2_Rel1\bin
py ..\_fixbuild.py
ninja
