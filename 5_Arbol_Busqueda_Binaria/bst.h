/*
 * bst.h
 *
 *  Created on: 12/10/2026
 *      Author: Alfonso Carranza Bassoco
 */

#ifndef BST_H_
#define BST_H_

#include <string>
#include <sstream>
#include <iostream>
#include <queue> // Necesario para la funcionde level by level

template <class T> class BST;

template <class T>
class Node {
private:
    T value;
    Node *left, *right;

    Node<T>* predecesor();

public:
    Node(T);
    Node(T, Node<T>*, Node<T>*);
    void add(T);
    bool find(T);
    void remove(T);
    void removeChilds();
    void inorder(std::stringstream&) const;
    void preorder(std::stringstream&) const;
    void postorder(std::stringstream&) const;
    int height() const;

    friend class BST<T>;
};

template <class T>
Node<T>::Node(T val) : value(val), left(0), right(0) {}

template <class T>
Node<T>::Node(T val, Node<T> *le, Node<T> *ri)
    : value(val), left(le), right(ri) {}

template <class T>
void Node<T>::add(T val) {
    if (val < value) {
        if (left != 0) {
            left->add(val);
        } else {
            left = new Node<T>(val);
        }
    } else {
        if (right != 0) {
            right->add(val);
        } else {
            right = new Node<T>(val);
        }
    }
}
    
template <class T>
bool Node<T>::find(T val) {
    if (val == value) {
        return true;
    } else if (val < value) {
        return (left != 0 && left->find(val));
    } else if (val > value) {
        return (right != 0 && right->find(val));
    }
    return false;
}

template <class T>
Node<T>* Node<T>::predecesor() {
    Node<T> *le, *ri;

    le = left;
    ri = right;

    if (left == 0) {
        if (right != 0) {
            right = 0;
        }
        return ri;
    }

    if (left->right == 0) {
        left = left->left;
        le->left = 0;
        return le;
    }

    Node<T> *parent, *child;
    parent = left;
    child = left->right;
    while (child->right != 0) {
        parent = child;
        child = child->right;
    }
    parent->right = child->left;
    child->left = 0;
    return child;
}

template <class T>
void Node<T>::remove(T val) {
    Node<T> * succ, *old;

    if (val < value) {
        if (left != 0) {
            if (left->value == val) {
                old = left;
                succ = left->predecesor();
                if (succ != 0) {
                    succ->left = old->left;
                    succ->right = old->right;
                }
                left = succ;
                delete old;
            } else {
                left->remove(val);
            }
        }
    } else if (val > value) {
        if (right != 0) {
            if (right->value == val) {
                old = right;
                succ = right->predecesor();
                if (succ != 0) {
                    succ->left = old->left;
                    succ->right = old->right;
                }
                right = succ;
                delete old;
            } else {
                right->remove(val);
            }
        }
    }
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
void Node<T>::postorder(std::stringstream &aux) const {
    if (left != 0) {
        left->postorder(aux);
    }
    if (right != 0) {
        right->postorder(aux);
    }
    if (aux.tellp() != 1) {
        aux << " ";
    }
    aux << value;

}

template <class T>
int Node<T>::height() const {
    int hLeft = 0;
    int hRight = 0;
    
    if (left != 0) hLeft = left->height();
    if (right != 0) hRight = right->height();
    
    return 1 + (hLeft > hRight ? hLeft : hRight);
}

template <class T>
class BST {
private:
    Node<T> *root;

public:
    BST();
    ~BST();
    bool empty() const;
    void add(T);
    bool find(T) const;
    void remove(T);
    void removeAll();
    
    std::string inorder() const;
    std::string preorder() const;
    std::string postorder() const;
    std::string levelorder() const;
    
    std::string visit() const;
    int height() const;
    std::string ancestors(T) const;
    int whatlevelamI(T) const;
};

template <class T>
BST<T>::BST() : root(0) {}

template <class T>
BST<T>::~BST() {
    removeAll();
}

template <class T>
bool BST<T>::empty() const {
    return (root == 0);
}

template<class T>
void BST<T>::add(T val) {
    if (root != 0) {
        if (!root->find(val)) {
            root->add(val);
        }
    } else {
        root = new Node<T>(val);
    }
}

template <class T>
void BST<T>::remove(T val) {
    if (root != 0) {
        if (val == root->value) {
            Node<T> *succ = root->predecesor();
            if (succ != 0) {
                succ->left = root->left;
                succ->right = root->right;
            }
            delete root;
            root = succ;
        } else {
            root->remove(val);
        }
    }
}



template <class T>
void BST<T>::removeAll() {
    if (root != 0) {
        root->removeChilds();
    }
    delete root;
    root = 0;
}

template <class T>
bool BST<T>::find(T val) const {
    if (root != 0) {
        return root->find(val);
    } else {
        return false;
    }
}

template <class T>
std::string BST<T>::inorder() const {
    std::stringstream aux;

    aux << "[";
    if (!empty()) {
        root->inorder(aux);
    }
    aux << "]";
    return aux.str();
}

template <class T>
std::string BST<T>::preorder() const {
    std::stringstream aux;

    aux << "[";
    if (!empty()) {
        root->preorder(aux);
    }
    aux << "]";
    return aux.str();
}

template <class T>
std::string BST<T>::postorder() const {
    std::stringstream aux;

    aux << "[";
    if (!empty()) {
        root->postorder(aux);
    }
    aux << "]";
    return aux.str();
}

template <class T>
std::string BST<T>::levelorder() const {
    std::stringstream aux;
    aux << "[";
    if (!empty()) {
        std::queue<Node<T>*> q;
        q.push(root);
        bool first = true;
        

        while (!q.empty()) {
            Node<T>* current = q.front();
            q.pop();
            
            if (!first) {
                aux << " ";
            }
            aux << current->value;
            first = false;
            
            if (current->left != 0) q.push(current->left);
            if (current->right != 0) q.push(current->right);
        }
    }
    aux << "]";
    return aux.str();
}

template <class T>
std::string BST<T>::visit() const {
    return preorder() + "\n" + inorder() + "\n" + postorder() + "\n" + levelorder();

}

template <class T>
int BST<T>::height() const {
    if (empty()) {
        return 0;
    }
    return root->height();

}

template <class T>
std::string BST<T>::ancestors(T val) const {
    std::stringstream aux;
    aux << "[";
    if (!empty() && find(val)) {
        Node<T>* current = root;
        bool first = true;

        while (current != 0 && current->value != val) {
            if (!first) {
                aux << " ";
            }
            aux << current->value;
            first = false;
            
            if (val < current->value) {
                current = current->left;
            } else {
                current = current->right;
            }
        }
    }
    aux << "]";
    return aux.str();
}

template <class T>
int BST<T>::whatlevelamI(T val) const {
    if (empty() || !find(val)) {
        return -1;
    }
    
    int level = 1;
    Node<T>* current = root;
    
    while (current != 0) {
        if (current->value == val) {
            return level;
        }
        
        level++;
        if (val < current->value) {
            current = current->left;
        } else {
            current = current->right;
        }
    }
    return -1;

}

#endif /* BST_H_ */
