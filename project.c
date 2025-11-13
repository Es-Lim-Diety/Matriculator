// A matrix calculator
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>

// define a matrix struct
typedef struct{
    int rows;
    int columns;
    float* entries;
}matrix;

matrix* get_matrix(char matId);
void render_matrix(matrix* mat);
matrix* make_matrix(int rows, int columns);
float get_num(char* prompt_text);
void update_history(matrix* result);
void release_matrix(matrix* mat);

matrix* addition(matrix* a, matrix* b);
matrix* subtraction(matrix* a, matrix* b);
matrix* multiplication(matrix* a, matrix* b);
float dot_product(matrix* a, matrix* b);



int main(int argc, char** argv)
{
    // validate command line arguments
    if (argc != 2){
        printf("Usage: ./project [operation]\n");
        return 1;
    }

    if (strcmp(argv[1], "+") != 0 && strcmp(argv[1], "-") != 0 && strcmp(argv[1], "x") != 0 && strcmp(argv[1], "clear") != 0)
    {
        printf("%s is not a supported opration.\n", argv[1]);
        return 1;
    }

    if(strcmp(argv[1], "clear") == 0){
        // clear memory
        int clear_status = remove("history.txt");
        if (clear_status != 0){
            printf("Error clearing file.\n");
            return 1;
        }
        printf("History cleared.\n");
        return 0;
    }

    // store operation
    char* operation = argv[1];

     // initialise matrices
    matrix* a = get_matrix('a');
    if (a == NULL){
        printf("Error during memory allocation.\n");
        return 1;
    }
    matrix* b = get_matrix('b');
    if (b == NULL){
        printf("Error during memory allocation.\n");
        release_matrix(a);
        return 1;
    }

    // initialise result matrix
    matrix* result = NULL;

    // matrix computation
    if (strcmp(operation, "+") == 0){
        result = addition(a, b);
        if (result == NULL){
            release_matrix(a);
            release_matrix(b);
            printf("Invalid dimensions for this operation.\n");
            return 1;
        }
    }
    else if(strcmp(operation, "-") == 0){
        result = subtraction(a, b);
        if (result == NULL){
            release_matrix(a);
            release_matrix(b);
            printf("Invalid dimensions for this operation.\n");
            return 1;
        }
    }
    else if(strcmp(operation, "x") == 0){
        result = multiplication(a, b);
        if (result == NULL){
            release_matrix(a);
            release_matrix(b);
            printf("Invalid dimensions for this operation.\n");
            return 1;
        }
    }

    render_matrix(result);

    // update history
    update_history(result);

    // free memory
    release_matrix(a);
    release_matrix(b);
    release_matrix(result);

    return 0;
}



matrix* get_matrix(char matId){
    // allocate memory for matrix
    matrix* mat = malloc(sizeof(matrix));
    if (mat == NULL){
        printf("couldn't allocate memory for matrix\n");
        return NULL;
    }

    // get matrix rows
    float dimension;
    do {
        // define text to prompt user for input
        char prompt_text[50];
        sprintf(prompt_text, "Matrix %c rows: ", matId);

        // read user input
        dimension = get_num(prompt_text);

        // impose whole number constraints
        if (dimension != floor(dimension)){
            printf("Error: Dimensions must be a whole number.\n");
            continue;
        }

        // impose natural number constraint
        if (dimension < 1){
            printf("Error: Dimensions must be 1 or greater.\n");
            continue;
        }

        // validation passed
        mat->rows = (int)dimension;
        break;
    } while (1);

    // get matrix columns
    do {
        // define text to prompt user for input
        char prompt_text[50];
        sprintf(prompt_text, "Matrix %c columns: ", matId);

        // read user input
        dimension = get_num(prompt_text);

        // impose whole number constraints
        if (dimension != floor(dimension)){
            printf("Error: Dimensions must be a whole number.\n");
            continue;
        }

        // impose natural number constraint
        if (dimension < 1){
            printf("Error: Dimensions must be 1 or greater.\n");
            continue;
        }

        // validation passed
        mat->columns = (int)dimension;
        break;
    } while (1);

    // allocate memory for entries
    mat->entries = calloc((mat->rows * mat->columns), sizeof(float));
    if (mat->entries == NULL){
        printf("couldn't allocate memory for entries\n");
        return NULL;
    }

    // get matrix entries
    for(int row = 0; row < mat->rows; row++){
        for(int col = 0; col < mat->columns; col++){
            float entry;

            char prompt_text [50];
            sprintf(prompt_text, "Matrix entry %i, %i: ", (row+1), (col+1));
            entry = get_num(prompt_text);
            mat->entries[(row * mat->columns) + col] = entry;
            render_matrix(mat);
        }
    }
    return mat;
}



void render_matrix(matrix* mat){
    for(int row = 0; row < mat->rows; row++){
        printf("| ");
        for(int col = 0; col < mat->columns; col++){
            printf("%.1f ", mat->entries[(row * mat->columns) + col]);
        }
        printf("|\n");
    }
}



matrix* make_matrix(int rows, int columns){
    matrix* mat = malloc(sizeof(matrix));
    float* entries = malloc(rows * columns * sizeof(float));
    mat->entries = entries;
    mat->rows = rows;
    mat->columns = columns;
    return mat;
}



float get_num(char* prompt_text){
    // use double to catch decimal input
    float temp;
    int input_status;
    do {
        // prompt user
        printf("%s", prompt_text);

        // attempt to store result
        input_status = scanf("%f", &temp);

        // clear input buffer
        while(getchar() != '\n' && !feof(stdin));

        // check if successful read
        if (input_status == 1){
            return temp;
        }
        else {
            // if scanf failed:
            // print error message
            printf("Ivalid input. Please enter a number.\n");
        }
    } while (1);
}



void update_history(matrix* result){
    FILE* file = NULL;
    // open a file to store history data
    file = fopen("history.txt", "a");
    if (file == NULL){
        printf("Failed to open file");
        return;
    }

    // initialise row buffer
    char* result_row = NULL;
    int buffer_size = (result->columns * 30) + 10;
    result_row = (char*)malloc(buffer_size);
    if (result_row == NULL){
        fclose(file);
        printf("Memory allocation failed");
        return;
    }

    // begin writing to file
    // write a separator
    fprintf(file, "\n New Result (%i x %i) \n", result->rows, result->columns);

    // write to matrix history row by row
    for(int row = 0; row < result->rows; row++){
        // use offset to track where to write in the string buffer
        int offset = 0;

        // start row buffer with the separator
        offset += sprintf(result_row + offset, "| ");

        // write matrix entries to row buffer
        for(int col = 0; col < result->columns; col++){
            offset += sprintf(result_row + offset, "%.1f ", result->entries[(row * result->columns) + col]);
        }
        // end row buffer with the separator
        sprintf(result_row + offset, "|\n");
        // print row to file
        fprintf(file, "%s", result_row);
        }

    // close history file and release buffer memory
    free(result_row);
    fclose(file);
}



void release_matrix(matrix* mat){
    // check that it's a 'freeable' memory address
    if (mat != NULL){
        // check if the entries need to be freed
        if(mat->entries != NULL){
            free(mat->entries);
        }
        free(mat);
    }
}



matrix* addition(matrix* a, matrix* b){
    // check if dimensions of the matrix are suitable for the operation
    if (a->rows != b->rows || a->columns != b->columns){
        return NULL;
    }

    // initialise result matrix
    matrix* result = make_matrix(a->rows, a->columns);
    // implementation of addition matrix addition
    for(int row = 0; row < result->rows; row++){
        for(int col = 0; col < result->columns; col++){
            result->entries[(row * result->columns) + col] = a->entries[(row * result->columns) + col] + b->entries[(row * result->columns) + col];
        }
    }
    return result;
}



matrix* subtraction(matrix* a, matrix* b){
    // check if dimensions of the matrix are suitable for the operation
    if (a->rows != b->rows || a->columns != b->columns){
        return NULL;
    }

    // initialise result matrix
    matrix* result = make_matrix(a->rows, a->columns);
    // implementation of addition matrix addition
    for(int row = 0; row < result->rows; row++){
        for(int col = 0; col < result->columns; col++){
            result->entries[(row * result->columns) + col] = a->entries[(row * result->columns) + col] - b->entries[(row * result->columns) + col];
        }
    }
    return result;
}



matrix* multiplication(matrix* a, matrix* b){
    // check if dimensions of the matrix are suitable for the operation
    if(a->columns != b->rows){
        return NULL;
    }

    // initialise result matrix
    matrix* result = make_matrix(a->rows, b->columns);

    // implementation of multiplication logic
    for(int row = 0; row < result->rows; row++){
        for(int col = 0; col < result->columns; col++){
            // use dot product to calculate indivicual entries
            //initialise vectors for dot product computation
            matrix* vectorA = make_matrix(a->columns, 1);
            for (int i = 0; i < a->columns; i++){
                vectorA->entries[i] = a->entries[(row * a->columns) + i];
            }
            render_matrix(vectorA);
            printf("\n");

            matrix* vectorB = make_matrix(b->rows, 1);
            for (int j = 0; j < b->rows; j++){
                vectorB->entries[j] = b->entries[(j * b->columns) + col];
            }
            render_matrix(vectorB);
            printf("\n");
            // i know i requied above that a->columns be equal to b->rows, i just defined it that way for clarity to the eye.
            result->entries[(row * result->columns) + col] = dot_product(vectorA, vectorB);
            release_matrix(vectorA);
            release_matrix(vectorB);
        }
    }

    return result;
}




float dot_product(matrix* a, matrix* b){
    // check if dimensions of the matrix are suitable for the operation
    if(a->columns > 1 || b->columns > 1 || a->rows != b->rows){
        return 0;
    }

    //  implement operation
    float sum = 0;
    for (int row = 0; row < a->rows; row++){
        sum += a->entries[row] * b->entries[row];
    }
    return sum;
}