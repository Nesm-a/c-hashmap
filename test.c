#include <assert.h>
#include <stdio.h>
#include "hashmap.h"

int main(void) {
    HashMap *m = hm_new();
    char key[16]; int v;
    for (int i = 0; i < 1000; i++) { sprintf(key, "k%d", i); hm_put(m, key, i * 2); }
    assert(m->size == 1000);
    for (int i = 0; i < 1000; i++) { sprintf(key, "k%d", i); assert(hm_get(m, key, &v) && v == i * 2); }
    hm_put(m, "k5", -1); assert(hm_get(m, "k5", &v) && v == -1 && m->size == 1000);
    assert(hm_remove(m, "k5") && !hm_remove(m, "k5") && !hm_get(m, "k5", &v));
    assert(m->size == 999);
    hm_free(m);
    puts("ok");
    return 0;
}
