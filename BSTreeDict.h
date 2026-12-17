#ifndef BSTREEDICT_H
#define BSTREEDICT_H

#include <ostream>
#include <stdexcept>
#include "Dict.h"
#include "BSTree.h"
#include "TableEntry.h"

template <typename V>
class BSTreeDict: public Dict<V> {
    private:
        BSTree<TableEntry<V>>* tree;

    public:
        BSTreeDict() {
            tree = new BSTree<TableEntry<V>>();
        }

        ~BSTreeDict() {
            delete tree;
        }

        void insert(std::string key, V value) override {
            TableEntry<V> entry(key, value);
            tree->insert(entry);
        }

        V search(std::string key) override {
            TableEntry<V> dummy(key);
            TableEntry<V> result = tree->search(dummy);
            return result.value;
        }

        V remove(std::string key) override {
            TableEntry<V> dummy(key);
            TableEntry<V> result = tree->search(dummy);
            tree->remove(dummy);
            return result.value;
        }

        int entries() override {
            return tree->size();
        }

        V operator[](std::string key) {
            return search(key);
        }

        friend std::ostream& operator<<(std::ostream &out, const BSTreeDict<V> &bs) {
            out << *(bs.tree);
            return out;
        }

        // --- EXTRAS DE EXAMEN ---

        bool empty() const {
            return tree->size() == 0;
        }

        bool contains(std::string key) {
            try {
                search(key);
                return true;
            } catch (const std::runtime_error&) {
                return false;
            }
        }

        void update(std::string key, V newValue) {
            remove(key);
            insert(key, newValue);
        }

        void set(std::string key, V value) {
            try {
                remove(key);
            } catch (const std::runtime_error&) {
            }
            insert(key, value);
        }
};

#endif
