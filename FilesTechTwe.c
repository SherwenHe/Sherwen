#include <stdio.h>

int main()
{
    FILE *fp = fopen("code.txt","r");

    char c = fgetc(fp);
    if( ferror(fp) )
    {
      printf("An error occurred while reading file.txt\n");
    }
    clearerr(fp);
    if( ferror(fp) )
    {
      printf("An error occurred while reading file.txt\n");
    }    
      
    putchar('-1');
    printf("\n");
    if (fp != NULL)
    {
        while (!feof(fp))
        {
            printf("%c",fgetc(fp));
        }

    }
    else
        printf("fail to open!");
    fclose(fp);
    
    printf("\n");
    if (fp != NULL)
    {
        char ch = fgetc(fp);
        while (!feof(fp))
        {
            putchar(ch);
            ch = fgetc(fp);
        }

    }
    else
        printf("fail to open!");
    fclose(fp);
    return 0;
}

/*
The feof function does not check whether the current pointer points to the end of the file.
Instead, it checks the return value of the previous read operation.
If the previous read returned EOF, feof(fp) is true; otherwise, it is false.

The fgetc function works by reading the content at the current pointer and then moving the pointer forward.

When feof and fgetc are used together, this can cause EOF to be read one extra time:
When fgetc reads the last character in the text file, fp points to that character. After fgetc returns the character,
fp moves forward to EOF. In the next loop iteration, feof checks whether the end of the file has been reached.
Because the previous fgetc call returned the last character in the file, feof still returns false even though fp now points to EOF.
The loop continues, and the next iteration outputs the EOF value, although the pointer can no longer move forward.

*/ 
