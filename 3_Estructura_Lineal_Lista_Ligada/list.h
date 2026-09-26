/*
 * list.h
 *
 *  Created on: 26/09/2026
 *      Author: Alfonso Carranza Bassoco
 */

#ifndef LIST_H_
#define LIST_H_

#include <string>
#include <sstream>


template <class T> class List;

template <class T>
class Link {
private:
    T value;
    Link<T> *next;

    Link(T val) : value(val), next(0) {}
    Link(T val, Link<T> *nxt) : value(val), next(nxt) {}

    friend class List<T>;
};

template <class T>
class List {
private:
    Link<T> *head;
    int size;

public:
    List();
    ~List();

    void insertion(T val);
    int search(T val) const;
    void update(int index, T val);
    T deleteAt(int index);

    void clear();
    std::string toString() const;
};

template <class T>
List<T>::List() : head(0), size(0) {}

template <class T>
List<T>::~List() {
    clear();
}

template <class T>
void List<T>::clear() {
    Link<T> *p = head;
    while (p != 0) {
        Link<T> *next = p->next;
        delete p;
        p = next;
    }
    head = 0;
    size = 0;
}


template <class T>
void List<T>::insertion(T val) {
    Link<T> *newLink = new Link<T>(val);

    if (head == 0) {
        head = newLink;
    } else {
        Link<T> *p = head;
        while (p->next != 0) {
            p = p->next;
        }
        p->next = newLink;
    }
    size++;
}


template <class T>
int List<T>::search(T val) const {
    Link<T> *p = head;
    int index = 0;

    while (p != 0) {
        if (p->value == val) {
            return index;
        }
        p = p->next;
        index++;
    }
    return -1;
}


template <class T>
void List<T>::update(int index, T val) {
    if (index < 0 || index >= size) {
        return;
    }

    Link<T> *p = head;
    int pos = 0;
    while (pos < index) {
        p = p->next;
        pos++;
    }
    p->value = val;
}

template <class T>
T List<T>::deleteAt(int index) {
    if (index < 0 || index >= size || head == 0) {
        return T();
    }

    Link<T> *target;
    T val;

    if (index == 0) {
        target = head;
        head = head->next;
    } else {
        Link<T> *prev = head;
        for (int i = 0; i < index - 1; i++) {
            prev = prev->next;
        }
        target = prev->next;
        prev->next = target->next;
    }

    val = target->value;
    delete target;
    size--;
    return val;
}

template <class T>
std::string List<T>::toString() const {
    std::stringstream aux;
    Link<T> *p;

    p = head;
    aux << "[";
    while (p != 0) {
        aux << p->value;
        if (p->next != 0) {
            aux << ", ";
        }
        p = p->next;
    }
    aux << "]";
    return aux.str();
}

#endif /* LIST_H_ */
