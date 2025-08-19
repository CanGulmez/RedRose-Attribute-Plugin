# The `airformat` Attribute Plugin Test

Test architectures: `x86_64` (native) , `armhf`, `aarch64`, `riscv64`
Test versions     : `10`, `11`, `12`, `13`, `14`

1. Method:
   + A `base` image made from `ubuntu:24.04` and native- and cross-compilers with different versions.
   + Multiple specific-image (like aarch64-12) with a compiler and its version built from base image.
   + A bash script that automates testing by using images. Detailed description is below.
 
2. Quick Results
   + No found data type mismatch between different versions of same compiler.
   + But found several type mismatch between different architectures. Some of these are normal
     (like 32-bit and 64-bit differences), but some are anormal and unusual due to difference 
     between build-time and compile-time tools. (Read third and fourth paragraph to figure it out.) 
   + Apart from data mismatches, attribute responds similarly for other all conditions (like for
     wrong attribute declaration, argument checking, etc.)

3. Data type mismatches

    C                x86_64            armhf                aarch64              riscv64
--------          ------------      -----------          -------------        -------------
char              int               int                  int                  int
short             int               int                  int                  int
int               int               int                  int                  int
long              long              `int`                long                 long
double            double            double               double               double
long double       long double       `double`             `floating-point`     `floating-point`
unsigned char     `int`             `int`                `int`                `int`
unsigned short    `int`             `int`                `int`                `int`
unsigned int      unsigned int      unsigned int         unsigned int         unsigned int
unsigned long     unsigned long     `unsigned int`       unsigned long        unsigned long
char*             char*             `unsigned char*`     `unsigned char*`     `unsigned char*`
int*              int*              int*                 int*                 int*
double*           double*           double*              double*              double*
long double*      long double*      `double*`            long double*         long double*
void*             void*             void*                void*                void*
void**            void**            void**               void**               void**
unsigned char*    unsigned char*    unsigned char*       unsigned char*       unsigned char*
unsigned int*     unsigned int*     unsigned int*        unsigned int*        unsigned int*
char[]            char[]            `unsigned char[]`    `unsigned char[]`    `unsigned char[]`
int[]             int[]             int[]                int[]                int[]
double[]          double[]          double[]             double[]             double[]
long double[]     long double[]     `double[]`           `struct`             `struct`
unsigned char[]   unsigned char[]   unsigned char[]      unsigned char[]      unsigned char[]
unsigned int[]    unsigned int      unsigned int[]       unsigned int         unsigned int[]
struct            struct            struct               struct               struct
enum              `unsigned int`    `unsigned int`       `unsigned int`       `unsigned int`

3. Understanding normal data type mismatches?
   The reason of these mismatches are clear: `architecture-dependent stuffs`. For example, in
   64-bit systems, `long` is defined but in 32-bit, there is not. So mismatches occur usually
   32-bit and 64-bit differences. 

4. What is source of anormal and weird data mismatches?
   The core reason of this is that the plugin library `always` are being building with host
   (`x86_64`) compiler and test program that will be compiled with this plugin library is 
   being compiling with cross-compilers. Suppose that the plugin is built with x86_64 plugin
   library and test program will be compiled with aarch64 compiler. In this case, aarch64
   maybe work correctly.

   Another possible reason is, as I said before, architecture-dependent stuffs. For now, 
   I cannot find any of them. But considering the variaty of cross-compilers, probably there
   should be.

   The main reason to choose this method is mendatory for now: there is no built plugin-dev 
   library for cross-compilers. Just host has it.

5. How to solved data type mismatches `temporarily`?
   At build-time of test program with plugin library (.so), used the `-fplugin-arg-plugin`
   option. Makefile set this option according to command line passed to bash script (so passed
   to Docker's `--build-arg` option and Makefile). In plugin library, this option is passed
   to related plugin API structure and read from there.

   I've stated this way as `not safe` because of limitations. For example, if new architecture 
   is defined, let's say MIPS, the plugin should be enhanced and be tested again and again.
   `Change this usage with safe way in further`. 

6. Correct and `safe` way to solve type mismatches
   The safest way is to recompile the GCC from source code for cross-compilers with 
   `--plugin-enable` option. This is long and complex way. It should be done for all compiler
   architectures and versions hand by hand.  

7. Working with test script
   There is a `test-plugin.sh` script that automates every test. It is self-explanary. Usage is
   as following:
   
   `sudo ./test-plugin.sh [OPEATION] [ARCH] [VERSION]`

   It takes three command line arguments:
   + `OPERATION` decides what type of operation will be done. It can be `build`, `run`, `list`,
     `remove` or `all` (to make the four preceding operations).
   + `ARCH` decides that which cross-compiler will be run. It can be `native` (x86_64), `armhf`
     (ARM, hard-floating, 32-bit), `aarch64` (ARM 64-bit), `riscv64` (RISCV 64-bit) or `all`
     (to represent all architectures).
   + `VERSION` decides the version of cross compiler and can be `10`, `11`, `12`, `13`, `14`,
     or `all` (to define all versions).

   Note: Run this script as `root` user.

   After passed command-line argument, the script will parse it and then call the corresponding
   function declaration/s to take action. This script basically run the Dockerfiles with 
   different `--build-arg` options. After that, the all control will be go to Docker engine.

8. The engine under everthing: Docker images
   As I said before, in testing phase, multiple images (one is `base` which is constant) are
   being created, run, and removed. The underlaying process is all about how Docker images work.
   Base image contains the everthing that a test can be done. Over base image, we specify the
   architecture and version of compilers and create multiple small, specific-for-one-test, and
   probably remove after test finished.
