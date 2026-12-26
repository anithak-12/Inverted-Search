#include "invert.h"
int create_databse(filenames_t **head ,hash_t array[] ){
    int key;
    filenames_t *HEAD=*head;
   while(HEAD){
    if(is_file_present(array,HEAD->filename)==SUCCESS){
    HEAD=HEAD->link;
    continue;
}
    FILE *fp=fopen( HEAD->filename,"r");
   if(!fp) {
    HEAD = HEAD->link;
    continue;
    }
    char words[100];
    while(fscanf(fp,"%*[; \t\r\n]"), fscanf(fp,"%99[^; \t\r\n]",words)==1){
        if(words[0] >= 'a' && words[0] <= 'z')
               key = words[0] % 97;
        else if(words[0] >= 'A' && words[0] <= 'Z')
               key = words[0] % 65;
        else{
           key=26;
        }
        if(array[key].link==NULL){
            mainnode_t *mainnode=malloc(sizeof(mainnode_t));
            subnode_t *subnode=malloc(sizeof(subnode_t));
            if(!mainnode)
               return FAILURE;
            if(!subnode)
               return FAILURE;
            mainnode->file_count = 1;
            subnode->word_count = 1;;
            strcpy(mainnode->word,words);
            array[key].link=mainnode;
            mainnode->sublink=subnode;
            strcpy(subnode->f_name,HEAD->filename);
            subnode->link=NULL;
            mainnode->mainlink=NULL;
        }
        else{
            mainnode_t *temp=array[key].link,*prev=NULL;
            while(temp){
                if(strcmp(temp->word,words)==0){
                    subnode_t *temp1= temp->sublink,*prev=NULL;
                    while(temp1){
                        if(strcmp(temp1->f_name,HEAD->filename)==0) {
                            temp1->word_count++;
                            break;
                        }
                        else{
                            prev=temp1;
                             temp1=temp1->link;
                        }
                    }
                    if(temp1==NULL){
                    subnode_t *subnode=malloc(sizeof(subnode_t));
                    if(!subnode)
                       return FAILURE;
                    temp->file_count++;
                    subnode->word_count=1;
                    if(prev)
                    prev->link=subnode;
                    else
                       temp->sublink=subnode;
                    strcpy(subnode->f_name,HEAD->filename);
                    subnode->link=NULL;
                    break;
                }
                break;
            }
                prev=temp;
                temp=temp->mainlink;
            }
            if(temp==NULL){
            mainnode_t *mainnode=malloc(sizeof(mainnode_t));
             subnode_t *subnode=malloc(sizeof(subnode_t));
             if(!mainnode)
               return FAILURE;
            if(!subnode)
               return FAILURE;
            strcpy(mainnode->word,words);
            prev->mainlink=mainnode;
            mainnode->sublink=subnode;
            strcpy(subnode->f_name,HEAD->filename);
            mainnode->file_count = 1;
            subnode->word_count = 1;
            mainnode->mainlink = NULL;
            subnode->link=NULL;
        }
        }
    }
    fclose(fp);
    HEAD=HEAD->link;
   }
   return SUCCESS;
}