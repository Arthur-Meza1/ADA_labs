#include <iostream>
#include <chrono>
using namespace std;

long long comparaciones = 0;

void insertionsort(int n, int v[]) {
    for (int j = 1; j < n; ++j) {
        int x = v[j];
        int i;
        for (i = j - 1; i >= 0; --i) {
            comparaciones++; 
            if (v[i] > x) {
                v[i + 1] = v[i]; 
            } else {
                break; 
            }
        }
        v[i + 1] = x;
    }
}

int main() {
    int v[] = {37, 23, 0, 17, 12, 72, 31, 46, 100, 88, 54};
    int n = sizeof(v) / sizeof(v[0]);

    auto start = chrono::high_resolution_clock::now();

    insertionsort(n, v);

    auto end = chrono::high_resolution_clock::now();

    chrono::duration<double, micro> duration = end - start; 

    cout << "Vector Ordenado: ";
    for (int i = 0; i < n; ++i) {
        cout << v[i] << " ";
    }
    cout << endl;

    cout << "\n---------------------------------------------------" << endl;
    cout << "Tiempo de ejecución: " << duration.count() << " microsegundos" << endl;
    cout << "Número de comparaciones: " << comparaciones << endl;
    cout << "---------------------------------------------------" << endl;

    return 0;
}