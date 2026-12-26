#include "invert.h"
void search(hash_t array[]){
    printf("Enter the word you wants to search: ");
    char word[30];
    scanf("%s",word);
    int key;
    if(word[0]>='a' && word[0]<='z'){
        key=word[0]%97;
    }
    else if(word[0]>='A' && word[0]<='Z'){
        key=word[0]%65;
    }
    else{
         key=26;
    }
        mainnode_t *temp=array[key].link;
        while(temp){
            if(strcmp(temp->word, word)==0){
                printf("The word \"%s\" is present in %d files, and the files are:\n",word,temp->file_count);
                 subnode_t *subtemp=temp->sublink;
                 while(subtemp){
                    printf("%s -> %d\n\n",subtemp->f_name,subtemp->word_count);
                    subtemp=subtemp->link;
                 }
                 return;
            }
            temp=temp->mainlink;
        }
        printf("The word \"%s\" is not present in the databse\n\n",word);
        return;
}