#include <iostream>
#include <vector>
#include <cstdlib>

struct Node {
    int valor;
    Node* siguiente;
};

using LEC = Node*;
using namespace std;

// union reutilizando, eliminando duplpicados 
LEC union_lecs(LEC lec1, LEC lec2) {
    if (!lec1) return lec2;
    if (!lec2) return lec1;

    Node cabeza_falsa = {0, nullptr};
    LEC actual = &cabeza_falsa;

    while (lec1 && lec2) {
        if (lec1->valor < lec2->valor) {
            actual->siguiente = lec1;
            lec1 = lec1->siguiente;
        } else if (lec2->valor < lec1->valor) {
            actual->siguiente = lec2;
            lec2 = lec2->siguiente;
        } else { // duplicado
            actual->siguiente = lec1;
            lec1 = lec1->siguiente;
            Node* tmp = lec2;
            lec2 = lec2->siguiente;
            free(tmp);
        }
        actual = actual->siguiente;
    }

    actual->siguiente = (lec1) ? lec1 : lec2;
    return cabeza_falsa.siguiente;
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
    LEC lec1 = crear_lista({1, 5, 10, 20});
    LEC lec2 = crear_lista({5, 15, 20, 25});

 cout << "Lista A: "; imprimir_lista(lec1);
 cout << "\nLista B: "; imprimir_lista(lec2);

    LEC resultado = union_lecs(lec1, lec2);

 cout << "\n\nUnion: ";
    imprimir_lista(resultado);

    liberar_lista(resultado);
    return 0;
}
