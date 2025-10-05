#include <stdbool.h>
#include <stdlib.h>
#include <stdint.h>
#include <math.h>
#include "Matrix.c"
#include "Integral.c"

int main() {
    Matrix* a = createMatrix(3, 3);
    Matrix* c;
    printM(a);
     printf("determinant of matrix a is: %f", det(a));
    printf("\n");
    printf("\n");
    printf("\n");
    for (int i = 0; i < a->cols; i++) {
        for(int j = 0; j < a->rows; j++) {
            set(a, i, j, 3.0);
        }
    }
    printM(a);
    printf("\n");
    printf("\n");
    printf("\n");
    printf("is matrix a a Square? %s\n", isSquare(a) ? "Yes!" : "No." );
    printf("\n");
    printf("\n");
    printf("\n");
    printf("determinant of matrix a is: %f", det(a));
    printf("\n");
    printf("\n");
    printf("\n");
    c = multS(a, 2);
    printM(c);
    printf("\n");
    printf("\n");
    printf("\n");
    c = subS(a, 3.0);
    printf("\n");
    printf("\n");
    printf("\n");
    printM(c);
    printf("\n");
    printf("\n");
    printf("\n");
    c = addS(a, -1.5);
    printM(c);
    printf("\n");
    printf("\n");
    printf("\n");
    Matrix* b = createMatrix(3, 2);
    for (int i = 0; i < b->rows; i++) {
        for(int j = 0; j < b->cols; j++) {
            set(b, i, j, 3.0);
        }
    }
    printM(b);
    printf("\n");
    printf("\n");
    printf("\n");
    printf("is matrix b a Square? %s\n", isSquare(b) ? "Yes!" : "No." );
    printf("\n");
    printf("\n");
    printf("\n");
    printf("determinant of matrix b is: %f", det(b));
    printf("\n");
    printf("\n");
    printf("\n");
    b = trans(b);
    printM(b);
    printf("\n");
    printf("\n");
    printf("\n");
    b = mult(a, b);
    printM(b);
    printf("\n");
    printf("\n");
    printf("\n");
    printf("determinant of matrix b is: %f", det(b));
    printf("\n");
    printf("\n");
    printf("\n");
    c = add(a, b);
    printM(c);
    printf("\n");
    printf("\n");
    printf("\n");
    c = sub(a, b);
    printM(c);
    printf("\n");
    printf("\n");
    printf("\n");
    for (int i = 0; i < b->rows; i++) {
        for(int j = 0; j < b->cols; j++) {
            set(c, i, j, 2*(i-1) + 4 - 3*j);
        }
    }
    set(c, 0, 2, 4);
    printM(c);
    printf("the determinant of the matrix c is: %f\n", det(c));
    printf("\n");
    printf("\n");
    printf("\n");
    printf("c is being inverted");
    c = getInverse(c);
    printM(c);
    printf("the determinant of the matrix c is: %f\n", det(c));
    printf("\n");
    printf("\n");
    printf("\n");
    printf("c is being inverted");
    c = getInverse(c);
    printM(c);
    printf("the determinant of the matrix c is: %f\n", det(c));
    printf("\n");
    printf("\n");
    printf("\n");
    
    Integral* in = createIntegral(&cubic);
    printf("%f\n", rightRienman(in, -3, 5, 1));

    return 0;
}