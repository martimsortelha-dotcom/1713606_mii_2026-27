#include <stdio.h>
typedef struct {   
  float Peso;  // campo Peso
  int Idade;    // campo Idade
  float Altura;  // campo Altura
} Pessoa;  
void main() {
  Pessoa x;
  
  FILE *fp;
  fp = fopen("./pessoa.txt","w+");
  printf("introduzir dados de uma pessoa: Peso, Idade, Altura:\n");
  scanf("%f %d %f",&x.Peso,&x.Idade,&x.Altura);
  printf("\nPeso=%f,Idade=%d,Altura=%f",x.Peso,x.Idade,x.Altura);
  fprintf(fp,"%f",x.Peso);
  fclose(fp);
}