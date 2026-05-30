#include <stdio.h>
#include <stdlib.h>
#include <hashmap.h>
#include <dynamic_array.h>

#define Assert(x, msg) do{\
    if(!(x)){\
        fprintf(stderr, "Fail at : %s\n", (msg));\
        exit(1);\
    }\
    printf("Success : %s\n", (msg));\
}while(0)

void basic(){
   Hashmap* hmap = hmap_create(100);
   hmap_insert(hmap, "goon", (void*)5);
   hmap_insert(hmap, "goon", (void*)10);
   hmap_insert(hmap, "nein", (void*)120);

   Assert(hmap_get(hmap, "goon")->value == 5, "multiple insert into one key should ignored");

   HashmapElement* nein = hmap_get(hmap, "nein");
   nein->value = (void*)67;
   Assert(hmap_get(hmap, "nein")->value == 67, "setting value to get must also set value in the hashmap");

   HashmapElement** hmap_da = hmap_to_da(hmap);
   for(int i=0; i<da_len(hmap_da); i++){
        printf("%d,\n", (int)hmap_da[i]->value);
   }
   da_free(hmap_da);

   hmap_free(&hmap, NULL);
   Assert(hmap == NULL, "freeing hmap");
}

void multiple_key_collision_check(){
   Hashmap* hmap = hmap_create(1);
   for(int i=0; i<100; i++){
       char key[10];
       snprintf(key, sizeof(key), "%s%d", "g", i);
       hmap_insert(hmap, key,(void*)i);
   }

   HashmapElement** hmap_da = hmap_to_da(hmap);
   for(int i=0; i<da_len(hmap_da); i++){
        printf("{%s : %d},",hmap_da[i]->key,(int)hmap_da[i]->value);
   }
   printf("\n");
   da_free(hmap_da);

   hmap_free(&hmap, NULL);
   Assert(hmap == NULL, "freeing multi collided hmap");
}

int main(){
    basic();
    multiple_key_collision_check();
}
