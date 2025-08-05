# GCC 12.x.x - Test 1

FROM gcc:latest

WORKDIR /plugin-gcc12-test1

COPY . .

RUN gcc main.c -o main -fplugin=./plugin.so
