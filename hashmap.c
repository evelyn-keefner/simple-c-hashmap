#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "hashmap.h"
#include "hash_function.h"

static char TOMBSTONE_VAL = '\0';
static char *TOMBSTONE = &TOMBSTONE_VAL;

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
    if (hashmap.entries == NULL) {
        printf("Out of memory\n");
        exit(0);
    }

    for (int i = 0; i < size; i++) {
        hashmap.entries[i].key = NULL;
        hashmap.entries[i].data = 0;
    }
    hashmap.currentSize = 0;
    hashmap.size = size;

    return hashmap;
}

void hashmap_insert(hashmap *hashmap, char *key, int data) {
    // check if map needs to be resized
    if (hashmap->currentSize + 1 >= hashmap->size) {
        hashmap_resize(hashmap);
    }
    
    int index = hash((unsigned char *)key, strlen(key), 0) % hashmap->size;

    while (hashmap->entries[index].key != NULL && hashmap->entries[index].key != TOMBSTONE) {
        index = (index + 1) % hashmap->size;
    }

    // insert value
    hashmap->entries[index].key = key;
    hashmap->entries[index].data = data;
    hashmap->currentSize++;

}

void hashmap_remove(hashmap *hashmap, char *key) {
    int index = hash((unsigned char *)key, strlen(key), 0) % hashmap->size;
    while (hashmap->entries[index].key != NULL) {
        if (strcmp(hashmap->entries[index].key, key) == 0) {
            hashmap->entries[index].key = TOMBSTONE;
            hashmap->entries[index].data = 0;
            hashmap->currentSize--;
            return;
        }
        index = (index + 1) % hashmap->size;
    }
}

int hashmap_get(hashmap hashmap, char *key) {
    int index = hash((unsigned char *)key, strlen(key), 0) % hashmap.size;
    while (hashmap.entries[index].key != NULL) {
        if (strcmp(hashmap.entries[index].key, key) == 0 && hashmap.entries[index].key != TOMBSTONE) {
            return hashmap.entries[index].data;
        }
        index = (index + 1) % hashmap.size;
    }
    return hashmap.entries[index].data;
}

void hashmap_resize(hashmap *hashmap) {
    int oldsize = hashmap->size;
    hashmap->size *= 2;
    
    // allocate memory for new values with new size
    hash_entry *new_entries = malloc(sizeof(hash_entry) * hashmap->size);
    if (new_entries == NULL) {
        printf("Out of memory\n");
        exit(0);
    }
    
    // initialize new entries to default values
    for (int i = 0; i < hashmap->size; i++) {
        new_entries[i].key = NULL;
        new_entries[i].data = 0;
    }
    
    // rehash old values for new larger hashmap
    for (int i = 0; i < oldsize; i++) {
        if (hashmap->entries[i].key == NULL || hashmap->entries[i].key == TOMBSTONE) continue; // segfault caused if using strlen on NULL element
        char *tempKey = hashmap->entries[i].key;
        int tempData = hashmap->entries[i].data;
        int newIndex = hash((unsigned char *)tempKey, strlen(tempKey), 0) % hashmap->size; 
        // collision
        while (new_entries[newIndex].key != NULL) {
            newIndex = (newIndex + 1) % hashmap->size;
        }
        new_entries[newIndex].key = tempKey;
        new_entries[newIndex].data = tempData;
    }
    
    // free old entries and assign new entries
    free(hashmap->entries);
    hashmap->entries = new_entries;
}

void hashmap_print(hashmap hashmap) {
    printf("{ ");
    for (int i = 0; i < hashmap.size; i++) {
        char *key = hashmap.entries[i].key;
        int data = hashmap.entries[i].data;
        printf("{%s, %d}",key, data);
        if (i < hashmap.size - 1) {
            printf(", ");
        }
    }
    printf(" }");
    printf("\n");
}

int main(int argc, char **argv) {
    hashmap test = hashmap_create(4);
    hashmap_insert(&test, "tree", 100);
    hashmap_print(test);
    hashmap_remove(&test, "tree");
    hashmap_print(test);
    int returnedvalue = hashmap_get(test, "tree");
    printf("%d\n", returnedvalue);
}
