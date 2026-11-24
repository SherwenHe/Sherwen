/*A character array is an array whose elements can be changed.
A string pointer points to a constant string stored in the static data area.
It cannot be changed once it is defined. This is the most important difference.*/

#include <stdio.h>
#include <string.h>
#include <stdlib.h>

void strcpy0(char *a);
void strcpy1(char *str1, char *str2);
void getMemory(char *p);
void getMemory1(char **p);

void copy_string1(char from[], char to[]);
void copy_string2(char from[], char to[]);
void copy_string3(char *from, char *to[]);

int main()
{
	printf("Character arrays, string pointer parameters, and string copying demonstration:\n");
	char str0[]="12";
	strcpy0(str0); // String pointer used as a parameter
	puts(str0);
	
	printf("\n");
	
    printf("Press any key to continue...\n");
    getchar();
	
	char str1[20] = "Welcome",str2[ ] = "Everyone";
	strcpy1(str1,str2);
	puts(str1);	
	
    printf("Press any key to continue...\n");
    getchar();

	printf("\nCharacter arrays, string pointer parameters, and memory allocation demonstration:\n");
	
	printf("Enter main...\n");
	
	char *str3 = NULL; // str3 is a pointer variable that stores a memory address pointing to char data, i.e., a string
	printf("Before scheduled getMemory, str3:%p\n",str3);
	
	getMemory(str3); // Passing str3 to getMemory(char *p) passes a copy rather than str3's address
	// Because a copy is passed, operations in getMemory affect only that copy.
	// The copy is destroyed and released when the function call ends.
	
	printf("After scheduled getMemory, str3: %s\n",str3);
	// str3 still contains its original value, NULL
	if(str3 != NULL)
		free(str3);
	
	
    printf("Press any key to continue...\n");
    getchar();

	printf("\nEnter main...\n");
	char *str4 = NULL;
	printf("Before scheduled getMemory1, str4: %p\n",str4);
	
	getMemory1(&str4);
	
	printf("After scheduled getMemory1, str4: %s\n",str4);
	
	if(str4 != NULL)
		free(str4);

	
    printf("\n\nPress any key to continue...\n");
    getchar();

	printf("\nCharacter arrays, string pointer parameters, and string copying demonstration:\n");

    
    char a[]="I love you";  // Define and initialize arrays a and b
    char b[]="You don't love me";
    char *from=a,*to=b; // from points to the first element of a; to points to the first element of b
    printf("string a =%s\nstring b = %s", a, b);
    
    printf("\ncopy a to b:\n");

    copy_string1(from,to);   // Call the function
    printf("string a = %s\nstring b = %s\n", a, b);
    
    
    printf("\n\nPress any key to continue...\n");
    getchar();

	printf("\nCharacter arrays, string pointer parameters, and string copying demonstration:\n");
    
    void copy_string2(char from[],char to[]);
    
    char *a1= (char*)"I am a teacher";
    char b1[] = "you are a student";
    
    char *pb1 = b1;    // Define a pointer variable pointing to the start address of b
    
    printf("string a1=%s\nstring b1=%s\n",a1,b1);
    
    printf("copy a1 to b1 is:\n");
    
    copy_string2(a1,pb1);   // Pass pointer variables as function arguments
    
    printf("copy string b1 = %s\n",b1);
    
    printf("\n\nPress any key to continue...\n");
    getchar();


	printf("\nCharacter arrays, string pointer parameters, and string copying demonstration:\n");
	
    void copy_string3(char*from,char*to);
	
    char*str5="Hello word";
     // char*str6="I love China";
    char str6[] = "I love China.";
    printf("str5: %s\nstr6: %s\n",str5,str6);
    
    printf("copy str5 to str6 is:\n");
    copy_string3(str5,str6);
    
    printf("Upated str5: %s\nstr6: %s\n",str5,str6);

    return 0;

}

/**********************************************************/ 
void strcpy0(char *a)
{
	const char *k = "34";
	while( *k !='\0')
	{
		*a =*k;
		a=a+1;
		k=k+1;
	}
    *a = '\0'; // Manually add the null terminator
}

/**********************************************************/ 
void strcpy1(char *str1, char *str2)
{
	for(; *str2!='\0'; str1++, str2++)
	{
		*str1=*str2;
	}
    *str1 = '\0'; // Add the missing null terminator
}

/**********************************************************/ 
/*
The function receives a copy of str3.
Inside the function, malloc allocates memory and makes the copy p point to it,
but the copy p is destroyed when the function ends.
As a result, str3 in main remains NULL and a memory leak occurs
(the memory allocated by malloc is not freed).
*/
void getMemory(char *p)
{
	/*char *p = str */
	p = (char *)malloc(100);
	strcpy(p,"hello world");
	printf("In getMemory p: %s\n",p);
}
/*
When passing a single-level pointer, the function can modify the data in the memory
that the pointer references (for example, strcpy(p, "hello")), but it cannot change
the pointer variable's address (for example, p = malloc(...)), because only a copy is modified.
*/

/**********************************************************/ 
/*
The function receives the address of str4 (a pointer-to-pointer).
Inside the function, *p directly changes the target of str4 in main.
As a result, str4 in main points to the allocated memory and can be
released correctly later with free(str4).
*/
void getMemory1(char **p)
{
	/*char **p = &str */
    // p is a pointer-to-pointer that holds the address of the external str4 variable
    // *p is equivalent to the external str4 itself
	*p = (char *)malloc(100); // Allocate memory and store the address in the external str4 variable
	strcpy(*p,"hello world");
	printf("In getMemory1 p: %s\n",*p);
}
/*
The address of str4 is passed as a pointer-to-pointer, allowing the function to access
the external str4 variable by dereferencing *p. Modifying *p directly modifies str4.
After the function returns, str4 contains the new memory address and can be
freed correctly with free(str4).
*/

/**********************************************************/ 
void copy_string1(char from[], char to[]) 
{  // Formal parameters are character arrays
    int i;
    for (i = 0; from[i] != '\0'; i++) 
	{
        to[i] = from[i];
    }
    to[i] = '\0';   // End of string
}

/**********************************************************/ 
// Formal parameters are character arrays; also define two pointer variables
void copy_string2(char from[],char to[])
{
    char *p1,*p2;
    p1=from;
    p2=to;
    while ((*p2++ = *p1++) != '\0');
}


/**********************************************************/ 
void copy_string3(char *from,char *to)
{
    for(;*from!='\0';from++,to++)
    {
        *to=*from;
    }
    *to='\0';
}


