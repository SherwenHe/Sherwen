#include <stdio.h>

/****************************************************************/
// Address change analysis
void Lisa(int arr[])
{	
	// In C, when an array name is passed to a function, it decays into a pointer.
	// The result of sizeof on a pointer should be 4 on a 32-bit system.
    int *p;
    printf("p = %d\n", sizeof(p));// Pointers are 4 bytes on 32-bit systems and 8 bytes on 64-bit systems
    
    printf("a = %d\n", sizeof(arr));// Size of the pointer after the array is converted into a pointer
    printf("b = %d\n", sizeof(arr[0]));// Size of the first array element
    printf("sz =a / b  = %d\n", sizeof(arr) / sizeof(arr[0]));// The result is 1
    printf("arr = %p\n", arr);// Address of the first array element
    printf("&arr = %p\n", &arr);// Address of the pointer
    printf("arr + 1 = %p\n", arr + 1);// Address of the next element
    printf("&arr + 1 = %p\n", &arr + 1);// Address of the next pointer location
}

/****************************************************************/
// Similar to a pass-by-value function, this attempts to exchange data
void swap(int* p1,int* p2)
{
    int* temp=p1;
    p1=p2;
    p2=temp;
    
    printf("During swap: a=%d,b=%d \n",*p1,*p2);
    printf("During swap (address): p1=%p \n",p1);
    printf("During swap (address): p2=%p \n",p2);
}

/****************************************************************/
void printArray(int a[], int size)
{
    int i = 0;
    
    printf("printArray: %d\n", sizeof(a));
 
    for(i = 0; i < size; i++)
    {
        printf("%d ", a[i]);
    }
    printf("\n");
}
/****************************************************************/


int main()
{	
	  printf("Detailed introduction to the addresses of one-dimensional arrays:\n\n");
	  int Shuzu[10] = { 0,1,2,3,4,5,6,7,8,9 };    
        
    printf("a = %d\n", sizeof(Shuzu));// Total size of the array
    printf("b = %d\n", sizeof(Shuzu[0]));// Size of the first array element
    printf("sz =a / b = %d\n", sizeof(Shuzu) / sizeof(Shuzu[0]));// Number of array elements
    printf("Shuzu = %p\n", Shuzu);// Address of the first array element
    printf("Shuzu + 1 = %p\n", Shuzu + 1);// Address of the next element
    printf("&Shuzu = %p\n", &Shuzu);// Represents the entire array, but has the address of the first element
    printf("&Shuzu + 1 = %p\n", &Shuzu + 1);// Address immediately after the entire array
    
    
    /****************************************************************/
	  printf("Press any key to continue...\n");
    getchar();
	                                                           // At this point, subtracting the first element address equals the array size
    printf("\n\n");
    Lisa(Shuzu);
    
    printf("\n");
    printf("Press any key to continue...\n");
    getchar();
  
	  printf("Introduction to pointer parameters and address changes:\n\n");
    
    int a=1,b=3;
    int *p1=&a,*p2=&b;

    // Before swap
    printf("Before swap: a=%d,b=%d \n",*p1,*p2);
    printf("Before swap (address): p1=%p \n",p1);
    printf("Before swap (address): p2=%p \n",p2);
    // During swap
    swap(p1,p2);
    // After swap
    printf("After swap: a=%d,b=%d \n",*p1,*p2);
    printf("After swap (address): p1=%p \n",p1);
    printf("After swap (address): p2=%p \n",p2);
    
    /****************************************************************/  
    printf("\n");
    printf("Press any key to continue...\n");
    getchar();


	  printf("Introduction to two-dimensional array pointer addresses:\n\n");
	
	  int gb[3][4]={1,3,5,7,9,11,13,15,17,19,21,23};		// Define and initialize a two-dimensional array
	
	  printf("sizeof(int)=%d\n",sizeof(int)); 
	
	  printf("&gb[0][0]=%p, gb=%p, gb[0]=%p, *gb=%p\n", &gb[0][0], gb, gb[0], *gb);
    printf("&gb[0][0] + 1=%p, gb + 1=%p, gb[1]=%p, *(gb + 1)=%p,&gb[1][0]=%p\n", &gb[0][0] + 1, gb + 1, gb[1], *(gb + 1), &gb[1][0]);
    printf("(gb + 1) + 1=%p,gb + 1 + 1=%p,&gb[1][1]=%p, &gb[2][0]=%p\n", (gb + 1) + 1, gb + 1 + 1, &gb[1][1], &gb[2][0]);
    printf("*(*(gb + 1) + 1)=%d,gb[1][1]=%d\n", *(*(gb + 1) + 1), gb[1][1]);
    
	
	/*
    &gb[0][0], gb, gb[0], and *gb have the same address, namely the address of gb[0][0].
    gb + 1, gb[1], and *(gb + 1) have the same address, namely the address of gb[1][0].
    &gb[0][0] + 1 differs from gb + 1: the former is the address of gb[0][1], while the latter is the address of gb[1][0].
    gb[1] + 1 and *(gb + 1) + 1 represent the address of gb[1][1].
    gb + 1 + 1 represents the address of gb[2][0].
    This can be understood as follows:
    gb[1] and *(gb + 1) have the same address.
    Operations such as gb[1] + 1 or *(gb + 1) + 1 fix the second row and shift within its columns.
    Operations on gb itself, such as gb + 1 + 1, move to the third row and obtain the address gb[2][0].
*/
    /****************************************************************/
    printf("Press any key to continue...\n");
    getchar();

	  printf("Introduction to using pointers to pass a two-dimensional array:\n\n");
	
	  int *gp=&gb[0][0];
    
    printArray(gp, 12);
    
    /****************************************************************/
    printf("\n");
	  printf("Press any key to continue...\n");
    getchar();


	  printf("Introduction to array pointers that point to one-dimensional arrays:\n\n");
	  int ga[4]={1,3,5,7};		// Define a one-dimensional array containing 4 elements
  	int (*gpa)[4];			// Pointer variable that points to a one-dimensional array containing 4 elements
  	gpa=&ga;				// Make gpa point to the one-dimensional array
  	printf("%d\n",(*gpa)[3]);	// Output ga[3], which is 7
	
	/****************************************************************/
  	printf("\n");
  	printf("Press any key to continue...\n");
    getchar();

	printf("Introduction to array pointers that point to one-dimensional arrays:\n\n");
	int (*gq)[4],i,j;			// gq points to a one-dimensional array containing 4 integer elements
	gq=gb;					// gq points to row 0 of the two-dimensional array
		
	printf("%d\n", sizeof(*(gq+1)));
	printf("please enter row and colum i,j:\n");
	scanf("%d,%d",&i,&j);	// Enter the row and column of the element to output
	printf("gb[%d,%d]=%d\n",i,j,*(*(gq+i)+j));			// Output the value of gb[i][j]
		
	/****************************************************************/
	printf("\n");
	printf("Press any key to continue...\n");
    getchar();

	printf("Introduction to array pointers for a two-dimensional array:\n\n");
	for(i=0; i<3; i++)
	{
		for(j=0; j<4; j++)
		{
			printf("%d ",gq[i][j]);
		}
	}
	
	/****************************************************************/
	printf("\n");
	printf("Press any key to continue...\n");
    getchar();

	printf("Introduction to array pointers for a two-dimensional array:\n\n");
	for(i=0; i<3; i++)
	{
		for(j=0; j<4; j++)
		{
			printf("%d ",*(gq[i]+j));
		}
	}
	
		
//	printf("Press any key to continue...\n");
//  getchar();
//    printf("\nDynamically allocate a two-dimensional array using an array pointer in one step:\n");
//	// For an m-row and n-column two-dimensional array, create a pointer array of length m,
//	// with each element pointing to a row.
//	// Allocate a 3-row, 4-column two-dimensional array
//	int(*q)[4] = (int(*)[4])malloc(sizeof(int) * 3 * 4);
//	for (i = 0; i < 3; ++i)
//	{
//		for (j = 0; j < 4; ++j)
//		{
//			// Print the address of each array element
//			printf("%p\n", &q[i][j]);
//		}
//	}
//	free(q);
	return 0;
}
