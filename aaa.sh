#!/bin/bash

sudo ./test-plugin.sh build riscv64 all
sudo ./test-plugin.sh list riscv64 all
sudo ./test-plugin.sh run riscv64 all