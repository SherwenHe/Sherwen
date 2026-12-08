#include<stdio.h>
#include<stdlib.h>
#include<string.h>

#define SIZE 4

struct Student{
	char name[10];
	int num;
	int age;
	char addr[15];
}stu[SIZE];  // Declaring it here makes it equivalent to a global variable

void read(){
	int i;
	FILE *fp;  // File pointer
	if((fp = fopen("students", "rb")) == NULL){  // Open a binary file to read data
		printf("read error!\n");
		exit(0);
	}
	
	for(i = 0; i < SIZE; i++){
		fread(&stu[i], sizeof(struct Student), 1, fp);  // Read one data block from the file; reads and writes use binary format
	}
	
	fclose(fp);
}


void write(){
	int i;
	FILE *fp;  // File pointer
	if((fp = fopen("students", "wb")) == NULL){  // Open a binary file to write data
		printf("read error!\n");
		exit(0);
	}
	
	for(i = 0; i < SIZE; i++){
		fwrite(&stu[i], sizeof(struct Student), 1, fp);  // Write one data block to the file; reads and writes use binary format
	}
	
	fclose(fp);
}


void main(){
	int i;
	
	for(i = 0; i < SIZE; i++){
		// No address-of operator (&) is needed for %s because the array name is already an address; int and float values require &.
		scanf("%s %d %d %s", stu[i].name, &stu[i].age, &stu[i].num, stu[i].addr);
	}
	
	write();
    
	read();
	
	for(i = 0; i < SIZE; i++){
		printf("%s    %d    %d    %s\n", stu[i].name, stu[i].age, stu[i].num, stu[i].addr);
	}
}
