#include <stdbool.h>
#include <stdlib.h>
#include <stdint.h>
#include <math.h>

typedef struct {
    double (*function)(double);
}Integral;

