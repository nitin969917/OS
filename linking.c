//complex.c
#include <stdio.h>

// Structure to hold a complex number
struct Complex {
    float real;
    float img;
};

// Function to add two complex numbers
struct Complex add_complex(struct Complex a, struct Complex b) {
    struct Complex result;
    result.real = a.real + b.real;
    result.img = a.img + b.img;
    return result;
}

// Function to multiply two complex numbers
struct Complex mul_complex(struct Complex a, struct Complex b) {
    struct Complex result;
    result.real = (a.real * b.real) - (a.img * b.img);
    result.img = (a.real * b.img) + (a.img * b.real);
    return result;
}

//test.c

#include <stdio.h>

// We must define the structure and functions so the compiler knows them
struct Complex {
    float real;
    float img;
};

struct Complex add_complex(struct Complex a, struct Complex b);
struct Complex mul_complex(struct Complex a, struct Complex b);

int main() {
    struct Complex c1 = {3.0, 2.0}; // 3 + 2i
    struct Complex c2 = {1.0, 7.0}; // 1 + 7i
    
    struct Complex sum = add_complex(c1, c2);
    struct Complex prod = mul_complex(c1, c2);

    printf("Sum: %.1f + %.1fi\n", sum.real, sum.img);
    printf("Product: %.1f + %.1fi\n", prod.real, prod.img);

    return 0;
}

//gcc -c complex.c -o complex.o
//ar rcs libcomplex.a complex.o
//gcc test.c -L. -lcomplex -o test



//math.c
#include <stdio.h>
#include <math.h>

// Structure for a complex number
struct Complex {
    float real;
    float img;
};

// Function for Absolute Value (Magnitude): sqrt(a^2 + b^2)
float abs_complex(struct Complex c) {
    return sqrt((c.real * c.real) + (c.img * c.img));
}

// Function for Power (Squaring the complex number: c^2)
struct Complex power_complex(struct Complex c) {
    struct Complex result;
    result.real = (c.real * c.real) - (c.img * c.img);
    result.img = 2 * c.real * c.img;
    return result;
}

//test.c
#include <stdio.h>

struct Complex {
    float real;
    float img;
};

// Function declarations
float abs_complex(struct Complex c);
struct Complex power_complex(struct Complex c);

int main() {
    struct Complex c1 = {3.0, 4.0}; // 3 + 4i

    float magnitude = abs_complex(c1);
    struct Complex squared = power_complex(c1);

    printf("Magnitude: %.2f\n", magnitude);
    printf("Square: %.2f + %.2fi\n", squared.real, squared.img);

    return 0;
}

//gcc -fPIC -shared -o libmath.so math.c -lm
//gcc test.c -L. -lmath -Wl,-rpath,. -o test


//geometry.c
#include <math.h>

// Magnitude: sqrt(a^2 + b^2)
double magnitude(double a, double b) {
    return sqrt((a * a) + (b * b));
}

// Phase Angle: atan2(b, a)
double phase(double a, double b) {
    return atan2(b, a); 
}


//main.c
#include <stdio.h>

// Declarations
double magnitude(double a, double b);
double phase(double a, double b);

int main() {
    double real = 3.0, imag = 4.0;

    printf("For complex number %.1f + %.1fi:\n", real, imag);
    printf("Magnitude: %.2f\n", magnitude(real, imag));
    printf("Phase Angle: %.2f radians\n", phase(real, imag));

    return 0;
}

// Build & Run Static Version
// Method A
// gcc -c geometry.c -o geometry.o
// ar rcs libgeometry.a geometry.o
// gcc main.c -L. -lgeometry -lm -o test_static
// ./test_static

// Build & Run Dynamic Version
// Method B
// gcc -fPIC -shared -o libgeometry.so geometry.c -lm
// gcc main.c -L. -lgeometry -Wl,-rpath,. -o test_dynamic
// ./test_dynamic