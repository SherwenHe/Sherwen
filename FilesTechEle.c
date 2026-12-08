#include <stdio.h>

int main()
{
   FILE *fp,*fpm = NULL;
   // fopen opens the file in w+ read/write mode and returns a file pointer
   /**
    r  Opens an existing text file for reading.
    w  Opens a text file for writing. If the file does not exist, creates a new one. The program starts writing at the beginning of the file. If the file exists, it is truncated to zero length before new data is written.
    a  Opens a text file for writing in append mode. If the file does not exist, creates a new one. New content is added to the existing file content.
    r+ Opens a text file for both reading and writing.
    w+ Opens a text file for both reading and writing. If the file exists, it is truncated to zero length; otherwise, a new file is created.
    a+ Opens a text file for both reading and writing. If the file does not exist, creates a new one. Reading starts at the beginning, while writing is append-only.
    **/
   fp = fopen("filetest.txt", "w+");
   // Use two output functions to write data to the file
   fprintf(fp, "This is a test for fprintf...\n");
   fputs("This is a test for fputs...\n", fp);
   // fclose closes the file. Opening a file multiple times without closing it can cause stale or inconsistent data.
   fclose(fp);
   char buff[255];
    // Open the file in read-only mode (r) and return a file pointer
   fpm = fopen("filetest.txt", "r");
   // fscanf reads a string and stops at whitespace
   fscanf(fpm, "%s", buff);
   printf("1: %s\n", buff );
   // fgets reads at most 255-1 characters and stops at \n, reading one line of data
   fgets(buff, 255, (FILE*)fpm);
   printf("2: %s\n", buff );
   // fgets reads at most 255-1 characters and stops at \n, reading one line of data
   fgets(buff, 255, (FILE*)fpm);
   printf("3: %s\n", buff );
   fclose(fpm);
   
   fp = fopen("test.txt", "w+");
    fputs("asd\n", fp);
    fputs("123456\n", fp);
    rewind(fp);

    char str[1024];
    while(fgets(str, 1024, fp) && !feof(fp))
	{
        printf("str = %s", str); 
        // Output: str = asd
        // If a newline is added after the final line, the output is
        //str = asd
        //str = 123456
    }
    // Close the file
    fclose(fp);
    
    fp = fopen("test.txt","r+");
    // Read content from the file
    char res = EOF;
    //while(res = fgetc(fp) && !feof(fp)) // This statement is incorrect
    while((res = fgetc(fp)) != EOF)
	{
        //printf("%c",res);
        printf("res = %c\n", res);
        //break;
    }
    // Close the file
    fclose(fp);
    
    
   return 0;
}
