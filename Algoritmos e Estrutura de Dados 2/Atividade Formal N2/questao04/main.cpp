#include <iostream>
#include <vector>
#include <queue>
#include <algorithm>
#include <string>

using namespace std;

class Grafo {
    // Cada local do campus e um vertice do grafo.
    // Cada passagem e uma aresta bidirecional e ponderada (distancia em metros).
    private:
        vector<string> locais;                 // nome de cada vertice (indice = id do local)
        vector<vector<pair<int,int>>> adj;     // lista de adjacencia: {destino, distancia}

        void dfs(int atual, vector<bool>& visitado){
            // Marca o local atual e visita recursivamente todos os vizinhos nao visitados
            visitado[atual] = true;

            for(auto vizinho : adj[atual]){
                if (!visitado[vizinho.first]){
                    dfs(vizinho.first, visitado);
                }
            }
        }

    public:
        int buscarLocal(string nome){
            // Devolve o indice do local, ou -1 se ele nao estiver cadastrado
            for(int i = 0; i < (int)locais.size(); i++){
                if (locais[i] == nome){
                    return i;
                }
            }
            return -1;
        }

        int totalLocais(){
            return locais.size();
        }

        void adicionarLocal(string nome){
            // Rejeita duplicidade
            if (buscarLocal(nome) != -1){
                cout << "Local " << nome << " ja esta cadastrado." << endl;
                return;
            }

            locais.push_back(nome);
            adj.push_back({}); // nova lista de adjacencia vazia para o novo vertice
        }

        void adicionarPassagem(string origem, string destino, int distancia){
            int i = buscarLocal(origem);
            int j = buscarLocal(destino);

            if (i == -1 || j == -1){
                cout << "Local nao cadastrado." << endl;
                return;
            }

            if (i == j){
                cout << "Um local nao pode ter passagem para ele mesmo." << endl;
                return;
            }

            // A distancia deve ser positiva
            if (distancia <= 0){
                cout << "A distancia deve ser um valor positivo." << endl;
                return;
            }

            // Rejeita passagem repetida
            for(auto vizinho : adj[i]){
                if (vizinho.first == j){
                    cout << "Ja existe passagem entre " << origem << " e " << destino << "." << endl;
                    return;
                }
            }

            // Passagem bidirecional: insere nas duas listas
            adj[i].push_back({j, distancia});
            adj[j].push_back({i, distancia});
        }

        void mostrarGrafo(){
            for(int i = 0; i < (int)adj.size(); i++){
                cout << locais[i] << ": ";

                if (adj[i].empty()){
                    cout << "(sem passagens)";
                }

                for(auto vizinho : adj[i]){
                    cout << "-- " << locais[vizinho.first] << " (" << vizinho.second << " m) ";
                }

                cout << endl;
            }
        }

        void verificarConexao(){
            if (locais.empty()){
                cout << "Nenhum local cadastrado." << endl;
                return;
            }

            // DFS a partir do primeiro local: tudo que nao for visitado esta desconectado
            vector<bool> visitado(adj.size(), false);
            dfs(0, visitado);

            vector<string> desconectados;
            for(int i = 0; i < (int)locais.size(); i++){
                if (!visitado[i]){
                    desconectados.push_back(locais[i]);
                }
            }

            if (desconectados.empty()){
                cout << "Todos os locais do campus estao conectados." << endl;
                return;
            }

            cout << "O campus NAO esta totalmente conectado." << endl;
            cout << "Locais sem conexao com " << locais[0] << ": ";
            for(int k = 0; k < (int)desconectados.size(); k++){
                cout << desconectados[k];

                if (k < (int)desconectados.size() - 1){
                    cout << ", ";
                }
            }
            cout << endl;
        }

        void mostrarAlcancaveis(string origem){
            int i = buscarLocal(origem);

            if (i == -1){
                cout << "Local nao cadastrado." << endl;
                return;
            }

            vector<bool> visitado(adj.size(), false);
            dfs(i, visitado);

            cout << "Locais alcancaveis a partir de " << origem << ":" << endl;

            bool algum = false;
            for(int k = 0; k < (int)locais.size(); k++){
                // O proprio local de partida nao entra na lista
                if (visitado[k] && k != i){
                    cout << "- " << locais[k] << endl;
                    algum = true;
                }
            }

            if (!algum){
                cout << "Nenhum (o local nao possui passagens)." << endl;
            }
        }

        void menorCaminho(string origem, string destino){
            int i = buscarLocal(origem);
            int j = buscarLocal(destino);

            if (i == -1 || j == -1){
                cout << "Local nao cadastrado." << endl;
                return;
            }

            // BFS: como toda passagem tem o mesmo custo, o primeiro caminho
            // que chega ao destino e o de menor quantidade de passagens
            vector<bool> visitado(adj.size(), false);
            vector<int> anterior(adj.size(), -1);
            queue<int> fila;

            visitado[i] = true;
            fila.push(i);

            while (!fila.empty()){
                int atual = fila.front();
                fila.pop();

                if (atual == j){
                    break;
                }

                for(auto vizinho : adj[atual]){
                    if (!visitado[vizinho.first]){
                        visitado[vizinho.first] = true;
                        anterior[vizinho.first] = atual;
                        fila.push(vizinho.first);
                    }
                }
            }

            // Destino nunca foi alcancado
            if (!visitado[j]){
                cout << "Nao ha caminho entre " << origem << " e " << destino << "." << endl;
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
            for (int k = 0; k < (int)caminho.size(); k++){
                cout << locais[caminho[k]];

                if (k < (int)caminho.size() - 1){
                    cout << " -> ";
                }
            }
            cout << "\nPassagens percorridas: " << caminho.size() - 1 << endl;
        }
};

void carregarSeed(Grafo& g){
    // Locais e passagens pre-cadastrados para a apresentacao
    string locais[] = {
        "Estacionamento", "Secretaria", "Bloco A", "Bloco B", "Biblioteca",
        "Restaurante Universitario", "Laboratorio", "Ginasio",
        "Anexo em Obras" // sem nenhuma passagem: fica isolado do campus
    };

    for (string local : locais){
        g.adicionarLocal(local);
    }

    struct Passagem { string a; string b; int metros; };
    Passagem passagens[] = {
        {"Estacionamento", "Secretaria", 120},
        {"Estacionamento", "Bloco A", 200},
        {"Secretaria", "Bloco A", 80},
        {"Bloco A", "Bloco B", 90},
        {"Bloco A", "Biblioteca", 150},
        {"Bloco B", "Biblioteca", 130},
        {"Bloco B", "Laboratorio", 70},
        {"Biblioteca", "Restaurante Universitario", 110},
        {"Restaurante Universitario", "Laboratorio", 180},
        {"Restaurante Universitario", "Ginasio", 250}
    };

    for (Passagem p : passagens){
        g.adicionarPassagem(p.a, p.b, p.metros);
    }
}

int main(){
    Grafo g;
    int opcao;

    carregarSeed(g);
    cout << g.totalLocais() << " locais carregados (seed de apresentacao).\n";

    while (true) {
        cout << "\n=== Navegacao no campus (Grafo) ===\n"
             << "1. Cadastrar local\n"
             << "2. Registrar passagem\n"
             << "3. Exibir lista de adjacencia\n"
             << "4. Verificar se o campus esta conectado (DFS)\n"
             << "5. Locais alcancaveis a partir de um local\n"
             << "6. Menor quantidade de passagens (BFS)\n"
             << "0. Sair\n"
             << "Opcao: ";
        if (!(cin >> opcao) || opcao == 0) break;

        switch (opcao) {
        case 1: {
            string nome;
            cout << "Nome do local: ";
            if (!getline(cin >> ws, nome)) break;
            g.adicionarLocal(nome);
            break;
        }
        case 2: {
            string origem;
            string destino;
            int distancia;

            cout << "Primeiro local: ";
            if (!getline(cin >> ws, origem)) break;
            cout << "Segundo local: ";
            if (!getline(cin >> ws, destino)) break;
            cout << "Distancia (m): ";
            if (!(cin >> distancia)) break;
            g.adicionarPassagem(origem, destino, distancia);
            break;
        }
        case 3:
            g.mostrarGrafo();
            break;
        case 4:
            g.verificarConexao();
            break;
        case 5: {
            string origem;
            cout << "Local de partida: ";
            if (!getline(cin >> ws, origem)) break;
            g.mostrarAlcancaveis(origem);
            break;
        }
        case 6: {
            string origem;
            string destino;

            cout << "Local de origem: ";
            if (!getline(cin >> ws, origem)) break;
            cout << "Local de destino: ";
            if (!getline(cin >> ws, destino)) break;
            g.menorCaminho(origem, destino);
            break;
        }
        default:
            cout << "Opcao invalida.\n";
            break;
        }
    }

    return 0;
}
