#include <stdio.h>
  
union Test {
    unsigned char a;
    unsigned short b;
    unsigned int c;
};


union data{ 
   int n; 
   char ch;    
   short m; 
};
 
int main(void)
{
	//printf("\nUnion-related information:\n\n");
    union Test test;
    printf("Union storage size:\n");
    printf("%lu\n", sizeof(union Test));
    printf("%lu\n", sizeof(test));
    printf("&test = %p, &test.a = %p, &test.b = %p, &test.c = %p\n", &test, &test.a, &test.b, &test.c);
    
    printf("\nPress any key to continue...\n");
    getchar();

    printf("\nUnion-related information:\n\n");
	test.c = 0x11223344;
    printf("test.c = %x\n", test.c);
    printf("test.a = %x\n", test.a);
    printf("test.b = %x\n", test.b);
    test.a = 0x88;
    printf("test.c = %x\n", test.c);
    printf("test.a = %x\n", test.a);
    printf("test.b = %x\n", test.b);
    
    printf("\nPress any key to continue...\n");
    getchar();
    
    printf("\nUnion-related information:\n\n");
	union data a; 
	printf("sizeof(a) = %d\n", sizeof(a));
	
	
	printf("\nPress any key to continue...\n");
    getchar();

	printf("\n");
	a.n = 0x11;
	//a.n = 0x97;
	printf("n=%x, ch=%x, m=%x\n", a.n, a.ch, a.m);
	
	printf("\nPress any key to continue...\n");
    getchar();

	printf("\n");
	a.ch = 0x66;
	printf("n=%X, ch=%X, m=%X\n", a.n, a.ch, a.m); 
	
	printf("\nPress any key to continue...\n");
    getchar();

	printf("\n");
	a.m = 0x5577; 
	printf("n=%X, ch=%X, m=%X\n", a.n, a.ch, a.m); 
	
	printf("\nPress any key to continue...\n");
    getchar();
    
	printf("\n");
	a.n = 0x11226677; 
	printf("n=%X, ch=%X, m=%X\n", a.n, a.ch, a.m); 
	
    return 0;
}
