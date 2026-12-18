/*
 * Trabalho 10 - Sistema de gestao de biblioteca
 * Conceitos: modularidade, estruturas, arrays, pesquisa e persistencia em ficheiro.
 *
 * O programa guarda os livros em "biblioteca.txt".
 * Cada linha tem o formato: codigo;titulo;autor;ano
 */
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_LIVROS 200
#define TAM_TEXTO 100
#define FICHEIRO "biblioteca.txt"

typedef struct {
    int codigo;
    char titulo[TAM_TEXTO];
    char autor[TAM_TEXTO];
    int ano;
} Livro;

int procurar_codigo(const Livro livros[], int n, int codigo) {
    int i;
    for (i = 0; i < n; i++)
        if (livros[i].codigo == codigo) return i;
    return -1;
}

void carregar(Livro livros[], int *n) {
    FILE *f = fopen(FICHEIRO, "r");
    char linha[320], *p;
    if (f == NULL) return;

    while (*n < MAX_LIVROS && fgets(linha, sizeof(linha), f)) {
        linha[strcspn(linha, "\r\n")] = '\0';
        p = strtok(linha, ";");
        if (!p) continue;
        livros[*n].codigo = atoi(p);

        p = strtok(NULL, ";");
        if (!p) continue;
        strncpy(livros[*n].titulo, p, TAM_TEXTO - 1);
        livros[*n].titulo[TAM_TEXTO - 1] = '\0';

        p = strtok(NULL, ";");
        if (!p) continue;
        strncpy(livros[*n].autor, p, TAM_TEXTO - 1);
        livros[*n].autor[TAM_TEXTO - 1] = '\0';

        p = strtok(NULL, ";");
        if (!p) continue;
        livros[*n].ano = atoi(p);
        (*n)++;
    }
    fclose(f);
}

int guardar(const Livro livros[], int n) {
    int i;
    FILE *f = fopen(FICHEIRO, "w");
    if (f == NULL) return 0;

    for (i = 0; i < n; i++)
        fprintf(f, "%d;%s;%s;%d\n", livros[i].codigo,
                livros[i].titulo, livros[i].autor, livros[i].ano);
    fclose(f);
    return 1;
}

void listar(const Livro livros[], int n) {
    int i;
    if (n == 0) printf("Nao existem livros registados.\n");
    for (i = 0; i < n; i++)
        printf("%d | %s | %s | %d\n", livros[i].codigo,
               livros[i].titulo, livros[i].autor, livros[i].ano);
}

int main(void) {
    Livro livros[MAX_LIVROS];
    int n = 0, opcao, codigo, ano, pos;
    char titulo[TAM_TEXTO], autor[TAM_TEXTO];

    carregar(livros, &n);
    printf("%d livro(s) carregado(s).\n", n);

    do {
        printf("\n=== BIBLIOTECA ===\n");
        printf("1-Adicionar livro\n2-Listar livros\n3-Pesquisar codigo\n0-Sair\nOpcao: ");
        if (scanf("%d", &opcao) != 1) break;

        switch (opcao) {
            case 1:
                if (n == MAX_LIVROS) {
                    printf("Limite de livros atingido.\n");
                    break;
                }
                printf("Codigo: ");
                if (scanf("%d", &codigo) != 1) return 1;
                if (procurar_codigo(livros, n, codigo) >= 0) {
                    printf("Esse codigo ja existe.\n");
                    break;
                }
                printf("Titulo: ");
                scanf(" %99[^\n]", titulo);
                printf("Autor: ");
                scanf(" %99[^\n]", autor);
                printf("Ano: ");
                if (scanf("%d", &ano) != 1 || ano < 0) {
                    printf("Ano invalido.\n");
                    break;
                }
                livros[n].codigo = codigo;
                strcpy(livros[n].titulo, titulo);
                strcpy(livros[n].autor, autor);
                livros[n].ano = ano;
                n++;
                printf("Livro adicionado.\n");
                break;

            case 2:
                listar(livros, n);
                break;

            case 3:
                printf("Codigo a pesquisar: ");
                if (scanf("%d", &codigo) != 1) return 1;
                pos = procurar_codigo(livros, n, codigo);
                if (pos >= 0)
                    printf("%d | %s | %s | %d\n", livros[pos].codigo,
                           livros[pos].titulo, livros[pos].autor, livros[pos].ano);
                else
                    printf("Livro nao encontrado.\n");
                break;

            case 0:
                if (guardar(livros, n)) printf("Dados guardados em %s.\n", FICHEIRO);
                else printf("Erro ao guardar os dados.\n");
                break;

            default:
                printf("Opcao invalida.\n");
        }
    } while (opcao != 0);

    return 0;
}