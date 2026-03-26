#ifndef HASHMAP_H_
    typedef struct hash_entry {
        char *key;
        int data;
    } hash_entry;

    typedef struct hashmap {
        hash_entry *entries;
        int currentSize;
        int size;
    } hashmap;

    
    hashmap hashmap_create(int size);

    void hashmap_insert(hashmap *hashmap, char *key, int data);

    void hashmap_remove(hashmap *hashmap, char *key);

    int hashmap_get(hashmap hashmap, char *key);

    void hashmap_resize(hashmap *hashmap);
    
    void hashmap_print(hashmap hashmap);
#endif // !HASHMAP_H_


