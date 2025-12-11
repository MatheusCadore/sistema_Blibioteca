#ifndef BIBLIOTECA_H
#define BIBLIOTECA_H

#include <string>
#include <vector>
#include <limits>

using std::numeric_limits;
using std::streamsize;
using std::vector;
using namespace std;

struct Livro
{
    int id;
    std::string titulo;
    std::string autor;
    int ano_publicacao;
    std::string genero;
};

vector<Livro> carregarLivros(const std::string& nome_arquivo);

int menu();

void salvarDados(const vector<Livro>& livros, const string& nome_arquivo);

void cadastrarLivro(vector<Livro>& livros);

void listarLivros(const vector<Livro>& livros);




#endif