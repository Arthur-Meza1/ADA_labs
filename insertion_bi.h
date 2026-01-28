#include <iostream>
#include <vector>
#include <chrono>
#include <algorithm>
#include <iomanip>
#include <random>

using namespace std;

const int N_GRANDE = 100000; 
long long comparaciones = 0;

int binary(const vector<int>& v, int item, int low, int high) {
    while (low <= high) {
        int mid = low + (high - low) / 2;
        comparaciones++; 
        
        if (v[mid] < item) {
            low = mid + 1;
        } else {
            high = mid - 1;
        }
    }
    return low;
}

void insertBinary(vector<int>& v) {
    int n = v.size();
    for (int i = 1; i < n; i++) {
        int key = v[i];
        
        int pos = binary(v, key, 0, i - 1);

        int j = i - 1;
        while (j >= pos) {
            v[j + 1] = v[j];
            j--;
        }
        
        v[pos] = key;
    }
}

void runBinaryInsertionSort(const vector<int>& original_v) {
    vector<int> v = original_v;
    comparaciones = 0;

    auto start = chrono::high_resolution_clock::now();
    insertBinary(v);
    auto end = chrono::high_resolution_clock::now();
    chrono::duration<double, milli> duration = end - start;

    cout << "Algoritmo: BINARY INSERTION SORT" << endl;
    cout << "Tiempo de Ejecución: " << fixed << setprecision(3) << duration.count() << " milisegundos" << endl;
    cout << "Número de COMPARACIONES: " << comparaciones << " (O(n log n))" << endl;
}