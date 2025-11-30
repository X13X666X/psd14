#include <iostream>
#include <fstream>
#include <string>

using namespace std;

int** createMatrix(int n) {
    int** a = new int* [n];
    for (int i = 0; i < n; i++) {
        a[i] = new int[n];
        for (int j = 0; j < n; j++)
            a[i][j] = 0;
    }
    return a;
}

int** loadGraph(const string& filename, int& n, int& m) {
    ifstream fin(filename);
    if (!fin.is_open()) {
        cout << "Error: cannot open file " << filename << "\n";
        return nullptr;
    }

    fin >> n >> m;

    int** g = createMatrix(n);

    int v, u;
    for (int i = 0; i < m; i++) {
        fin >> v >> u;
        g[v - 1][u - 1] = 1;
    }

    return g;
}

bool checkAntisymmetric(int** g, int n) {
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            if (i != j && g[i][j] == 1 && g[j][i] == 1)
                return false;
        }
    }
    return true;
}

bool checkTransitive(int** g, int n) {
    for (int a = 0; a < n; a++) {
        for (int b = 0; b < n; b++) {
            if (g[a][b] == 1) {
                for (int c = 0; c < n; c++) {
                    if (g[b][c] == 1 && g[a][c] == 0)
                        return false;
                }
            }
        }
    }
    return true;
}

void freeMatrix(int** g, int n) {
    for (int i = 0; i < n; i++) delete[] g[i];
    delete[] g;
}

int main() {

    string files[4] = { "1.txt", "2.txt", "3.txt", "4.txt" };

    for (int k = 0; k < 4; k++) {

        string filename = files[k];
        int n, m;

        int** g = loadGraph(filename, n, m);
        if (!g) {
            cout << "Skipping file: " << filename << "\n";
            continue;
        }

        bool antisym = checkAntisymmetric(g, n);
        bool trans = checkTransitive(g, n);

        cout << "FILE: " << filename << "\n";
        cout << "Antisymmetric: " << (antisym ? "YES" : "NO") << "\n";
        cout << "Transitive:    " << (trans ? "YES" : "NO") << "\n";
        cout << "-----------------------------\n\n";

        freeMatrix(g, n);
    }

    return 0;
}
