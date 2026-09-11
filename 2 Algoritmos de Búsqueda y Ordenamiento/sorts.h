/*
 * sorts.h
 *
 *  Created on: 10/09/2026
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
    void mergeSplit(vector<T>& v, vector<T>& temp, int low, int high);
    void mergeArray(vector<T>& v, vector<T>& temp, int low, int mid, int high);
    void swap(vector<T>& v, int i, int j);
};

template <class T>
void Sorts<T>::swap(vector<T>& v, int i, int j) {
    T aux = v[i];
    v[i] = v[j];
    v[j] = aux;
}

template <class T>
void Sorts<T>::ordenaSeleccion(vector<T>& v) {
    int n = v.size();
    for (int i = 0; i < n - 1; i++) {
        int pos = i;
        for (int j = i + 1; j < n; j++) {
            if (v[j] < v[pos]) {
                pos = j;
            }
        }

        if (pos != i) {
            swap(v, i, pos);
        }
    }
}

template <class T>
void Sorts<T>::ordenaBurbuja(vector<T>& v) {
    int n = v.size();
    for (int i = n - 1; i > 0; i--) {
        for (int j = 0; j < i; j++) {
            if (v[j] > v[j + 1]) {
                swap(v, j, j + 1);
            }
        }
    }
}

template <class T>
void Sorts<T>::mergeArray(vector<T>& v, vector<T>& temp, int low, int mid, int high) {
    int i = low;
    int j = mid + 1;
    
    int k = low;

    while (i <= mid && j <= high) {
        if (v[i] <= v[j]) {
            temp[k] = v[i];
            i++;
        } else {
            temp[k] = v[j];
            j++;
        }
        k++;
    }

    while (i <= mid) {
        temp[k] = v[i];
        i++;
        k++;
    }

    while (j <= high) {
        temp[k] = v[j];
        j++;
        k++;
    }

    for (int p = low; p <= high; p++) {
        v[p] = temp[p];
    }
}

template <class T>
void Sorts<T>::mergeSplit(vector<T>& v, vector<T>& temp, int low, int high) {
    if (low >= high) {
        return;
    }
    int mid = low + (high - low) / 2;
    mergeSplit(v, temp, low, mid);
    mergeSplit(v, temp, mid + 1, high);
    mergeArray(v, temp, low, mid, high);
}

template <class T>
void Sorts<T>::ordenaMerge(vector<T>& v) {
    if (v.empty()) {
        return;
    }
    vector<T> temp(v.size());
    mergeSplit(v, temp, 0, v.size() - 1);
}


template <class T>
int Sorts<T>::busqSecuencial(vector<T>& v, T valor) {
    for (int i = 0; i < v.size(); i++) {
        if (v[i] == valor) {
            return i;
        }
    }
    return -1;
}

template <class T>
int Sorts<T>::busqBinaria(vector<T>& v, T valor) {
    int low = 0;
    int high = v.size() - 1;

    while (low <= high) {
        int mid =low + (high - low) / 2;
        if (v[mid] == valor) {
            return mid;
        } else if (v[mid] < valor) {
            low = mid + 1;
        } else {
            high = mid - 1;
        }
    }
    return -1;
}

#endif /* SORTS_H_ */
