/*
 * funciones.h
 *
 *  Created on: 01/09/2026
 *      Author: Alfonso Carranza Bassoco
 */

#ifndef SORTS_H_
#define SORTS_H_

#include <vector>

using namespace std;

template <class T>
class Sorts {
public:
    void ordenaSeleccion(vector<T>& v);
    void ordenaBurbuja(vector<T>& v);
    void ordenaMerge(vector<T>& v);

    int busqSecuencial(vector<T>& v, T valor);
    int busqBinaria(vector<T>& v, T valor);

private:
    
};

template <class T>
void Sorts<T>::ordenaSeleccion(vector<T>& v) {
    // implementar
}

template <class T>
void Sorts<T>::ordenaBurbuja(vector<T>& v) {
    // implementar
}

template <class T>
void Sorts<T>::ordenaMerge(vector<T>& v) {
    // implementar
}

template <class T>
int Sorts<T>::busqSecuencial(vector<T>& v, T valor) {
    // implementar
    return -1;
}

template <class T>
int Sorts<T>::busqBinaria(vector<T>& v, T valor) {
    // implementar
    return -1;
}

#endif
