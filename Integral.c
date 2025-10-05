#include <stdbool.h>
#include <stdlib.h>
#include <stdint.h>
#include <math.h>
#include "Integral.h"

Integral* createIntegral(double (*f)(double)) {
    Integral* integral = malloc(sizeof(Integral));
    integral->function = f;
    return integral;
}

double calculate(Integral* f, double x) {
    return f->function(x);
}

double linear(double x) {
    return x;
}

double quadratic(double x) {
    return x*x;
}

double cubic(double x) {
    return x*x*x;
}

double custom(double x) {
    return (5.5*x*x*x - 4*x*x + 2*x - 7);
}

double rightRienman(Integral* f, double rightRange, double leftRange, double h) {
    double result = 0;
    for(int x = rightRange; x <= leftRange; x+=h) {
        result += calculate(f, x)*h;
    }
    return result;
}

double leftRienman(Integral* f, double rightRange, double leftRange, double h) {
    double result = 0;
    for(int x = leftRange; x >= rightRange; x-=h) {
        result += calculate(f, x)*h;
    }
    return result;
}

double midRienman(Integral* f, double rightRange, double leftRange, double h) {
    double result = 0;
    for(int x = (rightRange + h/2); x <= leftRange; x+=h) {
        result += calculate(f, x)*h;
    }
    return result;
}
