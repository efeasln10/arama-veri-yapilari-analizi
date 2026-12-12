#include "siraliDizi_ikiliArama.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static int compare(const void *a, const void *b){
    const uint32_t *sayi1 = (const uint32_t *)a;
    const uint32_t *sayi2 = (const uint32_t *)b;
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
    if (dizi == NULL)
        return NULL;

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

bool siraliDiziIkiliArama(const SiraliDizi* dizi, uint32_t key){
    if(dizi == NULL || dizi->data == NULL || dizi->size == 0)
        return false;

    size_t sol = 0;
    size_t sag = dizi->size - 1;

    while (sol <= sag){

        size_t orta = sol + (sag - sol) / 2;

        if(dizi->data[orta] == key)
            return true;
        else if(dizi->data[orta] < key)
            sol = orta + 1;
        else{
            if(orta == 0)
                break;
            sag = orta - 1;
    }
}
    return false;
}

void siraliDiziYokEt(SiraliDizi* dizi){
    if(dizi != NULL){
        free(dizi->data);
        free(dizi);
    }
}