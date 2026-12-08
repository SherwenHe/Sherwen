#include<stdio.h>
#include<stdlib.h>
#include<string.h>

#define SIZE 4

struct Student{
	char name[10];
	int num;
	int age;
	char addr[15];
};  // Declaring it here makes it equivalent to a global variable

void main(){
	struct Student student;
	FILE *fp;  // File pointer
	if((fp = fopen("students", "rb")) == NULL){  // This check is required; open a read-only binary file
		printf("read error!\n");
		exit(0);
	}
	
	// i * sizeof(struct Student) identifies the (i+1)th data item, similar to an array where i is the index
	fseek(fp, 3*sizeof(struct Student), 0);  
	fread(&student, sizeof(struct Student), 1, fp);
	
	
	printf("%s   %d   %d   %s", student.name, student.age, student.num, student.addr);
}
