#include "invert.h"
    int main(int argc, char *argv[]){
        subnode_t *subnode=NULL;
        filenames_t *head=NULL;
        mainnode_t *mainhead=NULL;
        hash_t array[27];
	    create_HT(array, 27);
        for(int i=0;i<27;i++){
             array[i].index=i;
             array[i].link=NULL;
        }
        if(validate(argc,argv,&head)==SUCCESS){
            printf("\nInput files are validated successfully!!.. Now can continue with the Operations!\n\n");
        }
        print(head);
        int creat_flag=0;
        int update_flag=0;
        if(load(array,"res.txt")==SUCCESS){
           update_flag=1;
           printf("OLD DATA LOADED FROM SAVED FILE\n\n");
         }
        int choice;
        do{
            printf("Enter your choice\n1.Create database\n2.Display database\n3.Search database\n4.Update database\n5.Save database\n6.Exit\n");
        scanf("%d",&choice);
            switch(choice){
                case 1: if(creat_flag==0){
                        if(create_databse(&head,array) == SUCCESS)
                          printf("DATABASE CREATED SUCCESSFULLY!\n\n");
                        else
                           printf("DATABASE CREATION FAILED!\n\n");
                        creat_flag=1;
                        }
                        else 
                           printf("DATABSE IS ALREADY CREATED!\n\n");
                           break;
                case 2:display(array);
                        break;
                case 3:search(array);
                       break;
                case 4: if(creat_flag==0 && update_flag==0){
                        if(update(array)==SUCCESS)
                           printf("Update succesfull!\n");
                        else
                           printf("Error in update!\n");
                        update_flag=1;
                        }
                        else
                           printf("DATABASE IS ALREADY UPDATED!\n\n");
                        break;
                case 5:if(save(array)==SUCCESS){
                          printf("Database saved successfully!\n\n");
                       }
                       else
                           printf("Error in saving databse!\n\n");
                        break;
                default:printf("Thank you!\n\n");
            }
        }while(choice!=6);
       
    }