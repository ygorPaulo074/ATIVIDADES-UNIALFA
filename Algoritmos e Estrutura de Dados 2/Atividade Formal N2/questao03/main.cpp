#include <iostream>
#include <vector>
#include <queue>
#include <limits>
#include <algorithm>
#include <string>

using namespace std;

class Grafo {
    // Cada cidade e um vertice do grafo.
    // Cada estrada e uma aresta direcional e ponderada (distancia em km).
    private:
        vector<string> cidades;                // nome de cada vertice (indice = id da cidade)
        vector<vector<pair<int,int>>> adj;     // lista de adjacencia: {destino, distancia}

    public:
        int buscarCidade(string nome){
            // Devolve o indice da cidade, ou -1 se ela nao estiver cadastrada
            for(int i = 0; i < cidades.size(); i++){
                if (cidades[i] == nome){
                    return i;
                }
            }
            return -1;
        }

        int totalCidades(){
            return cidades.size();
        }

        void adicionarCidade(string nome){
            // Rejeita duplicidade
            if (buscarCidade(nome) != -1){
                cout << "Cidade " << nome << " ja esta cadastrada." << endl;
                return;
            }

            cidades.push_back(nome);
            adj.push_back({}); // nova lista de adjacencia vazia para o novo vertice
        }

        void adicionarEstrada(string origem, string destino, int distancia){
            int i = buscarCidade(origem);
            int j = buscarCidade(destino);

            if (i == -1 || j == -1){
                cout << "Cidade nao cadastrada." << endl;
                return;
            }

            // A distancia deve ser positiva
            if (distancia <= 0){
                cout << "A distancia deve ser um valor positivo." << endl;
                return;
            }

            // Rejeita estrada repetida na mesma direcao
            for(auto vizinho : adj[i]){
                if (vizinho.first == j){
                    cout << "Ja existe estrada de " << origem << " para " << destino << "." << endl;
                    return;
                }
            }

            // Estrada direcional: so insere na lista da origem
            adj[i].push_back({j, distancia});
        }

        void mostrarGrafo(){
            for(int i = 0; i < adj.size(); i++){
                cout << cidades[i] << ": ";

                if (adj[i].empty()){
                    cout << "(sem saidas)";
                }

                for(auto vizinho : adj[i]){
                    cout << "-> " << cidades[vizinho.first] << " (" << vizinho.second << " km) ";
                }

                cout << endl;
            }
        }

        bool existeRota(string origem, string destino){
            int i = buscarCidade(origem);
            int j = buscarCidade(destino);

            if (i == -1 || j == -1){
                cout << "Cidade nao cadastrada." << endl;
                return false;
            }

            // BFS a partir da origem, seguindo o sentido das estradas
            vector<bool> visitado(adj.size(), false);
            queue<int> fila;

            visitado[i] = true;
            fila.push(i);

            while (!fila.empty()){
                int atual = fila.front();
                fila.pop();

                if (atual == j){
                    return true;
                }

                for(auto vizinho : adj[atual]){
                    if (!visitado[vizinho.first]){
                        visitado[vizinho.first] = true;
                        fila.push(vizinho.first);
                    }
                }
            }

            return false;
        }

        void dijkstra(string origem, string destino){
            int i = buscarCidade(origem);
            int j = buscarCidade(destino);

            if (i == -1 || j == -1){
                cout << "Cidade nao cadastrada." << endl;
                return;
            }

            int n = adj.size();
            const int INF = numeric_limits<int>::max();

            vector<int> distancia(n, INF);
            vector<int> anterior(n, -1);

            priority_queue<
            pair<int, int>,
            vector<pair<int,int>>,
            greater<pair<int,int>>
            > fila;

            distancia[i] = 0;
            fila.push({0, i});

            while (!fila.empty()){
                int distanciaAtual = fila.top().first;
                int atual = fila.top().second;

                fila.pop();

                // Entrada antiga da fila: ja existe um caminho melhor
                if (distanciaAtual != distancia[atual]){
                    continue;
                }

                for (auto vizinho : adj[atual]){
                    int proximo = vizinho.first;
                    int novaDistancia = distanciaAtual + vizinho.second;

                    if (novaDistancia < distancia[proximo]){
                        distancia[proximo] = novaDistancia;
                        anterior[proximo] = atual;

                        fila.push({novaDistancia, proximo});
                    }
                }
            }

            // Destino nunca foi alcancado
            if (distancia[j] == INF){
                cout << "Nao ha rota disponivel de " << origem << " para " << destino << "." << endl;
                return;
            }

            // Reconstroi o caminho de tras para frente usando "anterior"
            vector<int> caminho;
            int atual = j;
            while (atual != -1){
                caminho.push_back(atual);
                atual = anterior[atual];
            }

            reverse(caminho.begin(), caminho.end());

            cout << "Caminho: ";
            for (int k = 0; k < caminho.size(); k++){
                cout << cidades[caminho[k]];

                if (k < caminho.size() - 1){
                    cout << " -> ";
                }
            }
            cout << "\nDistancia total: " << distancia[j] << " km" << endl;
        }
};

void carregarSeed(Grafo& g){
    // Cidades e estradas pre-cadastradas para a apresentacao
    string cidades[] = {
        "Goiania", "Anapolis", "Brasilia", "Uberlandia", "Belo Horizonte",
        "Sao Paulo", "Rio de Janeiro", "Curitiba", "Vitoria",
        "Campo Grande", "Cuiaba", "Palmas"
    };

    for (string cidade : cidades){
        g.adicionarCidade(cidade);
    }

    // Estradas de mao dupla (cadastradas nos dois sentidos)
    struct Estrada { string a; string b; int km; };
    Estrada duplas[] = {
        {"Goiania", "Anapolis", 55},
        {"Anapolis", "Brasilia", 140},
        {"Goiania", "Brasilia", 209},
        {"Goiania", "Uberlandia", 330},
        {"Uberlandia", "Belo Horizonte", 560},
        {"Uberlandia", "Sao Paulo", 580},
        {"Sao Paulo", "Rio de Janeiro", 430},
        {"Sao Paulo", "Curitiba", 410},
        {"Belo Horizonte", "Rio de Janeiro", 440}
    };

    for (Estrada e : duplas){
        g.adicionarEstrada(e.a, e.b, e.km);
        g.adicionarEstrada(e.b, e.a, e.km);
    }

    // Estradas de mao unica (so um sentido)
    g.adicionarEstrada("Brasilia", "Belo Horizonte", 740);
    g.adicionarEstrada("Belo Horizonte", "Vitoria", 520);
    g.adicionarEstrada("Vitoria", "Rio de Janeiro", 520);
    g.adicionarEstrada("Goiania", "Campo Grande", 830);
    g.adicionarEstrada("Campo Grande", "Cuiaba", 700);
    g.adicionarEstrada("Cuiaba", "Goiania", 900);
    g.adicionarEstrada("Palmas", "Brasilia", 970); // ninguem chega em Palmas
}

int main(){
    Grafo g;
    int opcao;

    carregarSeed(g);
    cout << g.totalCidades() << " cidades carregadas (seed de apresentacao).\n";

    while (true) {
        cout << "\n=== Rotas entre cidades (Grafo) ===\n"
             << "1. Cadastrar cidade\n"
             << "2. Registrar estrada\n"
             << "3. Exibir lista de adjacencia\n"
             << "4. Verificar se existe rota\n"
             << "5. Menor caminho (Dijkstra)\n"
             << "0. Sair\n"
             << "Opcao: ";
        if (!(cin >> opcao) || opcao == 0) break;

        switch (opcao) {
        case 1: {
            string nome;
            cout << "Nome da cidade: ";
            if (!getline(cin >> ws, nome)) break;
            g.adicionarCidade(nome);
            break;
        }
        case 2: {
            string origem;
            string destino;
            int distancia;

            cout << "Cidade de origem: ";
            if (!getline(cin >> ws, origem)) break;
            cout << "Cidade de destino: ";
            if (!getline(cin >> ws, destino)) break;
            cout << "Distancia (km): ";
            if (!(cin >> distancia)) break;
            g.adicionarEstrada(origem, destino, distancia);
            break;
        }
        case 3:
            g.mostrarGrafo();
            break;
        case 4: {
            string origem;
            string destino;

            cout << "Cidade de origem: ";
            if (!getline(cin >> ws, origem)) break;
            cout << "Cidade de destino: ";
            if (!getline(cin >> ws, destino)) break;
            if (g.existeRota(origem, destino)) {
                cout << "Existe rota entre " << origem << " e " << destino << ".\n";
            } else if (g.buscarCidade(origem) != -1 && g.buscarCidade(destino) != -1) {
                cout << "Nao ha rota disponivel.\n";
            }
            break;
        }
        case 5: {
            string origem;
            string destino;

            cout << "Cidade de origem: ";
            if (!getline(cin >> ws, origem)) break;
            cout << "Cidade de destino: ";
            if (!getline(cin >> ws, destino)) break;
            g.dijkstra(origem, destino);
            break;
        }
        default:
            cout << "Opcao invalida.\n";
            break;
        }
    }

    return 0;
}
