// #include<stdio.h>
// #include<string.h>
#include "maine.h"
#include "analyzer.h"

int validation_arg(char *argv[]);

int main(int argc,char *argv[])
{
    if(argc != 2)
    {
        printf("arg count not match\n");
        return 0;
    }
   if(validation_arg(argv)!=SUCCESS)
   {
      printf("invalid arguments!\n");
      return 0;
   }
   //printf("valid arguments!\n");
    printf("\n\n\n*****************************************************************************************************");
    printf("\n \t\t\t\tStart : analyze %s \n\n",argv[1]);
    printf("*****************************************************************************************************\n\n\n\n");
   if (analize_code(argv) != SUCCESS)
   {
      printf("Invalid operation!\n");
   }
    printf("\n\n\n*****************************************************************************************************");
    printf("\n \t\t\t\t\tThank You ! \n\n");
    printf("*****************************************************************************************************\n");

}
int validation_arg(char *argv[])
{
    int len=strlen(argv[1]);
    if(argv[1][len-2] == '.' && argv[1][len-1] == 'c')
    {
        return SUCCESS;
    }
    return FAILURE;
}