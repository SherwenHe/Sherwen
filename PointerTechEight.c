#include <stdio.h> 

#define  GET_MAX    0
#define  GET_MIN    1

/****************************************************************************************/
int get_max(int i,int j)
{
    return i>j?i:j;
}

int get_min(int i,int j)
{
    return i>j?j:i;
}

int compare(int i,int j,int flag)
{
    int ret;
    // This defines a function pointer that can point to the maximum or minimum function according to the flag value.
    // It allows different functions to be called flexibly.
    int (*p)(int,int);
    if(flag == GET_MAX)
        p = get_max;
    else
        p = get_min;
    ret = p(i,j);
    return ret;
}
/****************************************************************************************/

int test_function_1(int arg)
{
    printf("This msg is printed from %s ...\n", __func__);
    return arg;
}
 
int test_function_2(int arg)
{
    printf("This msg is printed from %s ...\n", __func__);
    return arg;
}
 
int test_function_3(int arg)
{
    printf("This msg is printed from %s ...\n", __func__);
    return arg;
}
 
typedef int (*FUNCTION)(int arg);// Define a new name for an integer function pointer type
 
int function_pointer_test_1(void)
{
    int ret;
    int arg = 1;
    FUNCTION func = NULL;        // Define a function pointer
 
    func = test_function_1;     // Point the function pointer to test_function_1
    //ret = test_function_1(arg); // Call test_function_1 directly by function name
    ret = func(arg);            // Call test_function_1 indirectly through the function pointer
 
    func = test_function_2;     // Point the function pointer to test_function_2
    //ret = test_function_2(arg); // Call test_function_2 directly by function name
    ret = func(arg);            // Call test_function_2 indirectly through the function pointer
 
    func = test_function_3;     // Point the function pointer to test_function_3
    //ret = test_function_3(arg); // Call test_function_3 directly by function name
    ret = func(arg);            // Call test_function_3 indirectly through the function pointer
 
    return 0;
}
 
int function_pointer_test_2(void)
{
    int ret;
    int arg = 1;
    int i = 0;
    FUNCTION func = NULL;       // Define a function pointer
    FUNCTION func_array[] =     // Define a list of functions
    {
        test_function_1,
        test_function_2,
        test_function_3,
    };
 
    // Indirectly call all three functions through a loop
    for (i = 0; i < sizeof(func_array)/sizeof(func_array[0]); i ++) 
	{
        func = func_array[i]; // Point the function pointer to the corresponding function
        ret = func(arg);      // Call the corresponding function indirectly through the pointer
    }
 
    return 0;
}
/****************************************************************************************/
 
int sum(int a,int b)
{
	return a+b;
}
int muti(int a,int b)
{
	return a*b;
}
int substract(int a,int b)
{
	return a-b;
}
 
void demoFunPoint()   
{
	// Definition of a function pointer array
	int (*funs[3])(int a,int b)={sum,substract,muti};//0 1 2
	int res=0;
	res=funs[1](5,2);// Index 1 corresponds to substract
	printf("%d\n",res);//3
    // This is commonly used for switching interfaces
}
/****************************************************************************************/


int* getallsuccess(int num,int (*pos)[4])    // Define a pointer function
{ 
  int *p;                   
  p=(int*)(pos+num);                         // Receive the pointer offset and cast it to an integer pointer
  return p;
 
}

/****************************************************************************************/
 
int main(int argc, char **argv)
{
	printf("\nIntroduction to function pointers:\n\n");
	
	int i = 5,j = 10,ret;
    ret = compare(i,j,GET_MAX);
    printf("The MAX is %d\n",ret);    
    ret = compare(i,j,GET_MIN);
    printf("The MIN is %d\n",ret);
    
    printf("Press any key to continue...\n");
    getchar();

    printf("\nIntroduction to function pointers:\n\n");
	
    function_pointer_test_1();
    printf("Press any key to continue...\n");
    getchar();

    function_pointer_test_2();  
    
    printf("Press any key to continue...\n");
    getchar();

	printf("\nIntroduction to function pointers:\n\n");
 
	demoFunPoint();
	
	printf("Press any key to continue...\n");
    getchar();
    
	printf("\nIntroduction to pointer functions:\n\n");
	
	int num=0;
 	int *pret;
	int arr[3][4]={{55,66,77,88},{44,55,66,77},{99,99,99,99}};
	printf("Enter a student number: 0, 1, or 2\n");
	scanf("%d",&num);
 
	pret=getallsuccess(num,arr);
	for(i=0;i<4;i++)                     // Print the specified array
	{
		printf("%d ",*pret++);
	}
    return 0;
}
 
/*
Summary:
Although both calling methods produce the same output, Method 2 is clearly more efficient and concise.
The code demonstrates a form of C-style polymorphism: assigning different function names to the same function pointer variable.
Calling a function through the same function pointer can produce different outputs. This is similar to polymorphism.
*/


 
    /*
    Output: both function_pointer_test functions produce the same result:
    This msg is printed from test_function_1 ...
    This msg is printed from test_function_2 ...
    This msg is printed from test_function_3 ...
    */
//__func__ is the predefine macro, and it is used to get the name of the current function. This macro is added in C99.
/*__func__ is not a required macro in every C implementation, so not all compilers support it.
If compilation fails when using __func__, the compiler does not support this macro and the program must be modified.
For example, manually define an explicit __func__ macro at the entry point of the required function.*/

 
