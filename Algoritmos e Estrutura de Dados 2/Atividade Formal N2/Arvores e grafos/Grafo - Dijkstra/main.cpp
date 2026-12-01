#include <iostream>
#include <vector>
#include <queue>
#include <limits>
#include <algorithm>

using namespace std;

class Grafo{
    private:
        vector<vector<pair<int,int>>> adj;
    public:
        Grafo(int vertices){
            adj.resize(vertices);
        }

        void adicionarAresta(int origem, int destino, int peso){
            adj[origem].push_back({destino, peso});
            adj[destino].push_back({origem, peso});
        }

        void dijkstra(int origem){
            int n = adj.size();

            const int INF = numeric_limits<int>::max();

            vector<int> distancia(n, INF);
            vector<int> anterior(n, -1);

            priority_queue<
            pair<int, int>,
            vector<pair<int,int>>, 
            greater<pair<int,int>>
            > fila;

            distancia[origem] = 0;
            fila.push({0, origem});

            while (!fila.empty()){
                int distanciaAtual = fila.top().first;
                int atual = fila.top().second;

                fila.pop();

                if (distanciaAtual != distancia[atual]){
                    continue;
                }

                for (auto vizinho : adj[atual]){
                    int destino = vizinho.first;
                    int peso = vizinho.second;

                    int novaDistancia = distanciaAtual + peso;

                    if(novaDistancia < distancia[destino]){
                        distancia[destino] = novaDistancia;
                        anterior[destino] = atual;

                        fila.push({novaDistancia, destino});
                    }
                }
            }
            for (int i=0; i < n; i++){
                cout << "\n Vertice " << i << ": ";

                if (distancia[i] == INF){
                    cout << "Inalcancavel\n";
                    continue;
                }

                cout << "Distancia = " << distancia[i];

                vector<int> caminho;

                int atual = i;
                while(atual != -1) {
                    caminho.push_back(atual);
                    atual = anterior[atual];
                }

                reverse(caminho.begin(), caminho.end());

                cout << "\n Caminho: ";

                for(int j=0; j < caminho.size(); j++){
                    cout << caminho[j];

                    if (j < caminho.size() - 1){
                        cout << " -> ";
                    }
                }
                cout << endl;
            }   
        }
};

int main(){
    Grafo g(5);

    g.adicionarAresta(0,1,4);
    g.adicionarAresta(0,2,2);
    g.adicionarAresta(1,2,1);
    g.adicionarAresta(2,3,4);
    g.adicionarAresta(2,4,5);
    g.adicionarAresta(3,4,10);

    g.dijkstra(0);
}