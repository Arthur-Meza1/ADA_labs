#include <iostream>
#include <vector>
#include <cstdlib>

struct Node {
    int valor;
    Node* siguiente;
};

using LEC = Node*;
using namespace std;


LEC intercala_lecs(LEC a, LEC b) {
    Node cabeza_falsa = {0, nullptr};
    LEC actual = &cabeza_falsa;

    while (a && b) {
        if (a->valor <= b->valor) {
            actual->siguiente = a;
            a = a->siguiente;
        } else {
            actual->siguiente = b;
            b = b->siguiente;
        }
        actual = actual->siguiente;
    }

    actual->siguiente = (a) ? a : b;
    return cabeza_falsa.siguiente;
}


LEC mergesort_recursivo(LEC cabeza) {
    if (!cabeza || !cabeza->siguiente) return cabeza;

    LEC primero = cabeza;
    LEC segundo = cabeza->siguiente;
    while (segundo && segundo->siguiente) {
        primero = primero->siguiente;
        segundo = segundo->siguiente->siguiente;
    }

    LEC mitad = primero->siguiente;
    primero->siguiente = nullptr;

    LEC parte1 = mergesort_recursivo(cabeza);
    LEC parte2 = mergesort_recursivo(mitad);

    return intercala_lecs(parte1, parte2);
}



LEC mergesort_iterativo(LEC cabeza) {
    if (!cabeza || !cabeza->siguiente) return cabeza;

    Node cabeza_falsa = {0, cabeza};
    int tam = 1;

    while (true) {
        LEC actual = cabeza_falsa.siguiente;
        LEC cola_ordenada = &cabeza_falsa;
        bool fusion_realizada = false;

        while (actual) {
            LEC sub1 = actual;
            LEC cola1 = sub1;
            for (int i = 1; i < tam && cola1->siguiente; i++) cola1 = cola1->siguiente;

            LEC sub2 = cola1->siguiente;
            cola1->siguiente = nullptr;

            if (!sub2) {
                cola_ordenada->siguiente = sub1;
                break;
            }

            LEC cola2 = sub2;
            for (int i = 1; i < tam && cola2->siguiente; i++) cola2 = cola2->siguiente;

            actual = cola2->siguiente;
            cola2->siguiente = nullptr;

            LEC fusionada = intercala_lecs(sub1, sub2);
            cola_ordenada->siguiente = fusionada;
            while (cola_ordenada->siguiente)
                cola_ordenada = cola_ordenada->siguiente;

            fusion_realizada = true;
        }

        if (!fusion_realizada) break;
        tam *= 2;
    }

    return cabeza_falsa.siguiente;
}


LEC crear_lista(const vector<int>& datos) {
    LEC cabeza = nullptr, cola = nullptr;
    for (int v : datos) {
        Node* n = (Node*)malloc(sizeof(Node));
        n->valor = v;
        n->siguiente = nullptr;
        if (!cabeza) cabeza = n;
        else cola->siguiente = n;
        cola = n;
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


int main()  {
    LEC lec = crear_lista({10, 7, 4, 1, 8, 5, 2, 9, 6, 3});
    cout << "Lista original: "; imprimir_lista(lec);

    LEC ordenada_rec = mergesort_recursivo(lec);
    cout << "\nmerge recursivo"; imprimir_lista(ordenada_rec);

    liberar_lista(ordenada_rec);

    lec = crear_lista({10, 7, 4, 1, 8, 5, 2, 9, 6, 3});
    LEC ordenada_iter = mergesort_iterativo(lec);
    cout << "\nmerge iterativo "; imprimir_lista(ordenada_iter);

    liberar_lista(ordenada_iter);
    cout << "\n--------------------------------------\n";
    return 0;
}
