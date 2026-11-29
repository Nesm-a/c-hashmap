#ifndef HASHMAP_H
#define HASHMAP_H
#include <stddef.h>
typedef struct Entry { char *key; int value; struct Entry *next; } Entry;
typedef struct { Entry **buckets; size_t cap, size; } HashMap;
HashMap *hm_new(void);
void hm_put(HashMap *m, const char *key, int value);
int hm_get(const HashMap *m, const char *key, int *out);
int hm_remove(HashMap *m, const char *key);
void hm_free(HashMap *m);
#endif
