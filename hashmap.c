#include <stdio.h>
#include "hash_function.h"

typedef struct hash_entry {
    char *key;
    int data;
} hash_entry;

typedef struct hashmap {
    hash_entry *entries;
    int currentSize;
    int size;
} hashmap;

hashmap hashmap_create(int size) {
    hashmap hashmap;
    
    hashmap.entries = malloc(sizeof(hash_entry) * size);
    for (int i = 0; i < size; i++) {
        hashmap.entries[i].key = NULL;
        hashmap.entries[i].data = 0;
    }
    hashmap.currentSize = 0;
    hashmap.size = size;

    return hashmap;
}

void hashmap_insert(hashmap hashmap, char *key, int data) {
    // add resizing if full
    int index = hash(key, sizeof(key), 0) % hashmap.size;
    hashmap.currentSize++;
    hashmap.entries[index].key = key;
    hashmap.entries[index].data = data;
}

int hashmap_get(hashmap hashmap, char *key) {
    // stacked variables
    int index = hash(key, sizeof(key), 0) % hashmap.size;
    return hashmap.entries[index].data;
}

void hashmap_resize(hashmap hashmap) {
    hashmap.size *= 2;
    
    hash_entry *new_entries = malloc(sizeof(hash_entry) * hashmap.size);
    for (int i = 0; i < hashmap.currentSize; i++) {
            
    }
}

int main(int argc, char **argv) {
    
    hashmap test = hashmap_create(10);
    hashmap_insert(test, "tree", 100);

    int returnedvalue = hashmap_get(test, "tree");
    printf("%d\n", returnedvalue);
}
