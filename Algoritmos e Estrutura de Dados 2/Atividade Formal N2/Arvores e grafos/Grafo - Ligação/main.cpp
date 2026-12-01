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

    bool ehConexo() {
        vector<bool> visitado(vertices, false);

        DFS(0, visitado);

        for (bool v : visitado) {
            if (!v) return false;
        }

        return true;
    }

    void removerAresta(int u, int v) {
        for (int i = 0; i < adj[u].size(); i++) {
            if (adj[u][i] == v) {
                adj[u].erase(adj[u].begin() + i);
                break;
            }
        }

        for (int i = 0; i < adj[v].size(); i++) {
            if (adj[v][i] == u) {
                adj[v].erase(adj[v].begin() + i);
                break;
            }
        }
    }

    void adicionarAresta(int u, int v) {
        adj[u].push_back(v);
        adj[v].push_back(u);
    }

public:
    Grafo(int v) {
        vertices = v;
        adj.resize(v);
    }

    void inserirAresta(int u, int v) {
        adicionarAresta(u, v);
    }

    void encontrarPontes() {
        if (!ehConexo()) {
            cout << "O grafo original precisa ser conexo.\n";
            return;
        }

        for (int u = 0; u < vertices; u++) {
            vector<int> vizinhos = adj[u];

            for (int v : vizinhos) {
                if (u < v) {
                    removerAresta(u, v);

                    if (!ehConexo()) {
                        cout << "Ponte encontrada: "
                             << u << " - " << v << endl;
                    }

                    adicionarAresta(u, v);
                }
            }
        }
    }
};

int main() {
    Grafo g(5);

    g.inserirAresta(0, 1);
    g.inserirAresta(1, 2);
    g.inserirAresta(2, 0);
    g.inserirAresta(2, 3);
    g.inserirAresta(3, 4);

    g.encontrarPontes();

    return 0;
}
