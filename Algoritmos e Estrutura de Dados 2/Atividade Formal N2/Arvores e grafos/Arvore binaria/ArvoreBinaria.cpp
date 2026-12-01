#include <iostream>

using namespace std;

struct No{
    int dado;
    No* esq;
    No* dir;

    No(int valor){
        dado = valor;
        esq = nullptr;
        dir = nullptr;
    }
};

No* inserir(No* raiz, int valor){
    if (raiz == nullptr){
        return new No(valor);
    }
    if (valor < raiz->dado){
        raiz->esq = inserir(raiz->esq, valor);
    }else if (valor > raiz->dado){
        raiz->dir = inserir(raiz->dir, valor);
    }

    return raiz;
}

bool buscar(No* raiz, int chave){
    if(raiz == nullptr){
        return false;
    }
    if (raiz->dado == chave){
        return true;
    }
    if (chave < raiz->dado){
        return buscar(raiz->esq, chave);
    }
    return buscar(raiz->dir, chave);
}

void emOrdem(No* raiz){
    if (raiz != nullptr){
        emOrdem(raiz->esq);
        cout << raiz->dado << " ";
        emOrdem(raiz->dir);
    }
}
int main(){
    No* raiz = nullptr;

    raiz = inserir(raiz, 50);
    inserir(raiz, 30);
    inserir(raiz, 40);
    inserir(raiz, 80);
    inserir(raiz, 70);
    inserir(raiz, 100);
    inserir(raiz, 20);
    inserir(raiz, 10);
    inserir(raiz, 12'0);
    inserir(raiz, 60);
    inserir(raiz, 90);

    cout <<"Elementos em ordem: ";
    emOrdem(raiz);
    cout << endl;

    int chave = 40;
    if (buscar(raiz, chave)){
        cout << "Elemento " << chave << " foi encontrado! :)" << endl;
    }else{
        cout << "Elemento " << chave << " não foi encontrado! :<" << endl;
    }
}