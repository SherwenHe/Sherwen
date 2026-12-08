#include <stdio.h>
#include <malloc.h>
#include<stdlib.h>
#include<string.h>

// Method for dynamically allocating a two-dimensional array
int main(void)
{	
    int a[5][3] = {{1,4,-1},{3,2,3},{3,3,-2},{1,1,1},{4,0,1}};

    int row = 2;
    int col = 2;
    printf("\nIntroduction to the malloc function:\n\n");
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
    for (i = 0; i < row; i++) 
	{
            for (j = 0; j < col; j++) 
			{
             arr2[i][j] = a[i][j];  // Quickly enter preset data
//            int ret = scanf("%d", &arr2[i][j]);
//            if (ret != 1) 
//				{ return -1; }
        }
    }

    // Print the entered array
    for (i = 0; i < row; i++) 
	{
        for (j = 0; j < col; j++) 
		{
            printf("%d ", arr2[i][j]);
        }
        printf("\n");
    }

    // Free the allocated memory
    for (i = 0; i < row; i++) 
	{ 
        free(arr2[i]);
    }
    free(arr2);
    
    printf("Press any key to continue...\n");
    getchar();

	printf("\nIntroduction to the calloc function:\n\n");
    // Differences between calloc and malloc
	// 1. Their parameters are used differently.
	// 2. Before returning the starting address, calloc initializes every byte of the dynamically
	// allocated heap memory to zero.
	int* p=(int*)calloc(10, sizeof(int));
	if (p == NULL)
	{
		printf("%s\n", strerror(errno));
	}
	else
	{
		int i;
		for (i = 0; i < 10; i++)
		{
			printf("%d ", *(p + i));//0 0 0 0 0 0 0 0 0 0
		}
		printf("\n");
	}
	// Remember to free the memory allocated by calloc and set the pointer to NULL.
	free(p);
	p = NULL;
	
	printf("Press any key to continue...\n");
    getchar();
    
	printf("\nIntroduction to the realloc function:\n\n");
	p=(int*)malloc(20);
	//int i;
	if (p == NULL)
	{
		printf("%s\n", strerror(errno));
	}
	else
	{
		for (i = 0; i < 5; i++)
		{
			*(p + i) = i;
		}
		for (i = 0; i < 5; i++)
		{
			printf("%d ", *(p + i));
		}
		printf("\n");
	}
	// Suppose the 20 bytes of space are no longer sufficient and 40 bytes are needed.
	// realloc can be used to resize the dynamically allocated memory.
	int* ptr = (int*)realloc(p, 40);
	// Reallocation succeeded
	if (ptr != NULL)
	{
		p = ptr;
		for (i = 5; i < 10; i++)
		{
			*(p + i) = i;
		}
		for (i = 0; i < 10; i++)
		{
			printf("%d ", *(p + i));
		}
	}
	
	free(p);
	p = NULL;
   
    return 0;
}


