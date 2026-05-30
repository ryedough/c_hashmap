#include <stdio.h>
#include <stdlib.h>
#include <hashmap.h>

#define Assert(x, msg) do{\
    if(!(x)){\
        fprintf(stderr, "Fail at : %s\n", (msg));\
        exit(1);\
    }\
    printf("Success : %s\n", (msg));\
}while(0)


int main(){
   Hashmap* hmap = hmap_create(100, NULL);
   hmap_insert(hmap, "goon", (void*)5);
   hmap_insert(hmap, "nein", (void*)120);
   int goon = (int)hmap_get(hmap, "goon");
   Assert(goon == 5, "insert and get");
   hmap_free(&hmap);
   Assert(hmap == NULL, "freeing hmap");
}
