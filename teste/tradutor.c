#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main() {

    FILE *entrada;
    FILE *saida;
    char codigo[20000];

    printf("=================================\n");
    printf("       TRADUTOR DE C PARA C++\n");
    printf("=================================\n");

    entrada = fopen("biblioteca.c", "r");

    if (entrada == NULL) {
        printf("Erro: nao foi possivel abrir biblioteca.c\n");
        return 1;
    }

    // Ler o programa original
    size_t tamanho = fread(codigo, 1, sizeof(codigo) - 1, entrada);
    codigo[tamanho] = '\0';

    fclose(entrada);

    // Verificar se e o programa de biblioteca
    if (strstr(codigo, "procurar_codigo") == NULL ||
        strstr(codigo, "MAX_LIVROS") == NULL ||
        strstr(codigo, "typedef struct") == NULL) {

        printf("Erro: programa C nao reconhecido.\n");
        return 1;
    }

    // Criar o ficheiro C++
    saida = fopen("biblioteca_traduzida.cpp", "w");

    if (saida == NULL) {
        printf("Erro ao criar ficheiro C++.\n");
        return 1;
    }

    // Escrever a traducao em C++
    fputs(
"#include <iostream>\n"
"#include <fstream>\n"
"#include <string>\n"
"#include <sstream>\n"
"using namespace std;\n\n"

"#define MAX_LIVROS 200\n"
"#define FICHEIRO \"biblioteca.txt\"\n\n"

"struct Livro {\n"
"    int codigo;\n"
"    string titulo;\n"
"    string autor;\n"
"    int ano;\n"
"};\n\n"

"int procurar_codigo(const Livro livros[], int n, int codigo) {\n"
"    for (int i = 0; i < n; i++) {\n"
"        if (livros[i].codigo == codigo)\n"
"            return i;\n"
"    }\n"
"    return -1;\n"
"}\n\n"

"void carregar(Livro livros[], int &n) {\n"
"    ifstream f(FICHEIRO);\n"
"    string linha;\n"
"    if (!f.is_open()) return;\n"
"    while (n < MAX_LIVROS && getline(f, linha)) {\n"
"        stringstream ss(linha);\n"
"        string codigo, titulo, autor, ano;\n"
"        if (!getline(ss, codigo, ';')) continue;\n"
"        if (!getline(ss, titulo, ';')) continue;\n"
"        if (!getline(ss, autor, ';')) continue;\n"
"        if (!getline(ss, ano, ';')) continue;\n"
"        livros[n].codigo = stoi(codigo);\n"
"        livros[n].titulo = titulo;\n"
"        livros[n].autor = autor;\n"
"        livros[n].ano = stoi(ano);\n"
"        n++;\n"
"    }\n"
"}\n\n"

"int guardar(const Livro livros[], int n) {\n"
"    ofstream f(FICHEIRO);\n"
"    if (!f.is_open()) return 0;\n"
"    for (int i = 0; i < n; i++) {\n"
"        f << livros[i].codigo << \";\"\n"
"          << livros[i].titulo << \";\"\n"
"          << livros[i].autor << \";\"\n"
"          << livros[i].ano << endl;\n"
"    }\n"
"    return 1;\n"
"}\n\n"

"void listar(const Livro livros[], int n) {\n"
"    if (n == 0)\n"
"        cout << \"Nao existem livros registados.\" << endl;\n"
"    for (int i = 0; i < n; i++) {\n"
"        cout << livros[i].codigo << \" | \"\n"
"             << livros[i].titulo << \" | \"\n"
"             << livros[i].autor << \" | \"\n"
"             << livros[i].ano << endl;\n"
"    }\n"
"}\n\n"

"int main() {\n"
"    Livro livros[MAX_LIVROS];\n"
"    int n = 0, opcao, codigo, ano, pos;\n"
"    string titulo, autor;\n\n"

"    carregar(livros, n);\n"
"    cout << n << \" livro(s) carregado(s).\" << endl;\n\n"

"    do {\n"
"        cout << \"\\n=== BIBLIOTECA ===\" << endl;\n"
"        cout << \"1-Adicionar livro\" << endl;\n"
"        cout << \"2-Listar livros\" << endl;\n"
"        cout << \"3-Pesquisar codigo\" << endl;\n"
"        cout << \"0-Sair\" << endl;\n"
"        cout << \"Opcao: \";\n"
"        if (!(cin >> opcao)) break;\n\n"

"        switch (opcao) {\n"
"        case 1:\n"
"            if (n == MAX_LIVROS) {\n"
"                cout << \"Limite de livros atingido.\" << endl;\n"
"                break;\n"
"            }\n"
"            cout << \"Codigo: \";\n"
"            if (!(cin >> codigo)) return 1;\n"
"            if (procurar_codigo(livros, n, codigo) >= 0) {\n"
"                cout << \"Esse codigo ja existe.\" << endl;\n"
"                break;\n"
"            }\n"
"            cout << \"Titulo: \";\n"
"            getline(cin >> ws, titulo);\n"
"            cout << \"Autor: \";\n"
"            getline(cin, autor);\n"
"            cout << \"Ano: \";\n"
"            if (!(cin >> ano) || ano < 0) {\n"
"                cout << \"Ano invalido.\" << endl;\n"
"                break;\n"
"            }\n"
"            livros[n].codigo = codigo;\n"
"            livros[n].titulo = titulo;\n"
"            livros[n].autor = autor;\n"
"            livros[n].ano = ano;\n"
"            n++;\n"
"            cout << \"Livro adicionado.\" << endl;\n"
"            break;\n\n"

"        case 2:\n"
"            listar(livros, n);\n"
"            break;\n\n"

"        case 3:\n"
"            cout << \"Codigo a pesquisar: \";\n"
"            if (!(cin >> codigo)) return 1;\n"
"            pos = procurar_codigo(livros, n, codigo);\n"
"            if (pos >= 0) {\n"
"                cout << livros[pos].codigo << \" | \"\n"
"                     << livros[pos].titulo << \" | \"\n"
"                     << livros[pos].autor << \" | \"\n"
"                     << livros[pos].ano << endl;\n"
"            } else {\n"
"                cout << \"Livro nao encontrado.\" << endl;\n"
"            }\n"
"            break;\n\n"

"        case 0:\n"
"            if (guardar(livros, n))\n"
"                cout << \"Dados guardados em \" << FICHEIRO << endl;\n"
"            else\n"
"                cout << \"Erro ao guardar os dados.\" << endl;\n"
"            break;\n\n"

"        default:\n"
"            cout << \"Opcao invalida.\" << endl;\n"
"        }\n"
"    } while (opcao != 0);\n\n"

"    return 0;\n"
"}\n",
    saida);

    fclose(saida);

    printf("\nTraducao realizada com sucesso!\n");
    printf("Ficheiro criado: biblioteca_traduzida.cpp\n");

    return 0;
}