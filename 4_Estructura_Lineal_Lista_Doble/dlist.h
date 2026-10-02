/*
 * list.h
 *
 *  Created on: 30/09/2026
 *      Author: Alfonso Carranza Bassoco
 */

#ifndef DLIST_H_
#define DLIST_H_

#include <string>
#include <sstream>
#include <stdexcept>

template <class T>
struct Link {
    T value;
    Link<T> *next;
    Link<T> *previous;

    Link(T val);
    Link(T val, Link<T> *nxt, Link<T> *prev);
};

template <class T>
Link<T>::Link(T val) : value(val), next(nullptr), previous(nullptr) {}

template <class T>
Link<T>::Link(T val, Link<T> *nxt, Link<T> *prev) : value(val), next(nxt), previous(prev) {}

template <class T>
class DList {
private:
    Link<T> *head;
    Link<T> *tail;
    int size;

public:
    DList();
    ~DList();
    void insertion(T val);
    int search(T val) const;
    void update(int index, T val);
    T deleteAt(int index);
    std::string toStringForward() const;
    std::string toStringBackward() const;
};

template <class T>
DList<T>::DList() : head(nullptr), tail(nullptr), size(0) {}

template <class T>
DList<T>::~DList() {
    Link<T> *p = head;
    Link<T> *q = nullptr;
    while (p != nullptr) {
        q = p->next;
        delete p;
        p = q;
    }
    head = nullptr;
    tail = nullptr;
    size = 0;
}

template <class T>
void DList<T>::insertion(T val) {
    Link<T> *newLink = new Link<T>(val);
    if (size == 0) {
        head = newLink;
        tail = newLink;
        
    } else {
        tail->next = newLink;
        newLink->previous = tail;
        tail = newLink;
    }
    size++;
}

template <class T>
int DList<T>::search(T val) const {

    Link<T> *p = head;
    int index = 0;
    while (p != nullptr) {
        if (p->value == val) {
            return index;
        }
        p = p->next;
        index++;
    }


    return -1;
}


template <class T>
void DList<T>::update(int index, T val) {
    if (index < 0 || index >= size) {
        throw std::out_of_range("El inidice esta fuera del rango");
    }
    Link<T> *p = head;
    for (int i = 0; i < index; i++) {
        p = p->next;
    }
    p->value = val;
}

template <class T>
T DList<T>::deleteAt(int index) {
    if (index < 0 || index >= size) {
        throw std::out_of_range("Indice fuera de rango");
    }
    Link<T> *p = head;
    if (index == 0) {
        head = p->next;
        if (head != nullptr) {
            head->previous = nullptr;
        } else {
            tail = nullptr;
        }

    } else if (index == size - 1) {
        p = tail;
        tail = p->previous;
        if (tail != nullptr) {
            tail->next = nullptr;
        } else {
            head = nullptr;
        }
    } else {
        for (int i = 0; i < index; i++) {
            p = p->next;
        }
        p->previous->next = p->next;
        p->next->previous = p->previous;
    }
    
    T deletedValue = p->value;
    delete p;                  
    size--;                    
    
    return deletedValue;       
}

template <class T>
std::string DList<T>::toStringForward() const {
    std::stringstream aux;
    Link<T> *p = head;
    aux << "[";
    while (p != nullptr) {
        aux << p->value;
        if (p->next != nullptr) {
            aux << ", ";
        }
        p = p->next;
    }

    aux << "]";
    return aux.str();
}


template <class T>
std::string DList<T>::toStringBackward() const {
    std::stringstream aux;
    Link<T> *p = tail;
    aux << "[";
    while (p != nullptr) {
        aux << p->value;
        if (p->previous != nullptr) {
            aux << ", ";
        }
        p = p->previous;
    }
    aux << "]";
    return aux.str();
}

#endif /* DLIST_H_ */
