#include <iostream>
#include <string>

using namespace std;

enum Cor{
    PRETO,
    VERMELHO
};

struct No {
    // Cada funcionario e um No na arvore Rubro-Negra.
    // Funcionario possui: Matricula, Nome e Salario

    int matricula; // Como a arvore e ordenada pela matricula, ela e a chave
    string nome;
    int salario;
    Cor cor;

    No* esquerda;
    No* direita;
    No* pai;

    No(int matricula, string nome, int salario){
        this->matricula = matricula;
        this->nome = nome;
        this->salario = salario;
        cor = VERMELHO; // todo no novo nasce vermelho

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

    raiz->cor = PRETO; // a raiz deve permanecer preta

    return raiz;
}


No* inserir(int matricula, string nome, int salario, No*& raiz){
    No* novo = new No(matricula, nome, salario);

    No* pai = nullptr;
    No* atual = raiz;

    while(atual != nullptr){
        pai = atual;

        if (matricula < atual->matricula){
            atual = atual->esquerda;
        }else if (matricula > atual->matricula){
            atual = atual->direita;
        }else{
            // Rejeita duplicidade
            cout << "Funcionario com matricula " << matricula << " ja existe na arvore." << endl;
            delete novo;
            return raiz;
        }
    }

    novo->pai = pai;
    if(pai == nullptr){
        raiz = novo;
    }
    else if(matricula < pai->matricula){
        pai->esquerda = novo;
    }else{
        pai->direita = novo;
    }

    return CorrigirInsercao(novo, raiz);
}

No* buscar(No* atual, int matricula){
    if (!atual) return nullptr;
    if (matricula == atual->matricula) return atual;

    if (matricula < atual->matricula)
        return buscar(atual->esquerda, matricula);
    return buscar(atual->direita, matricula);
}

No* encontrarMinimo(No* atual){
    while (atual->esquerda != nullptr)
        atual = atual->esquerda;
    return atual;
}

bool ehPreto(No* no){
    // Folha (nullptr) conta como preto
    return no == nullptr || no->cor == PRETO;
}

void transplantar(No*& raiz, No* antigo, No* novo){
    // Coloca "novo" no lugar de "antigo" (ajusta apenas o pai)
    if (antigo->pai == nullptr){
        raiz = novo;
    }else if (antigo == antigo->pai->esquerda){
        antigo->pai->esquerda = novo;
    }else{
        antigo->pai->direita = novo;
    }

    if (novo != nullptr){
        novo->pai = antigo->pai;
    }
}

void CorrigirRemocao(No* no, No* pai, No*& raiz){
    // "no" carrega um preto extra (duplo-preto), pois o no preto removido
    // deixou um caminho com um preto a menos.
    // Como folhas sao nullptr, o pai e passado a parte.
    while (no != raiz && ehPreto(no)){
        if (no == pai->esquerda){
            No* irmao = pai->direita;

            //caso 1: irmao vermelho (rotaciona para ter irmao preto)
            if (irmao->cor == VERMELHO){
                irmao->cor = PRETO;
                pai->cor = VERMELHO;
                rotacaoEsquerda(raiz, pai);
                irmao = pai->direita;
            }

            //caso 2: irmao preto com dois filhos pretos (empurra o problema para cima)
            if (ehPreto(irmao->esquerda) && ehPreto(irmao->direita)){
                irmao->cor = VERMELHO;
                no = pai;
                pai = no->pai;
            }else{
                //caso 3: filho direito do irmao e preto (transforma no caso 4)
                if (ehPreto(irmao->direita)){
                    irmao->esquerda->cor = PRETO;
                    irmao->cor = VERMELHO;
                    rotacaoDireita(raiz, irmao);
                    irmao = pai->direita;
                }

                //caso 4: filho direito do irmao e vermelho (resolve com uma rotacao)
                irmao->cor = pai->cor;
                pai->cor = PRETO;
                irmao->direita->cor = PRETO;
                rotacaoEsquerda(raiz, pai);
                no = raiz;
            }
        }else{
            No* irmao = pai->esquerda;

            //caso 1
            if (irmao->cor == VERMELHO){
                irmao->cor = PRETO;
                pai->cor = VERMELHO;
                rotacaoDireita(raiz, pai);
                irmao = pai->esquerda;
            }

            //caso 2
            if (ehPreto(irmao->esquerda) && ehPreto(irmao->direita)){
                irmao->cor = VERMELHO;
                no = pai;
                pai = no->pai;
            }else{
                //caso 3
                if (ehPreto(irmao->esquerda)){
                    irmao->direita->cor = PRETO;
                    irmao->cor = VERMELHO;
                    rotacaoEsquerda(raiz, irmao);
                    irmao = pai->esquerda;
                }

                //caso 4
                irmao->cor = pai->cor;
                pai->cor = PRETO;
                irmao->esquerda->cor = PRETO;
                rotacaoDireita(raiz, pai);
                no = raiz;
            }
        }
    }

    if (no != nullptr){
        no->cor = PRETO;
    }
}

void destruir(No*& raiz, int matricula){
    No* alvo = buscar(raiz, matricula);
    if (alvo == nullptr) return;

    // No com dois filhos: copia os dados do sucessor e passa a remover ele
    if (alvo->esquerda != nullptr && alvo->direita != nullptr){
        No* sucessor = encontrarMinimo(alvo->direita);
        alvo->matricula = sucessor->matricula;
        alvo->nome = sucessor->nome;
        alvo->salario = sucessor->salario;
        alvo = sucessor; // agora o no a remover tem no maximo um filho
    }

    // O filho (ou nullptr) sobe no lugar do no removido
    No* filho = (alvo->esquerda != nullptr) ? alvo->esquerda : alvo->direita;
    No* pai = alvo->pai;
    transplantar(raiz, alvo, filho);

    // Remover no vermelho nao quebra nenhuma propriedade.
    // Remover no preto deixa um caminho com um preto a menos:
    if (alvo->cor == PRETO){
        if (!ehPreto(filho)){
            filho->cor = PRETO; // filho vermelho assume o preto que saiu
        }else{
            CorrigirRemocao(filho, pai, raiz); // duplo-preto: rebalanceia
        }
    }

    delete alvo;
}

int contar(No* atual){
    if (atual == nullptr) return 0;
    return 1 + contar(atual->esquerda) + contar(atual->direita);
}

void exibir(No* atual){
    if (atual == nullptr){
        return;
    }

    exibir(atual->esquerda);

    cout << "Matricula: " << atual->matricula
         << " | Nome: " << atual->nome
         << " | Salario: " << atual->salario << '\n';

    exibir(atual->direita);
}

int main(){
    No* raiz = nullptr;
    int opcao;

    while (true) {
        cout << "\n=== Funcionarios (Rubro-Negra) ===\n"
             << "1. Cadastrar funcionario\n"
             << "2. Buscar funcionario por matricula\n"
             << "3. Remover funcionario por matricula\n"
             << "4. Atualizar salario\n"
             << "5. Listar por matricula crescente\n"
             << "6. Exibir quantidade de funcionarios\n"
             << "0. Sair\n"
             << "Opcao: ";
        if (!(cin >> opcao) || opcao == 0) break;

        switch (opcao) {
        case 1: {
            int matricula;
            int salario;
            string nome;

            cout << "Matricula: ";
            if (!(cin >> matricula)) break;
            cout << "Salario (inteiro): ";
            if (!(cin >> salario)) break;
            cout << "Nome: ";
            if (!getline(cin >> ws, nome)) break;
            raiz = inserir(matricula, nome, salario, raiz);
            break;
        }
        case 2: {
            int matricula;
            cout << "Matricula para busca: ";
            if (!(cin >> matricula)) break;
            No* funcionario = buscar(raiz, matricula);
            if (funcionario == nullptr) {
                cout << "Funcionario nao encontrado.\n";
            } else {
                cout << "Matricula: " << funcionario->matricula
                     << " | Nome: " << funcionario->nome
                     << " | Salario: " << funcionario->salario << '\n';
            }
            break;
        }
        case 3: {
            int matricula;
            cout << "Matricula para remocao: ";
            if (!(cin >> matricula)) break;
            if (buscar(raiz, matricula) == nullptr) {
                cout << "Funcionario nao encontrado.\n";
            } else {
                destruir(raiz, matricula);
                cout << "Funcionario removido.\n";
            }
            break;
        }
        case 4: {
            int matricula;
            int novoSalario;
            cout << "Matricula: ";
            if (!(cin >> matricula)) break;
            No* funcionario = buscar(raiz, matricula);
            if (funcionario == nullptr) {
                cout << "Funcionario nao encontrado.\n";
                break;
            }
            cout << "Novo salario: ";
            if (!(cin >> novoSalario)) break;
            funcionario->salario = novoSalario;
            cout << "Salario atualizado.\n";
            break;
        }
        case 5:
            exibir(raiz);
            break;
        case 6:
            cout << "Total de funcionarios: " << contar(raiz) << '\n';
            break;
        default:
            cout << "Opcao invalida.\n";
            break;
        }
    }

    return 0;
}
