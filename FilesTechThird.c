//fprintf() returns the number of characters successfully written, or a negative number on failure.
//fscanf() returns the number of parameters in the argument list that were successfully assigned.
#define _CRT_SECURE_NO_DEPRECATE
//Without this declaration, the program may report an error, but it is harmless.
#include<stdio.h>
#include <stdlib.h>
#define N 2
 
struct book{
    char name[10];
    int num;
    int year;
} booka[N], bookb[N], *pa, *pb;
 
int main(){
    FILE *fp;
    int i;
    pa=booka;
    pb=bookb;
    if( (fp=fopen("D:\\Hello.txt","wt+")) == NULL ){
        puts("Fail to open file!");
        exit(0);
    }
 
    // Read data from the keyboard and save it to booka
    printf("Enter data: title, quantity, and acquisition year:\n");
    for(i=0; i<N; i++,pa++){
        scanf("%s %d %d", pa->name, &pa->num, &pa->year);   
    }
    pa = booka;
    // Write the data in booka to the file
    for(i=0; i<N; i++,pa++){
        fprintf(fp,"%s %d %d\n", pa->name, pa->num, pa->year);   
    }
    // Reset the file pointer
    rewind(fp);
    // Read data from the file and save it to bookb
    for(i=0; i<N; i++,pb++){
        fscanf(fp, "%s %d %d\n", pb->name, &pb->num, &pb->year);
    }
    pb=bookb;
    // Output the data in bookb to the display
    for(i=0; i<N; i++,pb++){
        printf("%s  %d  %d\n", pb->name, pb->num, pb->year);
    }
 
    fclose(fp);
    return 0;
}
