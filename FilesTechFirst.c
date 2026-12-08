#include <stdio.h>

int main()
{
    /*
     * Store in text form.
     * Each character is converted to its corresponding ASCII value,
     * and the binary representation of that ASCII value is stored on the computer.
     */
    int num = 666;
    FILE *fa = fopen("ascii.txt", "w");
    fprintf(fa, "%d", num);
    fclose(fa);
    
    
    /********************************************************************************/
    printf("Press any key to continue...\n");
    getchar();

    /*
     * Store in binary form.
     * The binary representation of 666 is stored directly in the file.
     */
    FILE *fb = fopen("bin.txt", "w");
    fwrite(&num, 4, 1, fb);
    fclose(fb);
    
    /********************************************************************************/
    printf("Press any key to continue...\n");
    getchar();

    // Open a file
    FILE *fp = fopen("test.txt","w+");
    char ch;
    // Write content to the file
    for(ch = 'a';ch <= 'z';++ch)
	{
       	char res = fputc(ch,fp);
        printf("%c",res);
    }
    printf("\n");
    // Close the open file
    fclose(fp);
    
    
    /********************************************************************************/
    printf("Press any key to continue...\n");
    getchar();

    // Open the file
    fp = fopen("test.txt","r+");
    
    // Read content from the file
    // Note: A file updates the position pointer only after it is read. An unread file cannot be checked for EOF with feof(fp); read first, then check.
    // int fgetc(FILE *fp): reads one character from the file and returns EOF when the end is reached
    // It normally returns an int value
    // It returns EOF when the end of the file is reached or an error occurs
	    
    char res = EOF;
    while(res = fgetc(fp) && !feof(fp))
	{
        printf("%c",res);
    }
    // Close the file
    fclose(fp);
    
    
    /********************************************************************************/
    printf("Press any key to continue...\n");
    getchar();

    // Open the file
    fp = fopen("test.txt", "r+");

    // Read content from the file
    //char res = EOF;
    while((res = fgetc(fp)) != EOF)
	{
        printf("res = %c\n", res);
    }

    // Close the open file
    fclose(fp);
    
    /********************************************************************************/
    printf("Press any key to continue...\n");
    getchar();

    FILE *fq = fopen("testq.txt", "w+");

    fputs("asd\n", fq);
    fputs("123456\n", fq); // When checking for EOF with feof(), a final line without \n may cause one line to be missed.
    rewind(fp);

    char str[1024];
    while(fgets(str, 1024, fq) && !feof(fq))
	{
        printf("str = %s", str); 
        // Output: str = asd
        // If a newline is added after the final line, the output is
        //str = asd
        //str = 123456
    }
    
    fclose(fp);
    
    /********************************************************************************/
    printf("Press any key to continue...\n");
    getchar();

	fp = fopen("test.txt", "w+");

    fputs("asd\n", fp);
    fputs("123456\n", fp);
    rewind(fp);

    //char str[1024];
    fgets(str, 1024, fp); // Reading stops at \n
    printf("str = %s", str); // asd

    fclose(fp);
    
    /********************************************************************************/
    printf("Press any key to continue...\n");
    getchar();

    fp = fopen("test.txt", "w+");
    
    fputs("asd\n", fp);
    fputs("123456", fp);
    rewind(fp);
    
    //char str[1024];
    
    while(fgets(str, 1024, fp)){ // Stop reading when the end of the file is reached
        printf("str = %s", str); // asd123456
    }
    fclose(fp);
    
    /********************************************************************************/
    printf("Press any key to continue...\n");
    getchar();
    
    fp = fopen("test.txt","w+");
    
    fputs("Hello ",fp);
    fputs("World!",fp);
    
    fclose(fp);
    
    /********************************************************************************/
    printf("Press any key to continue...\n");
    getchar();
    // Writing automatically stops when \0 is encountered
    fp = fopen("test.txt","w+");
    fputs("asd\0asdasd\n",fp);
    
    fclose(fp);
    
    /********************************************************************************/
    printf("Press any key to continue...\n");
    getchar();
    
    fp = fopen("test.txt","wb+");
    char *str1 = "Hello\0 World!";
    
    fwrite((void *)str1, 13 ,1, fp);
    
    fclose(fp);
    
    
    // test.txt contains "Hello\0 World!"
    FILE *fr = fopen("test.txt", "rb+");
    char buf[1024] = {0};
    
    int n = fread(buf, 1, 1024, fr);
    printf("%d\n", n);
    int i;
    for(i = 0; i < n; i++)
	{
        printf("%c", buf[i]);
    }
    
    fclose(fr);
    
    
    /********************************************************************************/
    printf("Press any key to continue...\n");
    getchar();
    fp = fopen("test.txt","wb+");
   	int ages[4] = {1,3,5,7};
    fwrite(ages,sizeof(ages),1,fp);
    
    rewind(fp);
    
    int t;
    while(fread(&t,sizeof(int),1,fp) > 0){
        printf("data=%d\n",t);
    }
    fclose(fp);
    

    return 0;
}
