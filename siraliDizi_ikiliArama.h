#ifndef SIRALIDIZI_IKILIARAMA_H
#define SIRALIDIZI_IKILIARAMA_H

#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>

#ifdef __cplusplus
extern "C" {
    #endif

typedef struct {
    uint32_t* data;
    size_t size;
} SiraliDizi;

SiraliDizi* siraliDiziOlustur(const uint32_t* keys, size_t size);
bool siraliDiziIkiliArama(const SiraliDizi* dizi, uint32_t key);
void siraliDiziYokEt(SiraliDizi* dizi);


#ifdef __cplusplus
}    
#endif

#endif