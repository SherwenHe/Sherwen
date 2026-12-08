#include <stdio.h>


typedef int (*fun_t)(int, int);


int sum(int num1, int num2)
{
    return num1 + num2;
}


int main()
{
    fun_t p;
    p = sum;
    int a = 3;
    int b= -4;
    printf("p(a, b) = %d\n", p(a, b));
    printf("*p(a, b) = %d\n", (*p)(a, b));
    printf("(*(&p))(a, b) = %d\n", (*(&p))(a, b));
    printf("sum(a, b) = %d\n", sum(a, b));
    printf("*sum(a, b) = %d\n", (*sum)(a, b));
    printf("%p\n", sum);
    printf("%p\n", &sum);
    printf("%p\n", *sum);
}
