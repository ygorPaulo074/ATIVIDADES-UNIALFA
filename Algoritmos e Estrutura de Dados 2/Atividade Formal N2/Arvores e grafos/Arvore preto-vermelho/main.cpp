#include <iostream>

using namespace std;

enum Cor{
    PRETO,
    VERMELHO
};

struct No {
    int valor;
    Cor cor;

    No* esquerda;
    No* direita;
    No* pai;

    No(int valor){
        this->valor = valor;
        cor = VERMELHO;

        esquerda = nullptr;
        direita = nullptr;
        pai = nullptr;
    }
};

void rotacaoEsquerda(No*& raiz, No* atual){
    No* noDireita = atual->direita;

    atual->direita = noDireita->esquerda;

    if (noDireita->esquerda != nullptr){
        noDireita->esquerda->pai = atual;
    }

    noDireita->pai = atual->pai;

    if (atual->pai == nullptr){
        raiz = noDireita;
    }else if (atual == atual->pai->esquerda){
        atual->pai->esquerda = noDireita;
    }else{
        atual->pai->direita = noDireita;
    }

    noDireita->esquerda = atual;
    atual->pai = noDireita;
};

void rotacaoDireita(No*& raiz, No* atual){
    No* noEsquerda = atual->esquerda;

    atual->esquerda = noEsquerda->direita;

    if (noEsquerda->direita != nullptr){
        noEsquerda->direita->pai = atual;
    }

    noEsquerda->pai = atual->pai;

    if (atual->pai == nullptr){
        raiz = noEsquerda;
    }else if (atual == atual->pai->direita){
        atual->pai->direita = noEsquerda;
    }else{
        atual->pai->esquerda = noEsquerda;
    }

    noEsquerda->direita = atual;
    atual->pai = noEsquerda;
};


No* CorrigirInsercao(No* no, No*& raiz){
    while(no != raiz && no->pai->cor == VERMELHO){
        No* pai = no->pai;
        No* avo = pai->pai;

        if(pai == avo->esquerda){
            No* tio = avo->direita;

            //caso 1: tio vermelho
            if (tio!= nullptr && tio->cor == VERMELHO){
                pai->cor = PRETO;
                tio->cor = PRETO;
                avo->cor = VERMELHO;
                no = avo;
            }else {
                //caso 2: no filho direito
                if (no == pai->direita){
                    no = pai;
                    rotacaoEsquerda(raiz, no);
                }

                //caso 3
                no->pai->cor = PRETO;
                no->pai->pai->cor = VERMELHO;
                rotacaoDireita(raiz, no->pai->pai);
            }
        }else{
            No* tio = avo->esquerda;
            //caso 1
            if( tio != nullptr && tio->cor == VERMELHO){
                pai->cor = PRETO;
                tio->cor = PRETO;
                avo->cor = VERMELHO;
                no = avo;
            }else{
                if (no == pai->esquerda){
                    no = pai;
                    rotacaoDireita(raiz, no);
                }

                no->pai->cor = PRETO;
                no->pai->pai->cor = VERMELHO;
                rotacaoEsquerda(raiz, no->pai->pai);
            }
        }
    }

    raiz->cor = PRETO;

    return raiz;
}


No* inserir(int valor, No*& raiz){
    No* novo = new No(valor);

    No* pai = nullptr;
    No* atual = raiz;

    while(atual != nullptr){
        pai = atual;

        if (valor < atual->valor){
            atual = atual->esquerda;
        }else if (valor > atual->valor){
            atual = atual->direita;
        }else{
            delete novo;
            return raiz;
        }
    }

    novo->pai = pai;
    if(pai == nullptr){
        raiz = novo;
    }
    else if(valor < pai->valor){
        pai->esquerda = novo;
    }else{
        pai->direita = novo;
    }

    return CorrigirInsercao(novo, raiz);
}

void Desenhar(No* atual, int nivel = 0){
    if(atual == nullptr){
        return;
    }

    Desenhar(atual->direita, nivel + 1);

    for(int i = 0; i < nivel; i++){
        cout << "    ";
    }

    cout << atual->valor;

    if(atual->cor == VERMELHO){
        cout << " (V)";
    }else{
        cout << " (P)";
    }

    cout << endl;

    Desenhar(atual->esquerda, nivel + 1);
}

void exibir(No* atual){
    if (atual == nullptr){
        return;
    }

    exibir(atual->esquerda);

    cout << atual->valor << " ";

    exibir(atual->direita);
}

int main(){
    No* raiz = nullptr;

    raiz = inserir(98, raiz);
    raiz = inserir(35, raiz);
    raiz = inserir(22, raiz);
    raiz = inserir(83, raiz);
    raiz = inserir(45, raiz);
    raiz = inserir(12, raiz);
    raiz = inserir(8, raiz);
    raiz = inserir(33, raiz);


    exibir(raiz);
}