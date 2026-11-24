#include <stdio.h>
#include <string.h>

int main()
{
	printf("Character array definition and usage:\n");
    char str[] = "http://c.biancheng.net";
    int len = strlen(str), i;
    // Print the string directly
    printf("str: %s\n", str);
    // Print one character at a time
    printf("str: ");
    for(i=0; i<len; i++)
	{
        printf("%c", str[i]);
    }
    printf("\n");
    
    printf("Press any key to continue...\n");
    getchar();


	printf("\nCharacter array and string pointer definition and usage:\n");
    char str1[] = "http://c.biancheng.net";
    char *pstr = str1;
    int len1 = strlen(str1);
    // Use *(pstr+i)
    printf("Print str1 using pointer addresses: ");
    for(i=0; i<len1; i++)
    {
        printf("%c", *(pstr+i));
    }
    printf("\n");
    

    printf("Press any key to continue...\n");
    getchar();

    printf("\nPrint str1 using subscripts: ");
    // Use pstr[i]
    for(i=0; i<len1; i++)
    {
        printf("%c", pstr[i]);
    }
    printf("\n");
    
    printf("\nPrint str1 using address notation: ");
	// Use *(str+i)
    for(i=0; i<len1; i++)
    {
        printf("%c", *(str+i));
    }
    printf("\n");


	printf("Press any key to continue...\n");
    getchar();


	printf("\nString pointer definition and usage:\n");
	/*
	Character arrays and string literals are stored in different memory areas.
	Character arrays are stored in the global data area or stack, while string literals
	are stored in the constant area.
	Strings in the global data area and stack can be read and written, but strings in the
	constant area can only be read, not written. This means that characters in a character
	array can be read and modified after definition, while a string literal cannot be modified
	after definition. Assigning to its individual characters is invalid.
	*/
 
    char *str2 = "http://c.biancheng.net";
    int len2 = strlen(str2);
   
    // Print the string directly
    printf("str2: %s\n", str2);
    
    printf("Print str2 using address notation: ");
    // Use *(str+i)
    for(i=0; i<len2; i++)
	{
        printf("%c", *(str2+i));
    }
    printf("\n");    
    
    printf("Print str2 using subscripts: ");
    // Use str[i]
    for(i=0; i<len2; i++)
	{
        printf("%c", str2[i]);
    }
    printf("\n");
    
    printf("\nMove the str2 address forward by 5 positions and print str2 using subscripts:\n");
    //str1=str1+5; // Invalid; compilation error
    str2=str2+5;
    for(i=0; i<len2-5; i++)
	{
        printf("%c", str2[i]);
    }
    printf("\n");
    
    
    printf("Press any key to continue...\n");
    getchar();


	printf("\nString pointer content modification demonstration:\n");	
    char *str3;// = "Hello World!";
    str3 = "Hello World!";
	str3 = "I love C!";  // Valid: the pointer variable's target can be changed.
    //str3[3] = 'P';  // Invalid: characters in a string literal cannot be modified.
                     // This may compile and link, but can cause a segmentation fault or write error at runtime.
    printf("str3: %s\n", str3);
	
	
	printf("Press any key to continue...\n");
    getchar();

	printf("\nCharacter array and string pointer comparison demonstration:\n");
	char str4[] = "hello bit.";
	char str5[] = "hello bit.";
	const char *str6 = "hello bit.";
	const char *str7 = "hello bit.";
	if(str4 ==str5) // What is being compared: addresses or values?
		printf("str4 and str5 are the same\n");
	else
		printf("str4 and str5 are not the same\n");
	
	if(str6 ==str7) // What is being compared: addresses or values?
		printf("str6 and str7 are the same\n");
	else
		printf("str6 and str7 are not the same\n");
  
      
    printf("Press any key to continue...\n");
    getchar();

	printf("\nDemonstration of running with no space allocated for the string pointer:\n");
    int *str8;
	scanf("%s", str8);
	printf("%s\n", str8);

    return 0;
}


