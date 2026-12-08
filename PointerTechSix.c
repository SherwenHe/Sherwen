#include<stdio.h>
#include <malloc.h>

// Dynamically allocate a three-dimensional array
int main(void)
{
    int a[2][5][3] = {{{1,4,-1},{3,2,3},{3,3,-2},{1,1,1},{4,0,1}},
                      {{2,3,4},{5,6,7},{3,3,-2},{1,2,1},{4,5,1}} };

    int num = 2; // num of 2D matrix
    int row = 5;
    int col = 3;

    // Allocate a triple pointer for the different two-dimensional array pointers and the corresponding array space
    int ***arr3 = (int ***)malloc(num * sizeof(int***)); 
    int i, j;
    for (i = 0; i < num; i++) { 
        arr3[i] = (int **)malloc(row * sizeof(int**));
        for (j = 0; j < row; j++) {
            arr3[i][j] = (int*)malloc(col * sizeof(int));
        }
    }

    // Enter data
    int k;
    for (i = 0; i < num; i++) {
            for (j = 0; j < row; j++) {
                for (k = 0; k < col; k++) {
                    arr3[i][j][k] = a[i][j][k];  // Quickly enter preset data
                    // int ret = scanf("%d", &arr3[i][j][k]);
                    // if (ret != 1) { return -1; }
                }
        }
    }

    // Print the entered array
    for (i = 0; i < num; i++) {
        printf("2D Matirx Num: %d\n", i + 1);
        for (j = 0; j < row; j++) {
                for (k = 0; k < col; k++) {
                    printf("%d ", arr3[i][j][k]);
                }
                printf("\n");
        }
    }

    // Free the allocated memory
    for (i = 0; i < num; i++) { 
        for (j = 0; j < row; j++) {
            free(arr3[i][j]);
        }
        free(arr3[i]);
    }
    free(arr3);

    return 0;
}
