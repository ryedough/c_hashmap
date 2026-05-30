#include <hashmap.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static size_t hash_function(size_t hmap_cap, char* key){
    size_t acc = 0;
    for(int i=0; i<strlen(key); i++){
        acc += key[i];
    }
    return acc % hmap_cap;
}

static HashmapElement *hmap_create_el(char *key, HashmapElement* next, void* value){
    HashmapElement* new_hmap_el = malloc(sizeof(HashmapElement));
    snprintf(new_hmap_el->key, MAX_HMAP_KEY_LEN, "%s", key);
    new_hmap_el->next = next;
    new_hmap_el->value = value;
    return new_hmap_el;
}

void hmap_free_value_fn_just_free(void* value){
    free(value);
}

Hashmap *hmap_create(size_t cap, void(*free_value)(void*)){
    Hashmap * hmap = malloc(sizeof(Hashmap));
    hmap->elements = malloc(sizeof(HashmapElement*) * cap);
    for(int i=0; i<cap; i++){
        hmap->elements[i] = NULL;
    }
    hmap->cap = cap;
    hmap->len = 0;
    hmap->free_value = free_value;
    return hmap;
}

bool hmap_insert(Hashmap* hmap, char* key, void* value){
    size_t idx = hash_function(hmap->cap, key);
    HashmapElement* target_el = hmap->elements[idx];
    if(target_el) {
        while(true){
            if(strcmp(target_el->key, key) == 0){
                return false;
            }
            if(!target_el->next){
                break;
            }
            target_el = target_el->next;
        }
        HashmapElement* new_hmap_el = hmap_create_el(key, NULL, value);
        target_el->next = new_hmap_el;
    }else {
        HashmapElement* new_hmap_el = hmap_create_el(key, NULL, value);
        hmap->elements[idx] = new_hmap_el;
    }
    hmap->len++;
    return true;
}

void* hmap_get(Hashmap* hmap, char* key){
    size_t idx = hash_function(hmap->cap, key);
    HashmapElement* target_el = hmap->elements[idx];
    if(target_el) {
        while(true){
            if(strcmp(target_el->key, key) == 0){
                return target_el->value;
            }
            if(!target_el->next){
                break;
            }
            target_el = target_el->next;
        }
    }
    return NULL;
}

void hmap_free(Hashmap **const hmap){
    for(int i=0; i<(*hmap)->cap; i++){
        HashmapElement* target_el = (*hmap)->elements[i];
        if(target_el){
            HashmapElement* elements[50] = {target_el, NULL}; //TODO(ryedough): use dynamic array
            int idx = 1;
            for(; target_el->next; idx++){
                elements[idx] = target_el->next;
                target_el = target_el->next;
            }
            for(int x =0; x<idx; x++){
                if((*hmap)->free_value){
                    (*hmap)->free_value(elements[x]->value);
                }
                free(elements[x]);
            }
        }
    }
    free((*hmap)->elements);
    free(*hmap);
    *hmap = NULL;
}
