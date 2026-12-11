#include "siraliDizi_ikiliArama.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static int compare(const void *a, const void *b){
    uint32_t *sayi1 = (uint32_t *)a;
    uint32_t *sayi2 = (uint32_t *)b;
    if (*sayi1 < *sayi2)
        return -1;
    if (*sayi1 > *sayi2)
        return 1; 
    
    return 0;
}

SiraliDizi *siraliDiziOlustur(const uint32_t* keys, size_t size){
    
    if (keys == NULL || size == 0)
        return NULL;
    
    SiraliDizi *dizi = (SiraliDizi *)malloc(sizeof(SiraliDizi));
    dizi->data = (uint32_t *)malloc(size * sizeof(uint32_t));
    if (dizi->data == NULL) {
        free(dizi);
        return NULL;
    }

    memcpy(dizi->data, keys, size * sizeof(uint32_t));
    qsort(dizi->data, size, sizeof(uint32_t), compare);

    dizi->size = size;
    return dizi;
}