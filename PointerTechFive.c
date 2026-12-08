#include <stdio.h>
#include <malloc.h>

// Method for dynamically allocating a two-dimensional array
int main(void)
{	
    int a[5][3] = {{1,4,-1},{3,2,3},{3,3,-2},{1,1,1},{4,0,1}};

    int row = 2;
    int col = 2;

    // Allocate a double pointer that stores pointers to the beginning of each row
    int **arr2 = (int **)malloc(row * sizeof(int**));
    int i, j;
    for (i = 0; i < row; i++) 
	{ 
        // Get the pointer to the beginning of each row. Adjacent rows are not necessarily stored continuously.
        // The elements within the same row are stored continuously.
        arr2[i] = (int*)malloc(col * sizeof(int));
    }

    // Enter data
    for (i = 0; i < row; i++) {
            for (j = 0; j < col; j++) 
			{
            // arr2[i][j] = a[i][j];  // Quickly enter preset data
            int ret = scanf("%d", &arr2[i][j]);
            if (ret != 1) 
				{ return -1; }
        }
    }

    // Print the entered array
    for (i = 0; i < row; i++) {
        for (j = 0; j < col; j++) {
            printf("%d ", arr2[i][j]);
        }
        printf("\n");
    }

    // Free the allocated memory
    for (i = 0; i < row; i++) { 
        free(arr2[i]);
    }
    free(arr2);
   
    return 0;
}


