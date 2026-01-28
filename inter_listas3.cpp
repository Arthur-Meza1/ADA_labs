#include <iostream>
#include <vector>
#include <cstdlib>

struct Node {
    int valor;
    Node* siguiente;
};

using LEC = Node*; // lista encadena completa 
using namespace std;


// intercalar 2 listas con reutilizacion de nodos 
LEC intercala_lecs(LEC lec1, LEC lec2) {
    if (!lec1) return lec2;
    if (!lec2) return lec1;

    LEC cabeza = nullptr;
    if (lec1->valor <= lec2->valor) {
        cabeza = lec1;
        lec1 = lec1->siguiente;
    } else {
        cabeza = lec2;
        lec2 = lec2->siguiente;
    }

    LEC actual = cabeza;
    while (lec1 && lec2) {
        if (lec1->valor <= lec2->valor) {
            actual->siguiente = lec1;
            lec1 = lec1->siguiente;
        } else {
            actual->siguiente = lec2;
            lec2 = lec2->siguiente;
        }
        actual = actual->siguiente;
    }

    actual->siguiente = (lec1) ? lec1 : lec2;
    return cabeza;
}

LEC crear_lista(const vector<int>& datos) {
    LEC cabeza = nullptr, cola = nullptr;
    for (int val : datos) {
        Node* nuevo = (Node*)malloc(sizeof(Node));
        nuevo->valor = val;
        nuevo->siguiente = nullptr;
        if (!cabeza) cabeza = nuevo;
        else cola->siguiente = nuevo;
        cola = nuevo;
    }
    return cabeza;
}

void imprimir_lista(LEC cabeza) {
    cout << "[";
    for (Node* p = cabeza; p; p = p->siguiente) {
        cout << p->valor;
        if (p->siguiente) cout << ", ";
    }
    cout << "]";
}

void liberar_lista(LEC cabeza) {
    while (cabeza) {
        Node* tmp = cabeza;
        cabeza = cabeza->siguiente;
        free(tmp);
    }
}

int main() {
    LEC lec1 = crear_lista({1, 3, 5, 7, 9});
    LEC lec2 = crear_lista({2, 4, 6, 8});

    cout << "Lista 1: "; imprimir_lista(lec1);
    cout << "\nLista 2: "; imprimir_lista(lec2);

    LEC resultado = intercala_lecs(lec1, lec2);

    cout << "\n\nIntercalada: ";
    imprimir_lista(resultado);

    liberar_lista(resultado);
    return 0;
}
