#include "invert.h"
int validate(int argc,char *argv[],filenames_t **head){ 
 if(argc==1){
            printf("There is input docs\n");
            return FAILURE;
        }
        int i=1;
        while(argv[i]){
            int len=strlen(argv[i]);
            if(len<=4){
                i++;
                continue;
            }
            if(!is_txt(argv[i],len)){
                i++;
               continue;
            }
            if(!file_open(argv[i])){
                i++;
                continue;
            }
            if(!is_file_empty(argv[i])){
                i++;
                continue;
            }
            if(check_duplicate(*head,argv[i])){
              i++;
              continue;
            }
            if(is_backup_file(argv[i])){
                i++;
                continue;
            }
            insert_last(head,argv[i]);
        }
        return SUCCESS;
    }