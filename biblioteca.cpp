#include <iostream>
#include <vector>
#include <string>
#include <fstream>
#include <sstream>
#include <limits>
#include "biblioteca.h"
using namespace std;
using std::numeric_limits;
using std::streamsize;    

int menu() {
    int opcao;
    cout << "===== Sistema de Biblioteca =====" << endl;
    cout << "1. Cadastra Livro" << endl;
    cout << "2. Listar Livro" << endl;
    cout << "3. Sair" << endl;
    cout << "Escolha uma opcao: ";
    cin >> opcao;
    
    while (!(cin >> opcao)) {
            cout << "Entrada invalida. Digite um numero (1, 2 ou 3): ";
            cin.clear(); // limpa o estado de erro
            cin.ignore(numeric_limits<streamsize>::max(), '\n'); // limpa buffer
        }

        // Agora o número é válido, mas pode ser um número fora da lista
        if (opcao < 1 || opcao > 3) {
            cout << "Opcao invalida! Tente novamente." << endl;
            cin.ignore(numeric_limits<streamsize>::max(), '\n'); // limpa ENTER
            return menu(); // repete menu
        }

        cin.ignore(numeric_limits<streamsize>::max(), '\n'); // limpa ENTER para o próximo getline

        return opcao;
}

void acoesDoSistema(vector<Livro>& livros, const string& nome_arquivo) {
    
    int escolha = menu();

    if (escolha == 1) {
        cadastrarLivro(livros);
        salvarDados(livros, nome_arquivo);
        acoesDoSistema(livros, nome_arquivo);
    }
    else if (escolha == 2) {
        listarLivros(carregarLivros(nome_arquivo));
        acoesDoSistema(livros, nome_arquivo);
        
    } else {
        cout << "Saindo do sistema. Ate mais!" << endl;
        return;
    }
    
}

vector<Livro> carregarLivros(const string& nome_arquivo) {
    //Declara um vetor para armazenar os livros carregados
    vector<Livro> livros;

    //Abre o arquivo para leitura
    ifstream fin(nome_arquivo);

    //Verifica se o arquivo foi aberto com sucesso
    if (!fin.is_open()) {
        cerr << "Erro ao abrir o arquivo: " << nome_arquivo << endl;
        return livros;
    }

    string linha;

    //Lê cada linha do arquivo
    while (getline(fin, linha)) {
        if (linha.empty()) continue;
        {
            //Usa stringstream para separar os campos da linha
            stringstream ss(linha);

            //Cria um objeto Livro para armazenar os dados e variaveis auxiliares
            Livro livro;
            string ano_str, idStr;

            //Lê os campos separados por ';'
            getline(ss, idStr, ';');
            getline(ss, livro.titulo, ';');
            getline(ss, livro.autor, ';');
            getline(ss, ano_str, ';');
            getline(ss, livro.genero, ';');

            //Converte os campos numericos de string para int
            livro.id = stoi(idStr);
            livro.ano_publicacao = stoi(ano_str);

            //Adiciona o livro ao vetor
            livros.push_back(livro);
        }
    }
    return livros;
}

void salvarDados(const vector<Livro>& livros, const string& nome_arquivo) {

    //Abre o arquivo para escrita
    ofstream fout(nome_arquivo);

    //Verifica se o arquivo foi aberto com sucesso
    if (!fout.is_open()) {
        cerr << "Erro ao abrir o arquivo: " << nome_arquivo << endl;
        return;
    }

    //Escreve cada livro no arquivo
    for (size_t i = 0; i < livros.size(); i++)
    {
        fout << livros[i].id << ";"
             << livros[i].titulo << ";"
             << livros[i].autor << ";"
             << livros[i].ano_publicacao << ";"
             << livros[i].genero << ";" << endl;
    }

    //Fecha o arquivo
    fout.close();

}

void cadastrarLivro(vector<Livro>& livros) {
    //Cria um objeto Livro para armazenar os dados do novo livro
    Livro novoLivro;

    //Gera um ID unico para o novo livro
    int novoID = livros.empty() ? 1 : livros.back().id + 1;
    novoLivro.id = novoID;  

    //Limpa o buffer do teclado
    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    //Solicita os dados do livro ao usuario com validacao
    cout << "Digite o titulo do livro: ";
    getline(cin, novoLivro.titulo);
    while (novoLivro.titulo.empty()) {
        cout << "Titulo nao pode ser vazio. Digite novamente: ";
        getline(cin, novoLivro.titulo);
    }

    //Solicita os dados do livro ao usuario com validacao
    cout << "Digite o autor do livro: ";
    getline(cin, novoLivro.autor);
    while (novoLivro.autor.empty()) {
        cout << "Autor nao pode ser vazio. Digite novamente: ";
        getline(cin, novoLivro.autor);
    }

    //Solicita os dados do livro ao usuario com validacao
    cout << "Digite o ano de publicacao: ";
    while (!(cin >> novoLivro.ano_publicacao)) {
        cout << "Ano invalido. Digite um numero: ";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    //Solicita os dados do livro ao usuario com validacao
    cout << "Digite o genero do livro: ";
    getline(cin, novoLivro.genero);
    while (novoLivro.genero.empty()){
        cout << "Genero nao pode ser vazio. Digite novamente: ";
        getline(cin, novoLivro.genero);
    }

    //Adiciona o novo livro ao vetor
    livros.push_back(novoLivro);
    cout << "Livro cadastrado com sucesso!" << endl;
}

void listarLivros(const vector<Livro>& livros) {
    //Verifica se ha livros cadastrados
    if (livros.empty()) {
        cout << "Nenhum livro cadastrado." << endl;
        return;
    }

    //Exibe os dados de cada livro
    cout << "===== Lista de Livros =====" << endl;
    for (size_t i = 0; i < livros.size(); i++) {
        cout << "ID: " << livros[i].id << endl;
        cout << "Titulo: " << livros[i].titulo << endl;
        cout << "Autor: " << livros[i].autor << endl;
        cout << "Ano de Publicacao: " << livros[i].ano_publicacao << endl;
        cout << "Genero: " << livros[i].genero << endl;
        cout << "-------------------------" << endl;
    }
}