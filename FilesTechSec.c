#include <stdio.h>

int main(){
    FILE *fp = fopen("code.txt","r");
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
    
    
    fp = fopen("code.txt","r");
    putchar(-1);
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
    
    fp = fopen("code.txt","r");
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
    
    
	char c;
    fp = fopen("file.txt", "w");
    c = fgetc(fp);
    if( ferror(fp) )
    {
       printf("An error occurred while reading file.txt\n");
    }
    clearerr(fp);
    if( ferror(fp) )
    {
       printf("An error occurred while reading file.txt\n");
    }
    fclose(fp);

}

/*
The feof function does not check whether the current pointer points to the end of the file. Instead, it checks the return value of the previous read operation. If the previous read returned EOF, feof(fp) is true; otherwise, it is false.

The fgetc function works differently: it reads the content at the current pointer and then moves the pointer forward.

As a result, using feof and fgetc together can cause an extra EOF read:
When fgetc reads the last character in the text file, fp points to that last character. After fgetc reads the character, fp moves forward and points to EOF. In the next loop iteration, feof checks whether the end of the document has been reached.
Because the previous fgetc call read the last character in the document, feof returns false even though fp already points to EOF. The loop therefore continues. In the next iteration, it outputs the EOF value pointed to by fp, but the pointer cannot move farther because it is already at the end of the file.
*/
