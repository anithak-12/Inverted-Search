#include "invert.h"
int is_txt(char *argv,int len){
if(argv[len-1]=='t' && argv[len-2]=='x' && argv[len-3]=='t' && argv[len-4]=='.')
   return SUCCESS;
return 0;
}
void insert_last(filenames_t **head,char *argv){
     filenames_t *new=malloc(sizeof(filenames_t));
    if(!new)
        return;
    new->link=NULL;
    strcpy(new->filename,argv);
    if(*head==NULL){
    *head=new;
    }
    else{
    filenames_t *temp=*head,*prev=NULL;
    while(temp){
        prev=temp;
        temp=temp->link;
    }
     prev->link=new;
}
return;
}
int file_open(char *argv){
  FILE *fp=fopen(argv,"r");
  if(fp==NULL)
     return FAILURE;
    if(fp!=NULL){
        if(fgetc(fp)!=EOF){
         rewind(fp);
         fclose(fp);
         return SUCCESS;
    }
      fclose(fp);
      return FAILURE;
}
}
int is_file_empty(char *argv){
    FILE *fp=fopen(argv,"r");
    if(fp!=NULL){
        if(fgetc(fp)!=EOF){
         rewind(fp);
         fclose(fp);
         return SUCCESS;
    }
      fclose(fp);
      return FAILURE;
}
}
int check_duplicate(filenames_t *head,char *argv){
    while(head){
        if(strcmp(head->filename,argv)==0){
            return 1;
        }
        head=head->link;
    }
    return 0;
}
void print(filenames_t *head){
    printf("The valid files are:\n");
    printf("head->");
    while(head){
        printf("%s -> ",head->filename);
        head=head->link;
    }
    printf("NULL\n\n");
}

void create_HT(hash_t *HT, int size)
{
    for(int i=0;i<size;i++){
        HT[i].index=i;
        HT[i].link=NULL;
    }
    return;
}

int is_backup_file(char *filename){
    FILE *fp=fopen(filename,"r");
    if(!fp)
       return FAILURE;
    char c=fgetc(fp);
    fseek(fp,-2,SEEK_END);
    char h=fgetc(fp);
    fclose(fp);
    if(c=='#' && h=='#'){
        return SUCCESS;
    }
    else 
     return FAILURE;
}

int is_file_present(hash_t array[], char *filename){
    for(int i=0;i<27;i++){
        if(array[i].link){
            mainnode_t *temp=array[i].link;
            while(temp){
                subnode_t *subtemp=temp->sublink;
                while(subtemp){
                    if(strcmp(subtemp->f_name,filename)==0){
                        return SUCCESS;
                    }
                    subtemp=subtemp->link;
                }
                temp= temp->mainlink;
            }
        }
    }
    return FAILURE;
}

int delete_first(filenames_t **head)
{
   if(*head==NULL){
       return FAILURE;
   }
   else{
       filenames_t *temp=*head;
       *head=(*head)->link;
       free(temp);
       return SUCCESS;
   }
}