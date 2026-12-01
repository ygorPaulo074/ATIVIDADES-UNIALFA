#include <iostream>
#include <algorithm>
#include <string>
#include <vector>
struct No {
    // Cada produto e um No na arvore AVL.
    // Produto possui: Codigo Numerico, Nome e Preco
    
    int codigo; // Como a arvore e ordenada pelo codigo, ele e o mesmo que a chave
    std::string nome;
    int preco;

    int altura = 1; // folha tem altura 1
    No* esquerda = nullptr;
    No* direita = nullptr;
    int fb;  // fator de balanceamento
};

int altura(No* no_atual) {
    if (no_atual != nullptr)
        return no_atual->altura;   // no existe: devolve a altura guardada nele
    else
        return 0;  
}

int fatorBalanceamento(No* no_atual) {
    if (!no_atual) return 0;
    return altura(no_atual->esquerda) - altura(no_atual->direita);
}

void atualizarAltura(No* no_atual) {
    int altura_esq = altura(no_atual->esquerda);
    int altura_dir = altura(no_atual->direita);

    if (altura_esq > altura_dir)
        no_atual->altura = 1 + altura_esq;
    else
        no_atual->altura = 1 + altura_dir;
}

No* rotacaoDireita(No* no_desbalanceado) {
    No* novo_topo = no_desbalanceado->esquerda;

    no_desbalanceado->esquerda = novo_topo->direita;
    novo_topo->direita = no_desbalanceado;

    atualizarAltura(no_desbalanceado);   // primeiro quem desceu
    atualizarAltura(novo_topo);          // depois quem subiu
    return novo_topo;
}

No* rotacaoEsquerda(No* no_desbalanceado) {
    No* novo_topo = no_desbalanceado->direita;

    no_desbalanceado->direita = novo_topo->esquerda;
    novo_topo->esquerda = no_desbalanceado;

    atualizarAltura(no_desbalanceado);
    atualizarAltura(novo_topo);
    return novo_topo;
}

No* balancear(No* no_atual) {

    atualizarAltura(no_atual);
    int fator = fatorBalanceamento(no_atual);

    // Pesado a esquerda
    if (fator > 1) {
        if (fatorBalanceamento(no_atual->esquerda) < 0)            // Esquerda-Esquerda
            no_atual->esquerda = rotacaoEsquerda(no_atual->esquerda);
        return rotacaoDireita(no_atual);                      // Esquerda-Direita
    }

    // Pesado a direita
    if (fator < -1) {
        if (fatorBalanceamento(no_atual->direita) > 0)            // Direita-Direita
            no_atual->direita = rotacaoDireita(no_atual->direita);
        return rotacaoEsquerda(no_atual);                     // Direita-Esquerda
    }

    return no_atual;   // ja estava equilibrado
};

No* encontrarMinimo(No* no_atual) {
    while (no_atual && no_atual->esquerda)
        no_atual = no_atual->esquerda;
    return no_atual;
};

No* inserir(No* raiz, int codigo, int preco, std::string nome) {
    // Rejeita duplicidade
    if (raiz != nullptr && codigo == raiz->codigo) {
        std::cout << "Produto com codigo " << codigo << " ja existe na arvore." << std::endl;
        return raiz; // Retorna a raiz sem alteracoes
    }

    // Funcao para inserir um produto na Arvore Binaria
    if (raiz != nullptr) {
        if (codigo < raiz->codigo) {
            raiz->esquerda = inserir(raiz->esquerda, codigo, preco, nome);
        } else if (codigo > raiz->codigo) {
            raiz->direita = inserir(raiz->direita, codigo, preco, nome);
        }
    } else {
        raiz = new No();
        raiz->codigo = codigo; // A chave e o codigo do produto
        raiz->preco = preco; // Preco do produto atribuido ao no
        raiz->nome = nome; // Nome do produto atribuido ao no
    }
    return balancear(raiz); // Reequilibrar a arvore apos a insercao do no
};

No* buscar(No* no_atual, int valor) {
    if (!no_atual) return nullptr;
    if (valor == no_atual->codigo) return no_atual;

    if (valor < no_atual->codigo)
        return buscar(no_atual->esquerda, valor);
    return buscar(no_atual->direita, valor);
};

No* destruir(No* no_atual, int codigo) {
    if (!no_atual) return nullptr;

    if (codigo < no_atual->codigo) {
        no_atual->esquerda = destruir(no_atual->esquerda, codigo);
    } else if (codigo > no_atual->codigo) {
        no_atual->direita = destruir(no_atual->direita, codigo);
    } else {
        // No a ser removido encontrado
        if (!no_atual->esquerda) {
            No* temp = no_atual->direita;
            delete no_atual;
            return temp;
        } else if (!no_atual->direita) {
            No* temp = no_atual->esquerda;
            delete no_atual;
            return temp;
        }

        // No com dois filhos
        No* temp = encontrarMinimo(no_atual->direita);
        no_atual->codigo = temp->codigo;
        no_atual->preco = temp->preco;
        no_atual->nome = temp->nome;
        no_atual->direita = destruir(no_atual->direita, temp->codigo);
    }

    return balancear(no_atual);
}

void listarProdutosCodigo(No* raiz) {
    if (raiz == nullptr) return;

    listarProdutosCodigo(raiz->esquerda);
    std::cout << "Codigo: " << raiz->codigo
              << " | Nome: " << raiz->nome
              << " | Preco: " << raiz->preco << '\n';
    listarProdutosCodigo(raiz->direita);
}

void coletarProdutos(No* raiz, std::vector<No*>& produtos) {
    if (raiz == nullptr) return;

    produtos.push_back(raiz);
    coletarProdutos(raiz->esquerda, produtos);
    coletarProdutos(raiz->direita, produtos);
}

void listarProdutosPreco(No* raiz) {
    std::vector<No*> produtos;
    coletarProdutos(raiz, produtos);
    std::sort(produtos.begin(), produtos.end(),
        [](No* a, No* b) { return a->preco < b->preco; });

    for (No* produto : produtos) {
        std::cout << "Preco: " << produto->preco
                  << " | Codigo: " << produto->codigo
                  << " | Nome: " << produto->nome << '\n';
    }
}

int main() {
    No* raiz = nullptr;
    int opcao;

    while (true) {
        std::cout << "\n=== Estoque de produtos (AVL) ===\n"
                  << "1. Cadastrar produto\n"
                  << "2. Buscar produto por codigo\n"
                  << "3. Remover produto por codigo\n"
                  << "4. Listar por codigo crescente\n"
                  << "5. Listar por preco crescente\n"
                  << "0. Sair\n"
                  << "Opcao: ";
        if (!(std::cin >> opcao) || opcao == 0) break;

        switch (opcao) {
        case 1: {
            int codigo;
            int preco;
            std::string nome;

            std::cout << "Codigo: ";
            if (!(std::cin >> codigo)) break;
            std::cout << "Preco (inteiro): ";
            if (!(std::cin >> preco)) break;
            std::cout << "Nome: ";
            if (!std::getline(std::cin >> std::ws, nome)) break;
            raiz = inserir(raiz, codigo, preco, nome);
            break;
        }
        case 2: {
            int codigo;
            std::cout << "Codigo para busca: ";
            if (!(std::cin >> codigo)) break;
            No* produto = buscar(raiz, codigo);
            if (produto == nullptr) {
                std::cout << "Produto nao encontrado.\n";
            } else {
                std::cout << "Codigo: " << produto->codigo
                          << " | Nome: " << produto->nome
                          << " | Preco: " << produto->preco << '\n';
            }
            break;
        }
        case 3: {
            int codigo;
            std::cout << "Codigo para remocao: ";
            if (!(std::cin >> codigo)) break;
            if (buscar(raiz, codigo) == nullptr) {
                std::cout << "Produto nao encontrado.\n";
            } else {
                raiz = destruir(raiz, codigo);
                std::cout << "Produto removido.\n";
            }
            break;
        }
        case 4:
            listarProdutosCodigo(raiz);
            break;
        case 5:
            listarProdutosPreco(raiz);
            break;
        default:
            std::cout << "Opcao invalida.\n";
            break;
        }
    }

    return 0;
}
