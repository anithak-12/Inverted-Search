#include "invert.h"
int save(hash_t array[]){
    char filename[30];
    int res=0;
    do{
    printf("Enter the file name:");
    scanf("%s",filename);
    int len=strlen(filename);
    if(len<=4){
     printf("Invalid filename, Enter again\n");
     res=FAILURE;
        }
    else if(is_txt(filename,len)==FAILURE){
         printf("Invalid filename, Enter again\n");
         res=FAILURE;
    }
    else  res=SUCCESS;
}while(res==FAILURE);
FILE *fp=fopen(filename,"w");
if(!fp){
    printf("File open error\n");
    return FAILURE;
}
for(int i=0;i<27;i++){
    if(array[i].link){
          mainnode_t *temp=array[i].link;
          while(temp){
            fprintf(fp,"#%d;%s;%d;",i,temp->word,temp->file_count);
            subnode_t *subtemp=temp->sublink;
            while(subtemp){
                fprintf(fp,"%s;%d;",subtemp->f_name,subtemp->word_count);
                subtemp = subtemp->link;
            }
            fprintf(fp,"#\n");
            temp =temp->mainlink;
          }
    }
}
fclose(fp);
return SUCCESS;
}