/*
 * sorts.h
 *
 * Created on: 20/09/2026
 * Author: Julio Cesar Hdez.
 */

#ifndef SORTS_H_
#define SORTS_H_

#include <vector>
#include "jugador.h"

using namespace std;

template <class T>
class Sorts {
private:
    void copyArray(vector<T>&, vector<T>&, int, int);
    void mergeArray(vector<T>&, vector<T>&, int, int, int, int);
    void mergeSplit(vector<T>&, vector<T>&, int, int, int);
    int comparar(T, T, int);

public:
    vector<T> mergeSort(const vector<T>&, int);
};

// Compara dos jugadores según el criterio indicado.
// Regresa -1 si el primero es menor, 1 si es mayor y 0 si son iguales.
// Mejor caso: O(1), difieren en la primera comparación.
// Caso promedio: O(1).
// Peor caso: O(1), son iguales y se hacen ambas comparaciones.
template <class T>
int Sorts<T>::comparar(T jugador1, T jugador2, int criterio) { // O(1)

    switch (criterio) { // O(1)
        case 1:
            if (jugador1.getNombre() < jugador2.getNombre()) return -1; // O(1)
            if (jugador1.getNombre() > jugador2.getNombre()) return 1; // O(1)
            break; // O(1)

        case 2:
            if (jugador1.getEquipo() < jugador2.getEquipo()) return -1; // O(1)
            if (jugador1.getEquipo() > jugador2.getEquipo()) return 1; // O(1)
            break; // O(1)

        case 3:
            if (jugador1.getPosicion() < jugador2.getPosicion()) return -1; // O(1)
            if (jugador1.getPosicion() > jugador2.getPosicion()) return 1; // O(1)
            break; // O(1)

        case 4:
            if (jugador1.getEdad() < jugador2.getEdad()) return -1; // O(1)
            if (jugador1.getEdad() > jugador2.getEdad()) return 1; // O(1)
            break; // O(1)

        case 5:
            if (jugador1.getAltura() < jugador2.getAltura()) return -1; // O(1)
            if (jugador1.getAltura() > jugador2.getAltura()) return 1; // O(1)
            break; // O(1)

        case 6:
            if (jugador1.getPuntos() < jugador2.getPuntos()) return -1; // O(1)
            if (jugador1.getPuntos() > jugador2.getPuntos()) return 1; // O(1)
            break; // O(1)

        case 7:
            if (jugador1.getRebotes() < jugador2.getRebotes()) return -1; // O(1)
            if (jugador1.getRebotes() > jugador2.getRebotes()) return 1; // O(1)
            break; // O(1)

        case 8:
            if (jugador1.getAsistencias() < jugador2.getAsistencias()) return -1; // O(1)
            if (jugador1.getAsistencias() > jugador2.getAsistencias()) return 1; // O(1)
            break; // O(1)
    }

    return 0; // O(1)
}

// Copia los elementos del arreglo auxiliar B al arreglo A en el rango [low, high].
// Mejor caso: O(n).
// Caso promedio: O(n).
// Peor caso: O(n).
template <class T>
void Sorts<T>::copyArray(vector<T>& A, vector<T>& B,
                         int low, int high) { // O(n)

    for (int i = low; i <= high; i++) { // O(n)
        A[i] = B[i]; // O(1)
    }
}

// Mezcla dos mitades ya ordenadas de A ([low, mid] y [mid + 1, high])
// en el arreglo auxiliar B, y luego copia el resultado de vuelta a A.
// Mejor caso: O(n).
// Caso promedio: O(n).
// Peor caso: O(n).
template <class T>
void Sorts<T>::mergeArray(vector<T>& A, vector<T>& B,
                          int low, int mid, int high,
                          int criterio) { // O(n)

    int i_izquierda = low; // O(1)
    int i_derecha = mid + 1; // O(1)
    int i_ordenando = low; // O(1)

    // Compara los elementos actuales de ambas mitades y coloca el menor en B.
    while (i_izquierda <= mid && i_derecha <= high) { // O(n)

        if (comparar(A[i_izquierda], A[i_derecha], criterio) <= 0) { // O(1)
            B[i_ordenando] = A[i_izquierda]; // O(1)
            i_izquierda++; // O(1)
        } else {
            B[i_ordenando] = A[i_derecha]; // O(1)
            i_derecha++; // O(1)
        }

        i_ordenando++; // O(1)
    }

    // Copia los elementos que sobraron de la mitad izquierda.
    while (i_izquierda <= mid) { // O(n)
        B[i_ordenando] = A[i_izquierda]; // O(1)
        i_izquierda++; // O(1)
        i_ordenando++; // O(1)
    }

    // Copia los elementos que sobraron de la mitad derecha.
    while (i_derecha <= high) { // O(n)
        B[i_ordenando] = A[i_derecha]; // O(1)
        i_derecha++; // O(1)
        i_ordenando++; // O(1)
    }

    // Regresa el segmento ya ordenado al arreglo original.
    copyArray(A, B, low, high); // O(n)
}

// Divide el arreglo recursivamente por la mitad hasta llegar a un solo elemento,
// y después mezcla las mitades ordenadas.
// Mejor caso: O(n log n).
// Caso promedio: O(n log n).
// Peor caso: O(n log n).
template <class T>
void Sorts<T>::mergeSplit(vector<T>& A, vector<T>& B,
                          int low, int high, int criterio) { // O(n log n)

    if (low < high) { // O(1)

        int mitad = (low + high) / 2; // O(1)

        // Ordena la mitad izquierda.
        mergeSplit(A, B, low, mitad, criterio); // O(n log n)

        // Ordena la mitad derecha.
        mergeSplit(A, B, mitad + 1, high, criterio); // O(n log n)

        // Mezcla ambas mitades ya ordenadas.
        mergeArray(A, B, low, mitad, high, criterio); // O(n)
    }
}

// Ordena una copia del vector recibido con Merge Sort según el criterio indicado
// y la regresa, sin modificar el vector original.
// Mejor caso: O(n log n).
// Caso promedio: O(n log n).
// Peor caso: O(n log n).
// Espacio auxiliar: O(n).
template <class T>
vector<T> Sorts<T>::mergeSort(const vector<T>& source,
                              int criterio) { // O(n log n)

    // Copia del vector original para no modificarlo.
    vector<T> v(source); // O(n)

    // Vector auxiliar que usa la mezcla.
    vector<T> tmp(v.size()); // O(n)

    if (!v.empty()) { // O(1)

        mergeSplit(v, tmp, 0, v.size() - 1, criterio); // O(n log n)
    }

    return v; // O(1)
}

#endif /* SORTS_H_ */
