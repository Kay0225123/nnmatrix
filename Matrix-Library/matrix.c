#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

/* **data -> *data[i] -> data[i][j]

*/

/*The flow of a matrix is that inside of a line (vector) you have a pointer
that points to the content inside of the columns*/
struct matrix{
    int cols;
    int rows;
    float **data;
};

//The way I am structuring matrices are by using structs
//so first i allocate a struct and then i allocate the data that lives inside the struct

Matrix *create_matrix(int rows, int cols){
    //Lines can't be less or equal to zero
    if(rows <= 0 || cols <= 0){
        return NULL;
    }
    
    //Allocates the struct on the heap
    //**data
    Matrix *matrix = malloc(sizeof(Matrix));

    if(matrix == NULL){
        //free(matrix);
        return NULL;
    }
    //initializing the rows and cols
    matrix->rows = rows;
    matrix->cols = cols;

  
    
    //I am allocating the grid here
    //**float data; -> *data[i] -> data[i][j] */
    matrix->data = malloc(rows * (sizeof(*matrix->data)));
    if(matrix->data == NULL){
        free(matrix->data);
        free(matrix);
        return NULL;
    }

    for(int i = 0; i < rows; i++){
        //**data -> *data[i] -> data[i][j] */
        matrix->data[i] = malloc(cols * sizeof(**matrix->data));

        //if the matrix failed before that I need to free pieces of the memory
        if(matrix->data[i] == NULL){
            //loop
            for(int j = 0; j<i; j++){
                free(matrix->data[j]);
            }
            //free(*matrix) is incorrect because it would be only the first rows
            //*matrix is a pointer to the first element of the vector
            free(matrix->data);
            free(matrix);
            return NULL;
            
        }
    }

    return matrix;
}



bool destroy_matrix(Matrix *matrix){
    if(matrix == NULL){
        return false;
    } else{
        //**data -> *data[i] -> data[i][j] 
        // Because of this order I have to start freeing from the data [i][j]*/
        for(int i = 0; i<matrix->rows; i++){
            free(matrix->data[i]);
        }
        //free the array of pointers
        free(matrix->data);
        //free the struct
        free(matrix);

    }
    

}

//because create matrix returns a pointer, the matrices themselves are pointers to 
//structs
Matrix *add_matrix(Matrix *matrix1, Matrix *matrix2){

    if(matrix1 == NULL || matrix2 == NULL){
        return NULL;
    }//Matrices must have the same number of rows and columns
    else if(matrix1->rows != matrix2->rows || matrix1 -> cols != matrix2->cols){
        return NULL;
    }

    //use of create matrix
    Matrix *matrix3 = create_matrix(matrix1->rows, matrix1->cols);
    
    if(matrix3 == NULL){
        return NULL;
    }

    //Add using the loop now
    for(int i = 0; i<matrix1->rows; i++){
        for(int j = 0; j< matrix1->cols; j++){
            matrix3->data[i][j] = matrix1->data[i][j] + matrix2->data[i][j];
        }
    }

    return matrix3;

}

Matrix *subtract_matrix(Matrix matrix1, Matrix matrix2){
    if(matrix1 == NULL || matrix2 == NULL){
        return NULL;
    }
    //Matrices must have the same number of rows and columns
    else if(matrix1->rows != matrix2->rows || matrix1 -> cols != matrix2->cols){
        return NULL;
    }
    //use of create matrix
    Matrix *matrix3 = create_matrix(matrix1->rows, matrix1->cols);
    if(matrix3 == NULL){
        return NULL;
    }
    //Add using the loop now
    for(int i = 0; i< matrix1->rows; i++){
        for(int j = 0; j< matrix1->cols; j++){
            matrix3->data[i][j] = matrix1->data[i][j] - matrix2->data[i][j];
        }
    }

    return matrix3;

}



Matrix *multiply_matrix(Matrix *matrix1, Matrix *matrix2){

    if(matrix1 == NULL || matrix2 == NULL ){
        return NULL;
    }


   //Rule for multiplying matrices
    else if(matrix1 ->cols != matrix2 -> rows){
        return NULL;
    } else{
        //lines x cols (each line element )
        //When multiplying two matrices \(A \cdot B\), the resulting matrix always takes the number of rows (lines) 
        // rom the first matrix (\(A\)) and the number of columns from the second matrix (\(B\))
        Matrix *matrix3 = create_matrix(matrix1 -> rows, matrix2 -> cols);

        //**data -> *data[i] -> data[i][j]


        //I have to add the multiplication
        for(int i = 0; i<matrix1->rows; i++){
            for(int j = 0; j< matrix2->cols; j++){
                //Here it is the shared dimension between them
                for(int k = 0; k <matrix1->rows; k++){
                    matrix3->data[i][j] = matrix1->data[i][k] * matrix2->data[k][j];
                }  
            }
        }
    
}

}
