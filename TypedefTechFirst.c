#include <stdio.h>

typedef char ARRAY20[20]; // ARRAY20 is an alias for char[20], a 20-character array type.
typedef char (*PTR_TO_ARR)[30]; // PTR_TO_ARR is an alias for char (*)[30], a pointer to an array.
typedef int (*PTR_TO_FUNC)(int, int); // PTR_TO_FUNC is an alias for int (*)(int, int), a function pointer.

int max(int a, int b)
{
    return a>b ? a : b;
}

char str[3][30] =
{
    "http://c.biancheng.net",
    "C-Language Chinese Network",
    "C-Language"
};

int main()
{
	printf("\nTypedef Introduction:\n\n");
	ARRAY20 a1, a2, s1, s2;
       
	printf("%d\n",sizeof(a1));   
	   
    printf("\nPress any key to continue...\n");
    getchar();

    printf("\nTypedef Introduction:\n\n");
    int i;
    PTR_TO_ARR parr = str;
    for(i=0; i<3; i++)
	{
        printf("str[%d]: %s\n", i, *(parr+i));
    }
    
    printf("\nPress any key to continue...\n");
    getchar();
    
   	printf("\nTypedef Introduction:\n\n");
    PTR_TO_FUNC pfunc = max;
    
    printf("max: %d\n", (*pfunc)(10, 20));//max(10, 20) 

    return 0;
}
