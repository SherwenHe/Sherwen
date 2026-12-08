#include<stdio.h>

int f(int **a);

int main()
{
	int a[3][3] = 
	{
        {1, 2, 3},
        {4, 5, 6},
        {7, 8, 9}
    };
    printf("%p %p %p %p\n", &a[0][0], a, a[0], *a);
    printf("%p %p %p %p %p\n", &a[0][0] + 1, a + 1, a[1], *(a + 1), &a[1][0]);
    printf("%p %p %p %p\n", (a + 1) + 1, a + 1 + 1, &a[1][1], &a[2][0]);
	printf("%d\n", **(a + 1));
    printf("%d %d\n", *(*(a + 1) + 1), a[1][1]);

	int zippo[4][2] = { { 2, 4 }, { 6, 8 }, { 1, 3 }, { 5, 7 } }; 
	printf(" zippo = %p, zippo + 1 = %p\n",zippo, zippo + 1);
	printf("zippo[0] = %p, zippo[0] + 1 = %p\n",zippo[0], zippo[0] + 1); 
	printf(" *zippo = %p, *zippo + 1 = %p\n",*zippo, *zippo + 1); 
	printf("zippo[0][0] = %d\n", zippo[0][0]); 
	printf(" *zippo[0] = %d\n", *zippo[0]); 
	printf(" **zippo = %d\n", **zippo); 
	printf(" zippo[2][1] = %d\n", zippo[2][1]); 
	printf("*(*(zippo+2) + 1) = %d\n", *(*(zippo + 2) + 1));
	
	int b[2][3] = {{1, 7, 8},{2, 3, 4}};
	printf("%d\n",sizeof(int));
	printf("%d\n",sizeof(int *));
    f(b);

	int c[3][4] = { {0, 1, 2, 3}, {4, 5, 6, 7}, {8, 9, 10, 11} };
    int (*p)[4] = c;
    printf("%d\n", sizeof(*(p+1)));
	int i,j;
	for(i=0; i<3; i++)
	{
        for(j=0; j<4; j++) printf("%2d  ",*(*(p+i)+j));
        printf("\n");
    }


    return 0;
}
int f(int **a)
{
    printf("*(a+1):%d\n", *(a+1)); // *(a+1) takes the value at the address obtained by adding int * from the starting address
	//printf("*(a+1):%d\n", a[1][0]);
    return 0;
}

/*
For an int ** ar pointer, the +1 operation works as follows: 1. Get the address pointed to by ar. 2. The pointer points to an int * type (an int * is 4 bytes on a 32-bit system and 8 bytes on a 64-bit system). Here we assume a 64-bit system, so it occupies 8 bytes. 3. Performing ar + 1 adds 1*8 bytes to the address pointed to by ar.
For int (*ptr)[3], ptr + 1 works as follows: 1. Get the address of ptr. 2. ptr has the type of an array containing three elements, and each element is an int. Therefore, the pointed-to type occupies 3 * sizeof(int) bytes, or 12 bytes. 3. Performing ptr + 1 adds 1*12 bytes to the address pointed to by ptr.
*/






