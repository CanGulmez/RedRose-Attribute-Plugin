# Base test image for testing 'airformat' attribute plugin

FROM ubuntu:24.04

# RUN dpkg --add-architecture armhf && \
#     dpkg --add-architecture arm64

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

# ARM, hard-floating, compiler (armhf)  
RUN apt install -y \
    gcc-10-arm-linux-gnueabihf gcc-11-arm-linux-gnueabihf \
    gcc-12-arm-linux-gnueabihf gcc-13-arm-linux-gnueabihf \
    gcc-14-arm-linux-gnueabihf \
    g++-10-arm-linux-gnueabihf g++-11-arm-linux-gnueabihf \
    g++-12-arm-linux-gnueabihf g++-13-arm-linux-gnueabihf \
    g++-14-arm-linux-gnueabihf 
    # gcc-10-arm-linux-gnueabihf-plugin-dev \
    # gcc-11-arm-linux-gnueabihf-plugin-dev \
    # gcc-12-arm-linux-gnueabihf-plugin-dev \
    # gcc-13-arm-linux-gnueabihf-plugin-dev \
    # gcc-14-arm-linux-gnueabihf-plugin-dev 

# 64-bit ARM compilers (aarch64)
RUN apt install -y \
    gcc-10-aarch64-linux-gnu gcc-11-aarch64-linux-gnu \
    gcc-12-aarch64-linux-gnu gcc-13-aarch64-linux-gnu \
    gcc-14-aarch64-linux-gnu \
    g++-10-aarch64-linux-gnu g++-11-aarch64-linux-gnu \
    g++-12-aarch64-linux-gnu g++-13-aarch64-linux-gnu \
    g++-14-aarch64-linux-gnu 
    # gcc-10-aarch64-linux-gnu-plugin-dev \
    # gcc-11-aarch64-linux-gnu-plugin-dev \
    # gcc-12-aarch64-linux-gnu-plugin-dev \
    # gcc-13-aarch64-linux-gnu-plugin-dev \
    # gcc-14-aarch64-linux-gnu-plugin-dev 

# 64-bit RISCV compilers (riscv64)
RUN apt install -y \
    gcc-10-riscv64-linux-gnu gcc-11-riscv64-linux-gnu \
    gcc-12-riscv64-linux-gnu gcc-13-riscv64-linux-gnu \
    gcc-14-riscv64-linux-gnu \
    g++-10-riscv64-linux-gnu g++-11-riscv64-linux-gnu \
    g++-12-riscv64-linux-gnu g++-13-riscv64-linux-gnu \
    g++-14-riscv64-linux-gnu 
    # gcc-10-riscv64-linux-gnu-plugin-dev \
    # gcc-11-riscv64-linux-gnu-plugin-dev \
    # gcc-12-riscv64-linux-gnu-plugin-dev \
    # gcc-13-riscv64-linux-gnu-plugin-dev \
    # gcc-14-riscv64-linux-gnu-plugin-dev \

# RUN apt install -y \
#     libgmp-dev:armhf libgmpfr-dev:armhf libmpc-dev:armhf
