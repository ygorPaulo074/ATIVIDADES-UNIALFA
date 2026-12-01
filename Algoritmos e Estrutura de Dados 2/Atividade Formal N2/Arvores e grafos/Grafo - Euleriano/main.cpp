#include <iostream>
#include <vector>

using namespace std;

class Grafo {
private:
    int vertices;
    vector<vector<int>> adj;

    void DFS(int atual, vector<bool>& visitados){
        visitados[atual] = true;

        for( int vizinho : adj[atual]){
            if(!visitados[vizinho]){
                DFS(vizinho, visitados);
            }
        }
    }

    bool Conexo(){
        vector<bool> visitados(vertices, false);

        int inicio = -1;

        for (int i = 0; i < vertices; i++){
            if (!adj[i].empty()){
                inicio = i;
                break;;
            }
        }

        if (inicio == -1){
            return true;
        }

        DFS(inicio, visitados);

        for (int i = 0; i < vertices; i++){
            if(!adj[i].empty() && !visitados[i]){
                return false;
            }
        }

        return true;
    }

public:
    Grafo(int v){
        vertices = v;
        adj.resize(v);
    }

    void inserirAresta(int u, int v){
        adj[u].push_back(v);
        adj[v].push_back(u);
    }

    bool possuiCicloEuleriano(){
        if (!Conexo()){
            return false;
        }

        for (int i = 0; i < vertices; i++){
            if(adj[i].size() % 2 != 0){
                return false;
            }
        }

        return true;
    }
};

int main(){
    Grafo g(5);

    g.inserirAresta(0,1);
    g.inserirAresta(1,2);
    g.inserirAresta(2,3);
    g.inserirAresta(2,0);
    g.inserirAresta(3,4);

    if(g.possuiCicloEuleriano()){
        cout << "Tem ciclo! :)";
    }else{
        cout << "Grafo ruim >:(";
    }
}