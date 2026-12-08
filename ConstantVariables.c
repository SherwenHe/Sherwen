#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>
#include <float.h>

#define PRICE 30

void float_to_int();
void int_to_float();

int main()
{
	/* Data type introduction */
	size_t var = 10; // size_t is defined in stddef.h by C/C++ standards. It represents the maximum size of any object in C and is an unsigned integer.
	printf("var = %u\n", var);
	
	printf("Data type introduction:\n\n");

	unsigned int a = 10u;  // Equivalent to unsigned int a = 10;
	unsigned short b = 20u;// Equivalent to unsigned short b = 20;
	unsigned long c = 30Lu; 
	unsigned long long d = 40LLu;

	printf("unsigned int value: %u\n", a);
	printf("unsigned short value: %hu\n", b);
	printf("unsigned long value: %lu\n", c);
	printf("unsigned long long value: %llu\n", d);
	printf("\n\n");

	printf("Press any key to continue...\n");
    getchar();
	
	/* Integer constant introduction */
	
	printf("Integer constant introduction:\n\n"); 
	
	printf("Unsigned integer constant: %u\n", 500U); /* U indicates an unsigned integer */
	printf("Short integer constant: %hd\n", 1000000000); /* Indicates a long integer */
	printf("Integer constant: %d\n", 1000000000);
	printf("Long integer constant: %ld\n", 1000000000L); /* L indicates a long integer */
    printf("Long long integer constant: %lld\n", 1000000000LL); /* LL indicates a long long integer */

    printf("Octal integer: %o, decimal value: %d\n", 0123, 0123); /* Prefix the constant with 0 to indicate octal */
    printf("Decimal integer: %d\n", 123);
    printf("Hexadecimal integer: %x, decimal value: %d\n", 0x3ba4, 0x3ba4); /* Prefix 0x indicates hexadecimal */
	
	printf("\n\n");
	
	printf("Press any key to continue...\n");
    getchar();
	
	/* Floating-point constant introduction */
	
	printf("Floating-point constant introduction:\n\n"); 
	
	printf("Scientific notation: %f\n", 123.45);
    printf("Exponential notation: %e\n", 5.458e-1);

    printf("Single precision: %g, precision: %d\n", 1.2345e2F, FLT_DIG);
    printf("Double precision: %lg, precision: %d\n", 1.2345e2, DBL_DIG);
    printf("Long double precision: %Lg, precision: %d\n", 5.458e-1L, LDBL_DIG);
    
	printf("\n\n");
	
	printf("Press any key to continue...\n");
    getchar();
	
	/* Character constant introduction */
	
	printf("Character constant introduction:\n\n"); 
	
	char ch = 'A';  // 65

	//printf("1 ch = %c\n", ch);
	printf("1 ch = %d\n", ch);

	ch = 'm'; //

	//printf("2 ch = %c\n", ch);
	printf("2 ch = %d\n", ch);

	//ch = 97;
	ch = 'a';	// 97

	//printf("3 ch = %c\n", ch);
	printf("3 ch = %d\n", ch);

	printf("\n\n");
	
	printf("Press any key to continue...\n");
    getchar();
	
	/* Escape character constant introduction */
	
	printf("Escape character introduction:\n\n"); 

	printf("a\tb\nc\bd\100\x40");	
	
	printf("\n\n");
	
	printf("Press any key to continue...\n");
    getchar();
	
	/* String constant introduction */
	printf("String constant introduction:\n\n"); 
	printf("%d\x20", sizeof(""));  // \x20 represents a space
 	printf("%d\x20", sizeof("a")); 
 	printf("%d\x20", sizeof("CHINA"));
 	printf("%d\x20", sizeof("How are you"));
 	printf("%d\x20", sizeof("I love you"));
 	printf("%d\n", sizeof("AB")); 
 	
 	/*
	If the first double-quoted string is empty, it contains only the '\0' character and occupies one byte.

	The string "a" contains 1 visible character and occupies 2 bytes.

	The string "CHINA" contains 5 visible characters and occupies 6 bytes.

	In "How are you", a space is also a character, so the string contains 11 characters and occupies 12 bytes.

	"I love you" contains 10 visible characters and occupies 11 bytes.

	The string "AB" contains 2 visible characters and occupies 3 bytes.
	*/
	
	printf("\n\n");
	
	printf("Press any key to continue...\n");
    getchar();
	
	/* Symbolic constant introduction */
	
	printf("Symbolic constant introduction:\n\n"); 	
    int num,total;
    num=10;
    total=num* PRICE;
    printf("total=%d",total);
    
    /* Const constant introduction */
	
	printf("Const introduction:\n\n"); 
    const int h = 1; // const: keyword used to define constants
   // h = 2;         // Error

    const int n = 20;
    
    
    printf("Press any key to continue...\n");
    getchar();


    float_to_int();
	int_to_float();


	return EXIT_SUCCESS;
}


void int_to_float()
{
	int a=1;
	float b = 33.14354f;
	b = a;
	printf("int_to_float: %f\n", b);
}
void float_to_int()
{
	int a = 1;
	float b = 33.14354f;
	a = b;
	printf("float_to_int: %d\n",a);
}
