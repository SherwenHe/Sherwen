#include <stdio.h>
#include <malloc.h>

int reset(char**p, int size, int new_size)  // Two-dimensional pointer
{
	int ret = 1;
    int i = 0;
    int len = 0;
    char* pt = NULL;
    char* tmp = NULL;
    char* pp = *p;
   
    if( (p != NULL) && (new_size > 0) ) // Safety check
    {
        pt = (char*)malloc(new_size); // Dynamically allocate a block of memory
       
        tmp = pt;
       
        len = (size < new_size) ? size : new_size;  // Compare the new size with the original size
       
        for(i=0; i<len; i++)
        {
            *tmp++ = *pp++;     
        }
       
        free(*p);
        *p = pt; // Change the memory address
    }
    else
    {
        ret = 0;
    }
   
    return ret;
}
 
int** malloc2d(int row, int col)  // Two-dimensional pointer
{


    int** ret = NULL;
   
    if( (row > 0) && (col > 0) )
    {        
        // Allocate a double pointer that stores pointers to the beginning of each row
        ret = (int**)malloc(row * sizeof(int*));  // First allocate a one-dimensional array
        
        /*************************************************************/
   		int i, j;
    	for (i = 0; i < row; i++) 
		{ 
	        // Get the pointer to the beginning of each row. Adjacent rows are not necessarily stored continuously.
	        // The elements within the same row are stored continuously.
	        ret[i] = (int*)malloc(col * sizeof(int));
    	}
    	if((ret != NULL) )
    	{
		
	    	// Enter data
		    for (i = 0; i < row; i++)
			{
		        for (j = 0; j < col; j++)
				{
					//scanf("%d", &ret[i][j]);
		            ret[i][j]=i*j;
		        }
		    } 
		}
		 else
        {
            free(ret);        
            ret = NULL;
        } 
    } 
    return ret;
}

void free2d(int** p)
{
    if( *p != NULL )
    {
        free(*p); // Release memory
    }
	   
    free(p);
}


// Function: Calculate the sum of positive elements in a two-dimensional array
int Sum(int** arr, int n, int m)
{
    int i = 0;
    int j = 0;
    int ret = 0;
    for (i = 0; i < n; i++)
    {
        for (j = 0; j < m; j++)
        {
            if (arr[i][j] > 0)
                ret += arr[i][j]; 
        }
    }
    return ret;
}

int main()
{
	// Reset the dynamic memory size from size to new_size: allocate new memory, copy the old values,
	// and then release the original memory.
	printf("Reset dynamic memory size (from size to new_size):\n");
	char* p = (char*)malloc(5);
   
    printf("%p\n", p); // Print the address before reallocation
   
    if( reset(&p, 5, 3) )  // If the allocated space is no longer needed, use reset to change it from 5 bytes to 3 bytes
    {
        printf("%p\n", p);  // The address changes because this is pass by address
    }
    free(p);    // Release memory

   
    printf("Press any key to continue...\n");
    getchar();
    printf("\nDynamically allocate a two-dimensional array:\n");
   
    int** a = malloc2d(3, 3);
    int i = 0;
    int j = 0;
    
    for(i = 0; i < 3; i++)
    {
        for(j = 0; j < 3; j++)
        {
            printf("%d, ", a[i][j]);
        }
        
        printf("\n");
    }
    
    free2d(a);
    
    
    printf("Press any key to continue...\n");
    getchar();

    printf("\nDynamically allocate a two-dimensional array:\n");
    // Dynamically allocate an m-row, n-column array using malloc in three steps:
	// First, allocate a one-dimensional array of length m*sizeof(int*) to store pointers to rows.
	// Second, use a for loop to allocate m one-dimensional arrays of length n for the array elements.
	// Third, release the allocated memory.
    int N = 0;
    int M = 0;
    scanf("%d,%d", &N, &M);
 
    // Dynamically allocate an N-row, M-column two-dimensional array
    int** arr = (int**)malloc(sizeof(int*) * N);
    //int i = 0;
    for (i = 0;i < N;i++)
    {
        arr[i] = (int*)malloc(sizeof(int) * M);
    }
 
    for (i = 0; i < N; i++)
    {
        int j = 0;
        for (j = 0; j < M; j++)
        {
        	arr[i][j]=i*j+1;
            //scanf("%d", &arr[i][j]);
        }
    }
 
    // Calculate the sum of positive elements in the two-dimensional array
    int sum = Sum(arr, N, M);
    printf("%d\n", sum);
 
    // Release memory
    for (i = 0;i < N;i++)
        free(arr[i]);
    free(arr);
    
    printf("Press any key to continue...\n");
    getchar();
    printf("\nDynamically allocate a two-dimensional array using malloc in one step:\n");
    // Because a two-dimensional array is stored continuously in memory, allocate a one-dimensional
    // array of length rows*columns and output it row by row.
    // Dynamically allocate memory
	int* arr1 = (int*)malloc(sizeof(int) * 3 * 4);
 
	// Enter the values of all elements in the 3-row, 4-column two-dimensional array
	printf("Enter the values of the elements in a 3-row, 4-column two-dimensional array:\n");
	for (i = 0;i < 3;i++)
	{
		for (j = 0;j < 4;j++)
		{
			scanf("%d", &arr1[i * 4 + j]);
		}
	}
	 
	// Output the element values
	printf("The two-dimensional array is:\n");
	for (i = 0;i < 3;i++)
	{
		for (j = 0;j < 4;j++)
		{
			printf("%d ", arr1[i*4+j]);
		}
		printf("\n");
	}
    
    // Release memory
	free(arr1);
	
	printf("Press any key to continue...\n");
    getchar();
    
    printf("\nDynamically allocate a two-dimensional array using an array pointer in one step:\n");
	// For an m-row, n-column two-dimensional array, create a pointer array of length m,
	// with each element pointing to a row.
	// Allocate a 3-row, 4-column two-dimensional array
	int(*q)[4] = (int(*)[4])malloc(sizeof(int) * 3 * 4);
	for (i = 0; i < 3; ++i)
	{
		for (j = 0; j < 4; ++j)
		{
			// Output the address of each array element
			printf("%p\n", &q[i][j]);
		}
	}
	free(q);
	
    return 0;
}
