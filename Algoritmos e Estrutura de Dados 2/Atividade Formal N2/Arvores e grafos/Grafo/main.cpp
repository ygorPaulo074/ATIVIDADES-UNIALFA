#include <iostream>
#include <vector>

using namespace std;

class Grafo {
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

        void mostrarGrafo(){
            for(int i=0; i<adj.size();i++){
                cout << "Vertice " << i << ": ";
                for(auto vizinho : adj[i]){
                    cout<< "(" << vizinho.first << ", " << vizinho.second << ") ";
                }

                cout << endl;
            }
        }
};

int main(){
    Grafo g(5);

    g.adicionarAresta(0,1,10);
    g.adicionarAresta(0,2,7);
    g.adicionarAresta(1,3,2);
    g.adicionarAresta(2,3,13);
    g.adicionarAresta(3,4,1);

    g.mostrarGrafo();
}