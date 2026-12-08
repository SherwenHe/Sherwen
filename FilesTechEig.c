//fprintf() function

#include <stdio.h>
#include <stdlib.h>

void main(){
    FILE *fp;
    int data[1000];
    for(int i=0;i<1000;i++)
        data[i]=(rand()%1000);// Generate 1000 random numbers between 0 and 999
    if((fp=fopen("c:\\1\\wenjiu5.txt","w"))==NULL){
        printf("Cannot open the file,strike any key to exit!\n");
        getchar();
        exit(0);
    }
    for(i=0;i<1000;i++){
        if(i%20==0)
            fprintf(fp,"\n%5d",data[i]);
        else
            fprintf(fp,",%5d",data[i]);
        if((i+1)%20==0)
            fprintf(fp,"\n");
    }
    fclose(fp);

}
