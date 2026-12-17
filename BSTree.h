#ifndef BSTREE_H
#define BSTREE_H

#include <ostream>
#include <stdexcept>
#include "BSNode.h"

template <typename T>
class BSTree {
    private:
        int nelem;
        BSNode<T>* root;

        BSNode<T>* search(BSNode<T>* n, T e) const {
            if (n == nullptr) {
                throw std::runtime_error("Element not found");
            } else if (n->elem < e) {
                return search(n->right, e);
            } else if (n->elem > e) {
                return search(n->left, e);
            } else {
                return n;
            }
        }

        BSNode<T>* insert(BSNode<T>* n, T e) {
            if (n == nullptr) {
                nelem++;
                return new BSNode<T>(e);
            } else if (n->elem == e) {
                throw std::runtime_error("Element already exists");
            } else if (n->elem < e) {
                n->right = insert(n->right, e);
            } else {
                n->left = insert(n->left, e);
            }
            return n;
        }

        void print_inorder(std::ostream &out, BSNode<T>* n) const {
            if (n != nullptr) {
                print_inorder(out, n->left);
                out << n->elem << " ";
                print_inorder(out, n->right);
            }
        }

        BSNode<T>* remove(BSNode<T>* n, T e) {
            if (n == nullptr) {
                throw std::runtime_error("Element not found");
            } else if (n->elem < e) {
                n->right = remove(n->right, e);
            } else if (n->elem > e) {
                n->left = remove(n->left, e);
            } else {
                if (n->left != nullptr && n->right != nullptr) {
                    n->elem = max(n->left);
                    n->left = remove_max(n->left);
                } else {
                    BSNode<T>* temp = (n->left != nullptr) ? n->left : n->right;
                    delete n;
                    nelem--;
                    return temp;
                }
            }
            return n;
        }

        T max(BSNode<T>* n) const {
            if (n == nullptr) {
                throw std::runtime_error("Subtree is empty");
            } else if (n->right != nullptr) {
                return max(n->right);
            } else {
                return n->elem;
            }
        }

        BSNode<T>* remove_max(BSNode<T>* n) {
            if (n->right == nullptr) {
                BSNode<T>* temp = n->left;
                delete n;
                nelem--;
                return temp;
            } else {
                n->right = remove_max(n->right);
                return n;
            }
        }

        void delete_cascade(BSNode<T>* n) {
            if (n != nullptr) {
                delete_cascade(n->left);
                delete_cascade(n->right);
                delete n;
            }
        }

        // --- EXTRAS PRIVADOS (TUYOS + COMPAÑERO CORREGIDOS) ---

        T min(BSNode<T>* n) const {
            if (n == nullptr) {
                throw std::runtime_error("Subtree is empty");
            } else if (n->left != nullptr) {
                return min(n->left);
            } else {
                return n->elem;
            }
        }

        int count_leaves(BSNode<T>* n) const {
            if (n == nullptr) return 0;
            if (n->left == nullptr && n->right == nullptr) return 1;
            return count_leaves(n->left) + count_leaves(n->right);
        }

        int count_nodes(BSNode<T>* n) const {
            if (n == nullptr) return 0;
            return 1 + count_nodes(n->left) + count_nodes(n->right);
        }

        int count_internal(BSNode<T>* n) const {
            if (n == nullptr || (n->left == nullptr && n->right == nullptr)) return 0;
            return 1 + count_internal(n->left) + count_internal(n->right);
        }

        int height(BSNode<T>* n) const {
            if (n == nullptr) return -1; // -1 si cuenta aristas (0 si cuenta nodos)
            int h_izq = height(n->left);
            int h_der = height(n->right);
            return 1 + (h_izq > h_der ? h_izq : h_der);
        }

        int greater_than(BSNode<T>* n, T e) const {
            if (n == nullptr) return 0;
            if (n->elem > e) {
                return 1 + greater_than(n->left, e) + greater_than(n->right, e);
            } else {
                return greater_than(n->right, e);
            }
        }

        int nodes_at_level(BSNode<T>* n, int level) const {
            if (n == nullptr) return 0;
            if (level == 0) return 1;
            return nodes_at_level(n->left, level - 1) + nodes_at_level(n->right, level - 1);
        }

        T sum_all(BSNode<T>* n) const {
            if (n == nullptr) return T();
            return n->elem + sum_all(n->left) + sum_all(n->right);
        }

        bool equal(BSNode<T>* n1, BSNode<T>* n2) const {
            if (n1 == nullptr && n2 == nullptr) return true;
            if (n1 == nullptr || n2 == nullptr) return false;
            return (n1->elem == n2->elem) &&
                   equal(n1->left, n2->left) &&
                   equal(n1->right, n2->right);
        }

    public:
        BSTree() : nelem(0), root(nullptr) {}

        ~BSTree() {
            delete_cascade(root);
        }

        int size() const {
            return nelem;
        }

        T search(T e) const {
            BSNode<T>* res = search(root, e);
            return res->elem;
        }

        T operator[](T e) const {
            return search(e);
        }

        void insert(T e) {
            root = insert(root, e);
        }

        void remove(T e) {
            root = remove(root, e);
        }

        friend std::ostream& operator<<(std::ostream &out, const BSTree<T> &bst) {
            bst.print_inorder(out, bst.root);
            return out;
        }

        // --- EXTRAS PÚBLICOS / LANZADERAS ---

        bool empty() const { return nelem == 0; }
        T min() const { return min(root); }
        T max() const { return max(root); }
        int count_leaves() const { return count_leaves(root); }
        int count_nodes() const { return count_nodes(root); }
        int count_internal() const { return count_internal(root); }
        int height() const { return height(root); }
        int greater_than(T e) const { return greater_than(root, e); }
        int nodes_at_level(int level) const { return nodes_at_level(root, level); }
        T sum_all() const { return sum_all(root); }

        bool operator==(const BSTree<T> &other) const {
            return equal(this->root, other.root);
        }

        bool operator!=(const BSTree<T> &other) const {
            return !equal(this->root, other.root);
        }
};

#endif
