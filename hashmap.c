#include <stdlib.h>
#include <string.h>
#include "hashmap.h"

static size_t hash(const char *s) {            /* djb2 */
    size_t h = 5381;
    while (*s) h = h * 33 + (unsigned char)*s++;
    return h;
}

HashMap *hm_new(void) {
    HashMap *m = malloc(sizeof *m);
    m->cap = 8; m->size = 0;
    m->buckets = calloc(m->cap, sizeof *m->buckets);
    return m;
}

static void grow(HashMap *m) {
    size_t ncap = m->cap * 2;
    Entry **nb = calloc(ncap, sizeof *nb);
    for (size_t i = 0; i < m->cap; i++)
        for (Entry *e = m->buckets[i]; e;) {
            Entry *next = e->next;
            size_t j = hash(e->key) % ncap;
            e->next = nb[j]; nb[j] = e;
            e = next;
        }
    free(m->buckets);
    m->buckets = nb; m->cap = ncap;
}

void hm_put(HashMap *m, const char *key, int value) {
    size_t i = hash(key) % m->cap;
    for (Entry *e = m->buckets[i]; e; e = e->next)
        if (strcmp(e->key, key) == 0) { e->value = value; return; }
    Entry *e = malloc(sizeof *e);
    e->key = strdup(key); e->value = value;
    e->next = m->buckets[i]; m->buckets[i] = e;
    if (++m->size > m->cap * 3 / 4) grow(m);
}

int hm_get(const HashMap *m, const char *key, int *out) {
    for (Entry *e = m->buckets[hash(key) % m->cap]; e; e = e->next)
        if (strcmp(e->key, key) == 0) { *out = e->value; return 1; }
    return 0;
}

int hm_remove(HashMap *m, const char *key) {
    Entry **pp = &m->buckets[hash(key) % m->cap];
    for (; *pp; pp = &(*pp)->next)
        if (strcmp((*pp)->key, key) == 0) {
            Entry *dead = *pp; *pp = dead->next;
            free(dead->key); free(dead); m->size--;
            return 1;
        }
    return 0;
}

void hm_free(HashMap *m) {
    for (size_t i = 0; i < m->cap; i++)
        for (Entry *e = m->buckets[i]; e;) { Entry *n = e->next; free(e->key); free(e); e = n; }
    free(m->buckets); free(m);
}
