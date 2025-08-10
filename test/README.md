# The `airformat` Attribute Plugin Test

+ Test architectures: `x86_64`, `armhf`, `aarch64`, `riscv64`
+ Test versions     : `10`, `11`, `12`, `13`, `14`

1. Method:
   + A `base` image made from `ubuntu:24.04` and compilers.
   + Multiple specific-image with a compiler and it version 
   + built from `base` image.
   + A `bash` script that automates testing by using images.

2. Result:
   + Not found any issue between different versions of same arch.
   + Found data type mismatches between different architectures.
   + Saved the current test results for each specific architecture.

3. Data type mismatches

    C                x86_64            armhf                aarch64              riscv64
--------          ------------      -----------          -------------        -------------
char              `int`             `int`                `int`                `int`
short             `int`             `int`                `int`                `int`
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
 
4. How to solve?
   + Determine the data type mismatch and save it.
   + Reconsider the attribute plugin source file and 
     then determine required solution.

