#include <stdio.h>
#include <stdlib.h>
 
int main()
{
	int* p = (int*)malloc(40);
	// Expand the allocated memory
	int* ptr = (int*)realloc(p, 80);
	if (ptr != NULL)
	{
		p = ptr;
		ptr = NULL;
	}
	// When realloc fails to allocate memory, it returns NULL
	// Release memory
	free(p);
	p = NULL;
	
	/****************************************************/
	p = (int*)malloc(40);
	if (p == NULL)
	{
		printf("%s\n", strerror(errno));
		return 1;
	}
 
	// Use the allocated memory
	int i = 0;
	for (i = 0; i < 10; i++)
	{
		*(p + i) = i;
	}
	for (i = 0; i < 10; i++)
	{
		printf("%d ", *(p + i));
	}
	printf("\n");
	
	/****************************************************/
	// Increase the allocated memory size
	ptr = (int*)realloc(p, 80);
	// When realloc fails to allocate memory, it returns NULL
	if (ptr != NULL)
	{
		p = ptr;
		ptr = NULL;
	}
	for (i = 10; i < 20; i++)
	{
		*(p + i) = i;
	}
	for (i = 10; i < 20; i++)
	{
		printf("%d ", *(p + i));
	}
	return 0;
}
