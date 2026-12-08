//fputs/fgets

#include <stdio.h>
#include <stdlib.h>
void main(){
    FILE *fp;
    char s[][15]={"BeiJing","ShangHai","GuangZhou","NanJing","HangZhou"};
    if((fp=fopen("c:\\1\\wenjiu3.txt","w"))==NULL)
    /*fopen() can only open existing files and cannot create directories. It searches the specified directory for the requested file.
    If the required directory does not exist, the system returns NULL.*/
    {
        printf("Cannot open the file,strike any key to exit!\n");
        getchar();
        exit(0);
    }
    for(int i=0;i<6;i++){
        fputs(s[i],fp);
        fputs("\n",fp);
    }
    fclose(fp);
    
    char ss[6][15];
    if((fp=fopen("c:\\1\\wenjiu3.txt","r"))==NULL){
        printf("Cannot open the file,strike any key to exit!\n");
        getchar();
        exit(0);
    }
    for(int i=0;i<6;i++){
        fgets(ss[i],15,fp);
        if(i%2==0)
            printf("%s",ss[i]);
    }
    fclose(fp);
}// The sixth line in the file may appear as the string "'jb"
