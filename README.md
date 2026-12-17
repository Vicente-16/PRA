# Guía rápida PRA

- Si te piden algo de **Node.h** o **List.h** -> usa **ListLinked.h**
- Si te piden algo de **BSNode.h** -> usa **BSTree.h**
- Si te piden algo de **Dict.h** o **TableEntry.h** -> usa **BSTreeDict.h** o **HashTable.h**

## Qué contiene cada archivo
- **BSTree.h**: árbol binario de búsqueda (con métodos extra).
- **BSTreeDict.h**: diccionario implementado con BSTree.
- **HashTable.h**: tabla hash con `max_bucket_length`, `count_empty_buckets`, `contains_value`, `count_elements` y `load_factor`.
- **ListLinked.h**: lista enlazada con `count_occurrences`, `getlast` y `reverse`.
