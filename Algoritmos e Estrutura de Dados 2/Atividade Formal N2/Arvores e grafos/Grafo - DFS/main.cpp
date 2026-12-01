#include <iostream>
#include <vector>

using namespace std;

class Grafo {
private:
    int vertices;
    vector<vector<int>> adj;

    void DFS(int atual, vector<bool>& visitado) {
        visitado[atual] = true;

        for (int vizinho : adj[atual]) {
            if (!visitado[vizinho]) {
                DFS(vizinho, visitado);
            }
        }
    }

public:
    Grafo(int v) {
        vertices = v;
        adj.resize(v);
    }

    void adicionarAresta(int origem, int destino) {
        adj[origem].push_back(destino);
        adj[destino].push_back(origem);
    }

    bool ehConexo() {
        vector<bool> visitado(vertices, false);

        DFS(0, visitado);

        for (bool v : visitado) {
            if (!v) {
                return false;
            }
        }

        return true;
    }
};

int main() {
    Grafo g(5);

    g.adicionarAresta(0, 1);
    g.adicionarAresta(1, 2);
    g.adicionarAresta(3, 4);

    if (g.ehConexo()) {
        cout << "O grafo e conexo!";
    } else {
        cout << "O grafo e desconexo!";
    }

    return 0;
}