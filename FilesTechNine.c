//fscanf() function

#include <stdio.h>
#include <stdlib.h>
void main(){
    FILE *fp;
    int data[1000];
    if((fp=fopen("c:\\1\\wenjiu5.txt","r+"))==NULL){
        printf("Cannot open the file,strike any key to exit!\n");
        getchar();
        exit(0);
    }
    for(int i=0;i<1000;i++){
        if(i%20==0)
            fscanf(fp,"\n%5d",&data[i]);
        else
            fscanf(fp,",%5d",&data[i]);
    }
    fseek(fp,0,SEEK_END);
    fprintf(fp,"\n\n");
    int j=0;
    for(int i=0;i<1000;i++){
        {
            if(data[i]%7==0)
            {
                if(j%20==0)
                    fprintf(fp,"%5d",data[i]);
                if((j+1)%20==0) fprintf(fp,"\n");
                j++;
            }
        }
        fclose(fp);
    }
}
