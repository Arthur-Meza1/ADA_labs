#include <iostream>

using namespace std;

void insertionRec(int arr[], int n) {
    if (n <= 1) {
        return;
    }
    insertionRec(arr, n - 1);
    
    int last = arr[n - 1];
    int j = n - 2;

    while (j >= 0 && arr[j] > last) {
        arr[j + 1] = arr[j];
        j--;
    } 
    arr[j + 1] = last;
}

int main() {
    int arr[] = {12, 11, 13, 5, 6,100,400,20,50,30};
    int n = sizeof(arr) / sizeof(arr[0]);
    
    insertionRec(arr, n);
    
    cout << "Arreglo ordenado: ";
    for (int i = 0; i < n; i++) {
        cout << arr[i] << " ";
    }
    cout << endl;
    
    return 0;
}