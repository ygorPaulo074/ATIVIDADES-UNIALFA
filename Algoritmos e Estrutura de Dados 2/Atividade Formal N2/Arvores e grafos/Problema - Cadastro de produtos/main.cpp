#include <iostream>
#include <string>

using namespace std;

struct Produto {
    int codigo;
    string nome;
    int quantidade;

    Produto* esquerda;
    Produto* direita;
};

Produto* criarProduto(int codigo, string nome, int quantidade){
    Produto* novo = new Produto;

    novo->codigo = codigo;
    novo->nome = nome;
    novo->quantidade = quantidade;
    novo->esquerda = nullptr;
    novo->direita = nullptr;

    return novo;
}

Produto* inserir(Produto* raiz, int codigo, string nome, int quantidade){
    if(raiz == nullptr){
        return criarProduto(codigo, nome, quantidade);
    }

    if (codigo < raiz->codigo){
        raiz->esquerda = inserir(raiz->esquerda, codigo, nome, quantidade);
    }else if (codigo > raiz->codigo){
        raiz->direita = inserir(raiz->direita, codigo, nome, quantidade);
    }else{
        cout << "Codigo já cadastrado \n";
    }

    return raiz;
}

Produto* buscar(Produto* raiz, int codigo){
    if (raiz == nullptr || raiz->codigo == codigo){
        return raiz;
    }

    if(codigo < raiz->codigo){
        return buscar(raiz->esquerda, codigo);
    }

    return buscar(raiz->direita, codigo);
}

Produto* menorValor(Produto* raiz){
    if(raiz == nullptr){
        return nullptr;
    }

    while(raiz->esquerda != nullptr){
        raiz = raiz->esquerda;
    }

    return raiz;
}

Produto* remover(Produto* raiz, int codigo){
    if(raiz == nullptr){
        return nullptr;
    }

    if(codigo < raiz->codigo){
        raiz->esquerda = remover(raiz->esquerda, codigo);
    }else if(codigo > raiz->codigo){
        raiz->direita = remover(raiz->direita, codigo);
    }else{
        if(raiz->esquerda == nullptr && raiz->direita == nullptr){
            delete raiz;
            return nullptr;
        }else if(raiz->esquerda == nullptr){
            Produto* temp = raiz->direita;
            delete raiz;
            return temp;
        }else if (raiz->direita == nullptr){
            Produto* temp = raiz->esquerda;
            delete raiz;
            return temp;
        }else{
            Produto* sucessor = menorValor(raiz->direita);
            raiz->nome = sucessor->nome;
            raiz->codigo = sucessor->codigo;
            raiz->quantidade = sucessor->quantidade;

            raiz->direita = remover(raiz->direita, sucessor->codigo);
        }
    }

    return raiz;
}

void listarInorder(Produto* raiz){
    if(raiz != nullptr){
        listarInorder(raiz->esquerda);
        cout << "\n Codigo: " << raiz->codigo;
        cout << "\n Nome: " << raiz->nome;
        cout << "\n Quantidade: " << raiz->quantidade; 
        listarInorder(raiz->direita);
    }
}

void exibirMenorMaior(Produto* raiz){
    if(raiz == nullptr){
        cout << "Arvore vazia \n";
        return;
    }

    Produto* menor = menorValor(raiz);
    Produto* maior = raiz;

    while(maior->direita != nullptr){
        maior = maior->direita;
    }

    cout <<"\n Menor codigo:" << menor->codigo;
    cout <<"\n Produto: " << menor->nome << "\n";

    cout << "\n Maior codigo: " << maior->codigo;
    cout << "\n Produto: " << maior->nome << "\n";  
}

void limparMemoria(Produto* raiz){
    if(raiz != nullptr){
        limparMemoria(raiz->esquerda);
        limparMemoria(raiz->direita);
        delete raiz;
    }
}

int main(){
    Produto* raiz = nullptr;

    int opcao = -1;
    int codigo;
    int quantidade;
    string nome;

    while(opcao != 0){
        cout << "1- Cadastrar \n";
        cout << "2- Buscar \n";
        cout << "3- Remover\n";
        cout << "4- Listar \n";
        cout << "5- Maior, menor \n";
        cout << "0- sair\n";

        cin >> opcao;

        switch(opcao){
            case 1: {
                cout << "Codigo?\n";
                cin >> codigo;

                cout << "Nome?\n";
                cin >> nome;

                cout << "Quantidade?\n";
                cin >> quantidade;

                raiz = inserir(raiz, codigo, nome, quantidade);
                
                cout << "Produto cadastrado (emoji de foguete)\n\n";
                break;
            }
            case 2: {
                cout << "Codigo?\n";
                cin >> codigo;

                Produto* encontrado = buscar(raiz, codigo);

                if(encontrado != nullptr){
                    cout << "Produto " << encontrado->nome << "\n";
                    cout << "Codigo " << encontrado->codigo << "\n";
                    cout << "Quantidade " << encontrado->quantidade << "\n\n";
                }else{
                    cout << "Produto nao encontrado :)\n\n";
                }
                break;
            }
            case 3:{
                cout << "Codigo?\n";
                cin >> codigo;

                if (buscar(raiz, codigo) != nullptr){
                    raiz = remover(raiz, codigo);
                    cout<<"Removido (emoji kjoinha)\n\n";
                }else{
                    cout << "Produto nao encontrado :)\n\n";
                }

                break;
            }
            case 4: {
                if (raiz == nullptr){
                    cout << "Nao tem arvre\n\n";
                }else{
                    cout<<"Todos os produtos: \n";
                    listarInorder(raiz);
                    cout << "\n";
                }
                break;
            }
            case 5:{
                exibirMenorMaior(raiz);
                break;
            }

            case 0:{
                cout<< "Tchau emoji de mao abanando\n";
                break;
            }
            default:{
                cout << "Favor, escreve direito\n\n";
            }
        }
    }

    limparMemoria(raiz);
}