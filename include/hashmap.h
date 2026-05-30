#pragma once
// LINT_C_FILE
#include <stdio.h>
#include <stdbool.h>
#define MAX_HMAP_KEY_LEN 20

typedef struct hmap_el{
    struct hmap_el* next;
    char key[MAX_HMAP_KEY_LEN];
    void* value;
} HashmapElement;

typedef struct hmap{
    size_t len;
    size_t cap;
    struct hmap_el** elements;
    void (*free_value)(void*);
} Hashmap;

Hashmap *hmap_create(size_t cap, void (*free_value)(void*));

bool hmap_insert(Hashmap* hmap, char* key, void* value);
void* hmap_get(Hashmap* hmap, char* key);
void hmap_free(Hashmap** const hmap);

void hmap_free_value_fn_just_free(void* value);
