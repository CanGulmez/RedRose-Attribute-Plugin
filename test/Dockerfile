# Base test image for testing 'airformat' attribute plugin

FROM ubuntu:24.04

# Update initial repositories
RUN apt update

# Common utility packages
RUN apt install -y \
    apt-utils make bash vim pkg-config

# Native compilers (x86_64)
RUN apt install -y \
    gcc-10 gcc-11 gcc-12 gcc-13 gcc-14 \
    g++-10 g++-11 g++-12 g++-13 g++-14 \
    gcc-10-plugin-dev gcc-11-plugin-dev \
    gcc-12-plugin-dev gcc-13-plugin-dev \
    gcc-14-plugin-dev

# ARM, hard-floating 32-bit, compilers (armhf)  
RUN apt install -y \
    gcc-10-arm-linux-gnueabihf gcc-11-arm-linux-gnueabihf \
    gcc-12-arm-linux-gnueabihf gcc-13-arm-linux-gnueabihf \
    gcc-14-arm-linux-gnueabihf \
    g++-10-arm-linux-gnueabihf g++-11-arm-linux-gnueabihf \
    g++-12-arm-linux-gnueabihf g++-13-arm-linux-gnueabihf \
    g++-14-arm-linux-gnueabihf 

# 64-bit ARM compilers (aarch64)
RUN apt install -y \
    gcc-10-aarch64-linux-gnu gcc-11-aarch64-linux-gnu \
    gcc-12-aarch64-linux-gnu gcc-13-aarch64-linux-gnu \
    gcc-14-aarch64-linux-gnu \
    g++-10-aarch64-linux-gnu g++-11-aarch64-linux-gnu \
    g++-12-aarch64-linux-gnu g++-13-aarch64-linux-gnu \
    g++-14-aarch64-linux-gnu 

# 64-bit RISCV compilers (riscv64)
RUN apt install -y \
    gcc-10-riscv64-linux-gnu gcc-11-riscv64-linux-gnu \
    gcc-12-riscv64-linux-gnu gcc-13-riscv64-linux-gnu \
    gcc-14-riscv64-linux-gnu \
    g++-10-riscv64-linux-gnu g++-11-riscv64-linux-gnu \
    g++-12-riscv64-linux-gnu g++-13-riscv64-linux-gnu \
    g++-14-riscv64-linux-gnu 

# GMP (GNU Multiple Precision Arithmetic Library)
RUN apt install -y \
    libgmp-dev libmpc-dev

# Memory tracker with valgrind program
RUN apt install -y \
    valgrind

# Building GCC from Source with Plugin Support

# RUN apt install -y \
#     tar git build-essential gawk texinfo bison flex wget \
#     wget https://ftp.gnu.org/gnu/gcc/gcc-13.3.0/gcc-13.3.0.tar.xz \
#     tar -xf gcc-13.3.0.tar.xz \ 
#     cd gcc-13.3.0 \
#     ./configure \
#         --host=x86_64-linux-gnu \         
#         --target=arm-linux-gnueabihf \ 
#         --enable-plugin \ 
#         --prefix=/opt \
#     make -j$(nproc) \ 
#     make install
