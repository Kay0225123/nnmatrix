#ifndef LISTA_H
#define LISTA_H

//I need a function to create the matrix
//One to add
//One to multiply the matrix
//One to subtract
//One to find the determinant
typedef struct matrix Matrix;

Matrix *create_matrix(int lines, int cols);
bool destroy_matrix(Matrix matrix);
Matrix *add_matrix(Matrix matrix1, Matrix matrix2);
Matrix *subtract_matrix(Matrix matrix1, Matrix matrix2);
Matrix *multiply_matrix(Matrix matrix1, Matrix matrix2);


#endif