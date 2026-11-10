/*
 * splay.h
 *
 *  Created on: 6/11/2026
 *      Author: Alfonso Carranza Bassoco
 */
    

#ifndef SplayTree_H_
#define SplayTree_H_

#include <string>
#include <sstream>
#include <iostream>

template <class T> class SplayTree;

template <class T>
class Node {
private:

    T value;
    Node *left, *right, *parent;

    Node<T>* succesor();
    Node<T>* rot_right(Node<T>*);
    Node<T>* rot_left(Node<T>*);

public:
    Node(T);
    Node(T, Node<T>*, Node<T>*, Node<T>*);
    Node<T>* add(T);
    Node<T>* find(T);



    Node<T>* remove(T);
    void removeChilds();
    void inorder(std::stringstream&) const;
    void preorder(std::stringstream&) const;
    Node<T>* splay(Node<T>*, Node<T>*);

    friend class SplayTree<T>;
};

template <class T>
Node<T>::Node(T val) : value(val), left(0), right(0), parent(0) {}

template <class T>
Node<T>::Node(T val, Node<T> *le, Node<T> *ri, Node<T> *p)
    : value(val), left(le), right(ri), parent(p) {}


template <class T>
Node<T>* Node<T>::add(T val) {
    if (val < value) {
        if (left != 0) {
            return left->add(val);
        }
        left = new Node<T>(val, 0, 0, this);
        return left;
    } else if (val > value) {
        if (right != 0) {
            return right->add(val);
        }
        right = new Node<T>(val, 0, 0, this);
        return right;
    }
    return this;
}


template <class T>
Node<T>* Node<T>::find(T val) {
    if (val < value && left != 0) {
        return left->find(val);
    }
    if (val > value && right != 0) {
        return right->find(val);
    }
    return this;
}


template <class T>
Node<T>* Node<T>::succesor() {
    if (right == 0) {
        return 0;
    }

    Node<T>* child = right;

    while (child->left != 0) {
        child = child->left;
    }

    Node<T>* p = child->parent;

    if (p == this) {
        right = child->right;
        if (right != 0) {
            right->parent = this;
        }
    } else {
        p->left = child->right;
        if (p->left != 0) {
            p->left->parent = p;
        }
    }

    child->right = 0;
    child->parent = 0;

    return child;
}


template <class T>
Node<T>* Node<T>::remove(T val) {
    if (val < value) {
        if (left != 0) {
            return left->remove(val);
        }
        return this;
    }

    if (val > value) {
        if (right != 0) {
            return right->remove(val);
        }
        return this;
    }

    Node<T>* p = parent;
    Node<T>* child = 0;

    if (left == 0) {
        child = right;
    } else if (right == 0) {
        child = left;
    } else {
        Node<T>* succ = succesor();

        succ->left = left;
        if (succ->left != 0) {
            succ->left->parent = succ;
        }

        succ->right = right;
        if (succ->right != 0) {
            succ->right->parent = succ;
        }

        child = succ;
    }

    if (child != 0) {
        child->parent = p;
    }

    if (p->left == this) {
        p->left = child;
    } else {
        p->right = child;
    }

    delete this;
    return p;
}

template <class T>
void Node<T>::removeChilds() {
    if (left != 0) {
        left->removeChilds();
        delete left;
        left = 0;
    }
    if (right != 0) {
        right->removeChilds();
        delete right;
        right = 0;
    }
}

template <class T>
Node<T>* Node<T>::rot_right(Node<T>* x) {
    Node<T> *y = x->left;
    x->left = y->right;

    if (y->right) {
        y->right->parent = x;
    }

    y->right = x;

    y->parent = x->parent;
    x->parent = y;

    if (y->parent) {
        if (y->parent->left && y->parent->left->value == x->value) {
            y->parent->left = y;
        } else {
            y->parent->right = y;
        }
    }

    return y;
}


template <class T>
Node<T>* Node<T>::rot_left(Node<T>* x) {
    Node<T> *y = x->right;
    x->right = y->left;

    if (y->left) {
        y->left->parent = x;
    }

    y->left = x;


    y->parent = x->parent;
    x->parent = y;

  
    if (y->parent) {
        if (y->parent->left && y->parent->left->value == x->value) {
            y->parent->left = y;
        } else {
            y->parent->right = y;
        }
    }

    return y;
}

template <class T>
Node<T>* Node<T>::splay(Node<T>* root, Node<T>* x) {
    while (x->parent != 0) {

        if (x->parent->value == root->value) {
            if (x->parent->left && x->parent->left->value == x->value) {
                rot_right(x->parent);
            } else {
                rot_left(x->parent);
            }
        } else {
            Node<T>* p = x->parent;
            Node<T>* g = p->parent;

            if (p->left && g->left &&
                x->value == p->left->value && p->value == g->left->value) {
                rot_right(g);
                rot_right(p);


            } else if (p->right && g->right &&
                       x->value == p->right->value && p->value == g->right->value) {
                rot_left(g);
                rot_left(p);

            } else if (p->left && g->right &&
                       x->value == p->left->value && p->value == g->right->value) {
                rot_right(p);
                rot_left(g);

            } else {
                rot_left(p);
                rot_right(g);
            }
        }
    }

    return x;
}

template <class T>
void Node<T>::inorder(std::stringstream &aux) const {
    if (left != 0) {
        left->inorder(aux);
    }
    if (aux.tellp() != 1) {
        aux << " ";
    }
    aux << value;
    if (right != 0) {
        right->inorder(aux);
    }
}



template <class T>
void Node<T>::preorder(std::stringstream &aux) const {
    aux << value;

    if (left != 0) {
        aux << " ";
        left->preorder(aux);
    }
    if (right != 0) {
        aux << " ";
        right->preorder(aux);
    }
}

template <class T>
class SplayTree {
private:
    Node<T> *root;


public:
    SplayTree();
    ~SplayTree();
    bool empty() const;
    void add(T);
    bool find(T);
    void remove(T);
    void removeAll();
    std::string inorder() const;
    std::string preorder() const;
    std::string toString() const;
};


template <class T>
SplayTree<T>::SplayTree() : root(0) {}

template <class T>
SplayTree<T>::~SplayTree() {
    removeAll();
}

template <class T>
bool SplayTree<T>::empty() const {
    return (root == 0);
}

template <class T>
void SplayTree<T>::add(T val) {
    if (root != 0) {
        Node<T>* added = root->add(val);
        root = root->splay(root, added);
    } else {
        root = new Node<T>(val);
    }
}

template <class T>
void SplayTree<T>::remove(T val) {
    if (root != 0) {
        if (val == root->value) {
            Node<T>* old = root;
            Node<T>* succ = root->succesor();

            if (succ != 0) {
                succ->left = root->left;
                succ->right = root->right;
                succ->parent = 0;

                if (succ->left != 0) {
                    succ->left->parent = succ;
                }
                if (succ->right != 0) {
                    succ->right->parent = succ;
                }

                root = succ;
            } else {
                root = root->left;
                if (root != 0) {
                    root->parent = 0;
                }
            }

            delete old;
        } else {
            Node<T>* p = root->remove(val);
            root = root->splay(root, p);
        }
    }
}

template <class T>
void SplayTree<T>::removeAll() {
    if (root != 0) {
        root->removeChilds();
    }
    delete root;
    root = 0;
}

template <class T>
bool SplayTree<T>::find(T val) {
    if (root != 0) {
        Node<T>* found = root->find(val);
        root = root->splay(root, found);
        return (root->value == val);
    } else {
        return false;
    }
}

template <class T>
std::string SplayTree<T>::inorder() const {
    std::stringstream aux;

    aux << "[";
    if (!empty()) {
        root->inorder(aux);
    }
    aux << "]";
    return aux.str();
}


template <class T>
std::string SplayTree<T>::preorder() const {
    std::stringstream aux;

    aux << "[";
    if (!empty()) {
        root->preorder(aux);
    }
    aux << "]";
    return aux.str();
}


template <class T>
std::string SplayTree<T>::toString() const {
    return inorder();
}

#endif /* Splaytree_H_ */
