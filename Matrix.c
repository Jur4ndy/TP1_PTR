#include <stdbool.h>
#include <stdlib.h>
#include <stdint.h>
#include <math.h>
#include "Matrix.h"


Matrix* createMatrix(int m, int n) {
    Matrix* matrix = malloc(sizeof(Matrix));
    matrix->rows = m;
    matrix->cols = n;
    matrix->data = malloc(sizeof(double*)*m*n);

    for (int i = 0; i < m * n; i++) {
        matrix->data[i] = 0.0;
    }
    return matrix;
}

double get(Matrix* matrix, int i, int j) {
    return matrix->data[i*matrix->cols + j];
}

void set(Matrix* matrix, int i, int j, double value) {
    matrix->data[i*matrix->cols+ j] = value;
}

void printM(Matrix* a) {
     for (int i = 0; i < a->rows; i++) {
        printf("[");
        for (int j = 0; j < a->cols; j++) {
            double aux = get(a, i, j);
            if(j < a->cols-1)   printf("%f\t", aux);
            else    printf("%f", aux);
        }
        printf("]\n");
    }
}

Matrix* add(Matrix* a, Matrix* b) {
    if (a != NULL && b != NULL && a->rows == b->rows && a->cols == b->cols) {
        Matrix* matrix = createMatrix(a->rows, b->cols);
        for (int i = 0; i < matrix->rows; i++) {
            for (int j = 0; j < matrix->cols; j++) {
                set(matrix, i, j, get(a, i, j) + get(b, i, j));
            }
        }
        return matrix;
    }
    return NULL;
}

Matrix* addS(Matrix* a, double b) {
    if (a != NULL) {
        Matrix* matrix = createMatrix(a->rows, a->cols);
        for (int i = 0; i < matrix->rows; i++) {
            for (int j = 0; j < matrix->cols; j++) {
                set(matrix, i, j, get(a, i, j) + b);
            }
        }
        return matrix;
    }
    return NULL;
}

Matrix* sub(Matrix* a, Matrix* b) {
    if (a != NULL && b != NULL && a->rows == b->rows && a->cols == b->cols) {
        Matrix* matrix = createMatrix(a->rows, b->cols);
        for (int i = 0; i < matrix->rows; i++) {
            for (int j = 0; j < matrix->cols; j++) {
                set(matrix, i, j, get(a, i, j) - get(b, i, j));
            }
        }
        return matrix;
    }
    return NULL;
}

Matrix* subS(Matrix* a, double b) {
    if (a != NULL) {
        Matrix* matrix = createMatrix(a->rows, a->cols);
        for (int i = 0; i < matrix->rows; i++) {
            for (int j = 0; j < matrix->cols; j++) {
                set(matrix, i, j, get(a, i, j) - b);
            }
        }
        return matrix;
    }
    return NULL;
}

Matrix* mult(Matrix* a, Matrix* b) {
    if (a != NULL && b != NULL) {
        double aux = 0;
        Matrix* matrix = createMatrix(a->rows, b->cols);
        for (int i = 0; i < matrix->rows; i++) {
            for (int j = 0; j < matrix->cols; j++) {
                for (int n = 0; n < a->cols; n++) {
                    aux += get(a, i, n) * get(b, n, j);
                }
                set(matrix, i, j, aux);
                aux = 0;
            }
        }
        return matrix;
    }
    return NULL;
}

Matrix* multS(Matrix* a, double b) {
    if (a != NULL) {
        Matrix* matrix = createMatrix(a->rows, a->cols);
        for (int i = 0; i < matrix->rows; i++) {
            for (int j = 0; j < matrix->cols; j++) {
                set(matrix, i, j, get(a, i, j) * b);
            }
        }
        return matrix;
    }
    return NULL;
}

Matrix* trans(Matrix* a) { 
    if (a != NULL) {
        Matrix* matrix = createMatrix(a->cols, a->rows);
        for (int i = 0; i < matrix->rows; i++) {
            for (int j = 0; j < matrix->cols; j++) {
                set(matrix, i, j, get(a, j, i));
            }
        }
        return matrix;
    }
    return NULL;
}

//0, 2
Matrix* getMinor(Matrix* a, int m, int n) { 
    int jumpm = 0;
    int jumpn = 0;
    Matrix* matrix = createMatrix(a->rows -1, a-> cols -1);
    for(int i = 0; i < a->cols; i++) {
        for(int j = 0; j < a->rows; j++) {
            //a submatriz não inclui a coluna usada
            if (i == m) {
                jumpm = -1;
                continue;
            }
            if (j == n) {
                jumpn = -1;
                continue;
            }     
            set(matrix, i + jumpm, j + jumpn, get(a, i, j));
                    
        }
        jumpn = 0;
    }
    return matrix;
}

double det(Matrix* a) {
    if (a != NULL && a->rows == a->cols) {
        if (a->cols == 2) return((get(a, 0, 0)*get(a, 1, 1)) - (get(a, 0, 1)*get(a, 1, 0)));
        else {
            Matrix* matrix = createMatrix(a->rows-1, a->cols-1);
            double aux = 0;
            //para cada coluna de da matrix original, pega os valores da primeira fileira para calcular a determinante
            for(int n = 0; n < a->cols; n++) {
                matrix = getMinor(a, 0, n);
                //(-1)^(i + j) (i sempre é 1 nessa função)
                printf("%f\n",  get(a, 0, n));
                printf("%f\n",  det(matrix));
                printM(matrix);
                printf("\n");
                printf("\n");
                printf("\n");
                if(n%2 == 0) aux += get(a, 0, n)*det(matrix);
                else aux -= get(a, 0, n)*det(matrix);
            }
            return aux;
        }
    }
    printf("Nao ha determinante para matrizes nao quadradas.\n");
    return -1.0;
}

bool isSquare(Matrix* a) {
    if(a->rows == a->cols) return true;
    else return false;
    return NULL;
}

//adjourn of a matrix
Matrix* adj(Matrix* a) {
    Matrix* aux = createMatrix(a->rows -1, a->cols -1);
    Matrix* matrix = createMatrix(a->rows, a->cols);
    for (int m = 0; m < a->rows; m++) {
        for (int n = 0; n < a-> cols; n++) {
            aux = getMinor(a, m, n);
            set(matrix, m, n, det(aux));
        }
    }
    return matrix;
}

Matrix* getInverse(Matrix* a) {
    double determinant = det(a);
    if (determinant == 0) return createMatrix(0, 0);
    return multS(adj(a), 1.0/determinant);
}
