/*
 * Trabalho 10 - Sistema de gestao de biblioteca
 * Conceitos: modularidade, estruturas, arrays, pesquisa e persistencia em ficheiro.
 *
 * O programa guarda os livros em "biblioteca.txt".
 * Cada linha tem o formato: codigo;titulo;autor;ano
 */

#include <iostream>
#include <fstream>
#include <sstream>
#include <string>

using namespace std;

#define MAX_LIVROS 200
#define FICHEIRO "biblioteca.txt"

struct Livro {
	int codigo;
	string titulo;
	string autor;
	int ano;
};

// Procurar livro pelo codigo
int procurar_codigo(const Livro livros[], int n, int codigo) {
	for (int i = 0; i < n; i++) {
		if (livros[i].codigo == codigo)
			return i;
	}
	return -1;
}

// Carregar livros do ficheiro
void carregar(Livro livros[], int &n) {
	ifstream f(FICHEIRO);

	if (!f.is_open())
		return;

	string linha;

	while (n < MAX_LIVROS && getline(f, linha)) {
		stringstream ss(linha);
		string campo;

		// Ler codigo
		if (!getline(ss, campo, ';'))
			continue;
		livros[n].codigo = stoi(campo);

		// Ler titulo
		if (!getline(ss, livros[n].titulo, ';'))
			continue;

		// Ler autor
		if (!getline(ss, livros[n].autor, ';'))
			continue;

		// Ler ano
		if (!getline(ss, campo, ';'))
			continue;
		livros[n].ano = stoi(campo);

		n++;
	}

	f.close();
}

// Guardar livros no ficheiro
int guardar(const Livro livros[], int n) {
	ofstream f(FICHEIRO);

	if (!f.is_open())
		return 0;

	for (int i = 0; i < n; i++) {
		f << livros[i].codigo << ";"
		  << livros[i].titulo << ";"
		  << livros[i].autor << ";"
		  << livros[i].ano << endl;
	}

	f.close();
	return 1;
}

// Listar todos os livros
void listar(const Livro livros[], int n) {
	if (n == 0)
		cout << "Nao existem livros registados." << endl;

	for (int i = 0; i < n; i++) {
		cout << livros[i].codigo << " | "
		     << livros[i].titulo << " | "
		     << livros[i].autor << " | "
		     << livros[i].ano << endl;
	}
}

// Programa principal
int main() {
	Livro livros[MAX_LIVROS];

	int n = 0, opcao, codigo, ano, pos;
	string titulo, autor;

	carregar(livros, n);

	cout << n << " livro(s) carregado(s)." << endl;

	do {
		cout << "\n=== BIBLIOTECA ===" << endl;
		cout << "1-Adicionar livro" << endl;
		cout << "2-Listar livros" << endl;
		cout << "3-Pesquisar codigo" << endl;
		cout << "0-Sair" << endl;
		cout << "Opcao: ";

		if (!(cin >> opcao))
			break;

		switch (opcao) {

		case 1:
			if (n == MAX_LIVROS) {
				cout << "Limite de livros atingido." << endl;
				break;
			}

			cout << "Codigo: ";
			if (!(cin >> codigo))
				return 1;

			if (procurar_codigo(livros, n, codigo) >= 0) {
				cout << "Esse codigo ja existe." << endl;
				break;
			}

			cout << "Titulo: ";
			cin.ignore();
			getline(cin, titulo);

			cout << "Autor: ";
			getline(cin, autor);

			cout << "Ano: ";
			if (!(cin >> ano) || ano < 0) {
				cout << "Ano invalido." << endl;
				break;
			}

			livros[n].codigo = codigo;
			livros[n].titulo = titulo;
			livros[n].autor = autor;
			livros[n].ano = ano;

			n++;

			cout << "Livro adicionado." << endl;
			break;

		case 2:
			listar(livros, n);
			break;

		case 3:
			cout << "Codigo a pesquisar: ";

			if (!(cin >> codigo))
				return 1;

			pos = procurar_codigo(livros, n, codigo);

			if (pos >= 0) {
				cout << livros[pos].codigo << " | "
				     << livros[pos].titulo << " | "
				     << livros[pos].autor << " | "
				     << livros[pos].ano << endl;
			}
			else {
				cout << "Livro nao encontrado." << endl;
			}

			break;

		case 0:
			if (guardar(livros, n))
				cout << "Dados guardados em " << FICHEIRO << "." << endl;
			else
				cout << "Erro ao guardar os dados." << endl;

			break;

		default:
			cout << "Opcao invalida." << endl;
		}

	} while (opcao != 0);

	return 0;
}
