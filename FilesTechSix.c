//Example: A file contains some information. Display its contents on the screen the first time and copy it to another file the second time.
#include<stdio.h>
#include<stdlib.h>
void main(){
	FILE *fp1, *fp2;
	fp1 = fopen("student.txt", "r");     // Open the file to read
	fp2 = fopen("student_copy.txt", "w");  // Open the file to write
	
	while(!feof(fp1)){     // Read characters one at a time and output them to the screen
		char ch = fgetc(fp1);
		putchar(ch);
	}
	
	rewind(fp1);  // 
	
	while(!feof(fp1)){
		char ch = fgetc(fp1);
		fputc(ch, fp2);
	}
	
	fclose(fp1);
	fclose(fp2);
}
