// executado em ambiente windows
#include <stdio.h>
#include <stdlib.h>
int main()
{
   char *num=malloc(30);
   FILE *fptr;
   if ((fptr = fopen("./program5.txt","r")) == NULL){
       printf("Error! opening file");
       exit(1);
   }
   fscanf(fptr,"%[^\t]s", num);
   //fscanf(fptr,"%[^\n]s", num);
   //fscanf(fptr,"%s", num);
   printf("\nValue of n=%s", num);
   fclose(fptr); 
   return 0;
}