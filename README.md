## The `redrose` Attribute Plugin Implementation

This project covers the writing new attribute plugin to change the behaviour of compiler 
for function declarations that defined with this attribute. Shortly, this attribute gives 
extra functionalities to compiler by making inspecting format specifiers, compare it with 
heading arguments, check argument status or simalar things.

To use this attribute plugin, you have to build the source code as dynamic library and 
then compile the target program with this library as specifiying `--fplugin` option.

### Test Limits

The test source file is at `./test/test.c`. If you want to change, EDIT the 
`Makefile`. Current testing logic supports these architectures:

+ `native` (x86_64) 
+ `armhf`
+ `aarch64`
+ `riscv64`

And each architecture also can be testing with version from `10` to `14`.

### Test from Local Environment

To test the plugin locally, previously you need to install the required native- or 
cross-compiler and its version. For example, if you want to test with ARM 64-bit 
compiler, install:

```bash
# If possible, use cross-compiler's plugin-dev library, otherwise, just go 
# with native-compiler's one.
sudo apt install -y gcc-<version>-plugin-dev gcc-<version>-aarch64-linux-gnu
```

And then run the `Makefile` by giving the appropriate architecture and its version:

```bash
make ARCH=<arch> VERSION=<version>
```

### Test from Docker Containers

The better way to test this attribute plugin is to use the Docker containers. There is a
`base` image at `./test/Dockerfile`. This image includes the all supported  architectures
and its versions. Don't need to install any compiler and its version on local 
environment. To build the `base` image, just run:

```bash
docker build -t base ./test		# Don't change the image name!
```
 
There is a second `Dockerfile` at the top directory to build the specific images:

```bash
docker build -t <image-name> --build-arg ARCH=<arch> --build-arg VERSION=<version> .
docker run <image-name>
```

### Test from Bash Script

Despite testing the plugin can be done with solid `make` and `docker`, the proper way is
to use `./test-plugin.sh` script. This script hides the all details. Don't forget that
this script uses `base` image so that make sure it exists! 

Usage: `sudo ./test-plugin.sh [OPERATION] [ARCH] [VERSION]`

Supported operations: `build`, `run`, `list`, `remove`
Supported architectures: `armhf`, `aarch64`, `riscv64`, `native` (x86_64)
Supported versions: `10`, `11`, `12`, `13`, `14`

To build, list, run and remove a specific architecture and a specific version:

```bash
sudo ./test-plugin.sh build <arch> <version>
sudo ./test-plugin.sh list <arch> <version>
sudo ./test-plugin.sh run <arch> <version>
sudo ./test-plugin.sh remove <arch> <version>
```

To build, list, run and remove a specific architecture with all versions:

```bash
sudo ./test-plugin.sh build <arch> all
sudo ./test-plugin.sh list <arch> all
sudo ./test-plugin.sh run <arch> all
sudo ./test-plugin.sh remove <arch> all
```

To build, list, run and remove the whole architectures and versions:

```bash
sudo ./test-plugin.sh all all all
```

For example, below is the test result from x86_64 arch and gcc 14:

![RedRose Attribute Plugin - Test Result](docs/test_result.png)
