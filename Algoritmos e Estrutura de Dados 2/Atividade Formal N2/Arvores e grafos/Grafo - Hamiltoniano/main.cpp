#include <iostream>
#include <vector>

using namespace std;

class Grafo {
private:
    int vertices;
    vector<vector<int>> adj;

    bool Seguro(int vertice, vector<int>& caminho,
                  int posicao) {

        if (!adj[caminho[posicao - 1]][vertice]) {
            return false;
        }

        for (int i = 0; i < posicao; i++) {
            if (caminho[i] == vertice) {
                return false;
            }
        }

        return true;
    }

    bool encontrarCiclo(vector<int>& caminho, int posicao) {

        if (posicao == vertices) {
            return adj[caminho[posicao - 1]][caminho[0]];
        }

        for (int v = 1; v < vertices; v++) {
            if (Seguro(v, caminho, posicao)) {

                caminho[posicao] = v;

                if (encontrarCiclo(caminho, posicao + 1)) {
                    return true;
                }

                caminho[posicao] = -1;
            }
        }

        return false;
    }

public:
    Grafo(int v) {
        vertices = v;
        adj.resize(v, vector<int>(v, 0));
    }

    void inserirAresta(int u, int v) {
        adj[u][v] = 1;
        adj[v][u] = 1;
    }

    void cicloHamiltoniano() {

        vector<int> caminho(vertices, -1);

        caminho[0] = 0;

        if (!encontrarCiclo(caminho, 1)) {
            cout << "Nao existe ciclo Hamiltoniano.";
            return;
        }

        cout << "Ciclo Hamiltoniano: ";

        for (int v : caminho) {
            cout << v << " -> ";
        }

        cout << caminho[0] << endl;
    }
};

int main() {
    Grafo g(6);

    g.inserirAresta(0, 1);
    g.inserirAresta(1, 2);
    g.inserirAresta(2, 3);
    g.inserirAresta(3, 4);
    g.inserirAresta(4, 0);
    g.inserirAresta(0, 2);
    g.inserirAresta(1, 3);
    g.inserirAresta(4, 5);

    g.cicloHamiltoniano();

    return 0;
}