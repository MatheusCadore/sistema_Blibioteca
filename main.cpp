#include <iostream>
#include <vector>
#include "biblioteca.h"
#include "biblioteca.cpp"
#include <string>
using namespace std;


int main() {

    const string nome_arquivo = "data.txt";
    vector<Livro> livros = carregarLivros(nome_arquivo);

    acoesDoSistema(livros, nome_arquivo);

    return 0;
}


