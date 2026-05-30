#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <hashmap.h>
#include <dynamic_array.h>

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

Hashmap *hmap_create(size_t cap){
    Hashmap * hmap = malloc(sizeof(Hashmap));
    hmap->elements = malloc(sizeof(HashmapElement*) * cap);
    for(int i=0; i<cap; i++){
        hmap->elements[i] = NULL;
    }
    hmap->cap = cap;
    hmap->len = 0;
    hmap->da_has_value_idx = NULL;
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
        da_push(hmap->da_has_value_idx, idx);
    }
    hmap->len++;
    return true;
}

HashmapElement* hmap_get(Hashmap* hmap, char* key){
    size_t idx = hash_function(hmap->cap, key);
    HashmapElement* target_el = hmap->elements[idx];
    if(target_el) {
        while(true){
            if(strcmp(target_el->key, key) == 0){
                return target_el;
            }
            if(!target_el->next){
                break;
            }
            target_el = target_el->next;
        }
    }
    return NULL;
}

void hmap_free(Hashmap **const hmap,void(*free_value)(void*)){
    for(int i=0; i<da_len((*hmap)->da_has_value_idx); i++){
        size_t idx = (*hmap)->da_has_value_idx[i];
        HashmapElement* target_el = (*hmap)->elements[idx];
        if(target_el){
            HashmapElement** da_elements;
            da_create(da_elements, ((HashmapElement*[]){target_el}), 1, 10);
            while(target_el->next){
                da_push(da_elements, target_el->next);
                target_el = target_el->next;
            }
            HashmapElement** c;
            do {
                da_pop(da_elements, c);
                if(c){
                    if(free_value){
                        free_value((*c)->value);
                    }
                    free(*c);
                }
            } while(c);
            da_free(da_elements);
        }
    }
    da_free((*hmap)->da_has_value_idx);
    free((*hmap)->elements);
    free(*hmap);
    *hmap = NULL;
}

HashmapElement** hmap_to_da(Hashmap* hmap){
    HashmapElement** da_hmap = NULL;
    for(int i=0; i<da_len(hmap->da_has_value_idx); i++){
        size_t idx = hmap->da_has_value_idx[i];
        HashmapElement* target_el = hmap->elements[idx];
        if(target_el){
            da_push(da_hmap, target_el);
            while(target_el->next){
                da_push(da_hmap, target_el->next);
                target_el = target_el->next;
            }
        }
    }
    return da_hmap;
}
