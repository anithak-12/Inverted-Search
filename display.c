#include "invert.h"
void display(hash_t array[]){
   printf("--------------------------------------------------------------------------------\n");
   printf("%-10s%-20s%-15s%-20s%-10s\n","Index", "Word", "Filecount", "Filename", "Wordcount");
    for(int i=0;i<27;i++){
        if(array[i].link!=NULL){
            mainnode_t *temp=array[i].link;
            while(temp){
                printf("--------------------------------------------------------------------------------\n");
                 printf("%-10d%-20s%-15d", i, temp->word, temp->file_count);
                 subnode_t *subtemp=temp->sublink;
                 int flag=0;
                 while(subtemp){
                    if(flag==1){
                        printf("%45s", "");

                    }
                   printf("%-20s%-10d\n", subtemp->f_name, subtemp->word_count);
                   flag=1;
                    subtemp=subtemp->link;
                 }
                 printf("--------------------------------------------------------------------------------\n");
                 temp=temp->mainlink;
            }
        }
    }
    return;
}