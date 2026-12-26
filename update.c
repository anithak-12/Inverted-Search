#include "invert.h"
int update(hash_t array[]){
     char filename[30];
    int res=0;
    do{
     printf("Enter the file name to be updated: ");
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
    else if(!is_backup_file(filename)){
        printf("Its not a backup file!\n");
        res = FAILURE;
    }
    else  res=SUCCESS;
}while(res==FAILURE);
return load(array,filename);
}
int load(hash_t array[],const char *filename){
    FILE *fp=fopen(filename,"r");
    if(!fp){
        printf("Unable to open the file!\n");
        return FAILURE;
    }
char str[1000];
while(fgets(str, sizeof(str), fp))
{
    char *token = strtok(str, ";");
    int index = atoi(token + 1);
    token = strtok(NULL, ";");
    char word[WORD_SIZE];
    strcpy(word, token);
    token = strtok(NULL, ";");
    int file_count = atoi(token);
    mainnode_t *new = malloc(sizeof(mainnode_t));
    if(new == NULL){
        fclose(fp);
        return FAILURE;
    }

    strcpy(new->word, word);
    new->file_count = file_count;
    new->sublink = NULL;
    new->mainlink = NULL;

    subnode_t *prev = NULL;

    for(int i = 0; i < file_count; i++)
    {
        token = strtok(NULL, ";");
        subnode_t *subnew = malloc(sizeof(subnode_t));
        if(subnew == NULL){
            fclose(fp);
            return FAILURE;
        }

        strcpy(subnew->f_name, token);
        token = strtok(NULL, ";");
        subnew->word_count = atoi(token);
        subnew->link = NULL;

        if(new->sublink == NULL)
            new->sublink = subnew;
        else
            prev->link = subnew;
        prev = subnew;
    }
    if(array[index].link == NULL){
        array[index].link = new;
    }
    else{
        mainnode_t *temp = array[index].link;
        while(temp->mainlink)
            temp = temp->mainlink;
        temp->mainlink = new;
    }
}
fclose(fp);
return SUCCESS; 
}