#include <stdio.h>
#include <stdlib.h>
int main()
{
   // char *num;
   //char num[30];
   char *num= malloc(30);
   FILE *fptr;
   
   fptr = fopen("./program3.txt","a");
   if(fptr == NULL)
   {
      printf("Error!");   
      exit(1);             
   }
   printf("Enter a string: ");
   scanf("%[^\n]%*c",num);
   printf("\n%s", num);
   fprintf(fptr,"%s","\n");
   fclose(fptr);
   return 0;
}