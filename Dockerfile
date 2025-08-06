# Dockerfile for testing 'airformat' attribute plugin

FROM ubuntu:24.04

ARG COMPILER=gcc
ARG VERSION=13

# RUN dpkg --add-architecture armhf

RUN apt update && apt install -y \
    software-properties-common bash make vim pkg-config \
    apt-utils

RUN apt update && apt install -y \
    gcc-10 gcc-11 gcc-12 gcc-13 gcc-14 \
    g++-10 g++-11 g++-12 g++-13 g++-14 \
    gcc-10-arm-linux-gnueabihf gcc-11-arm-linux-gnueabihf \
    gcc-12-arm-linux-gnueabihf gcc-13-arm-linux-gnueabihf \
    gcc-14-arm-linux-gnueabihf \
    g++-10-arm-linux-gnueabihf g++-11-arm-linux-gnueabihf \
    g++-12-arm-linux-gnueabihf g++-13-arm-linux-gnueabihf \
    g++-14-arm-linux-gnueabihf 
   #  libgmp-dev:armhf libgmpfr-dev:armhf libmpc-dev:armhf 
 
WORKDIR /app
COPY . /app/

CMD ["make" "COMPILER=gcc" "VERSION=13"]
 