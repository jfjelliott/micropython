@echo off
rd /s /q build
md build
cd build
cmake .. -G Ninja -DMICROPY_BOARD=RPI_PICO_W -DPICO_SDK_PATH=../../lib/pico-sdk -DPICO_TOOLCHAIN_PATH=C:/Users/jfjel/.pico-sdk/toolchain/14_2_Rel1/bin
py ..\_fixbuild.py
ninja
