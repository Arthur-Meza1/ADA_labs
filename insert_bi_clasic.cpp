#include <iostream>
#include <vector>
#include <chrono>
#include <algorithm>
#include <iomanip>
#include <random>
#include <cmath> 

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


void runBinaryInsertionSort(const vector<int>& original_v) {
    vector<int> v = original_v;
    comparaciones = 0;

    auto start = chrono::high_resolution_clock::now();
    insertBinary(v);
    auto end = chrono::high_resolution_clock::now();
    chrono::duration<double, milli> duration = end - start;

    cout << "BINARY INSERTION SORT" << endl;
    cout << "Tiempo de Ejecucion: " << fixed << setprecision(3) << duration.count() << " milisegundos" << endl;
    cout << "Numero de COMPARACIONES: " << comparaciones << " (O(n log n))" << endl;
}

void runClassicInsertionSort(const vector<int>& original_v) {
    int n = original_v.size();
    int* v = new int[n];
    copy(original_v.begin(), original_v.end(), v);
    
    comparaciones = 0;

    auto start = chrono::high_resolution_clock::now();
    insertionsort(n, v);
    auto end = chrono::high_resolution_clock::now();
    chrono::duration<double, milli> duration = end - start;

    cout << "Algoritmo: CLASSIC INSERTION SORT" << endl;
    cout << "Tiempo de Ejecucion: " << fixed << setprecision(3) << duration.count() << " milisegundos" << endl;
    cout << "Numero de COMPARACIONES: " << comparaciones << " (O(n^2))" << endl;

    delete[] v;
}

int main() {
    random_device rd; //entropia 
    mt19937 gen(rd()); //aleatorios 
    uniform_int_distribution<> distrib(1, N_GRANDE * 10); //distribucion 1 a Numero grande 
    
    vector<int> v_original(N_GRANDE);
    for (int& val : v_original) {
        val = distrib(gen);
    }
    
    cout << "---------------------------------------------------" << endl;

    runBinaryInsertionSort(v_original);

    cout << "---------------------------------------------------" << endl;

    runClassicInsertionSort(v_original);

    cout << "---------------------------------------------------" << endl;
    
    return 0;
}