#ifndef HASH_TABLOSU_H
#define HASH_TABLOSU_H

#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef struct HashDugum{
    uint32_t key;
    struct HashDugum* sonraki;
} HashDugum;

typedef struct HashTablosu{
      HashDugum** tablo;
      size_t kapasite;
      size_t elemanSayisi;
} HashTablosu;

HashTablosu* hashOlustur(size_t baslangicBoyutu);
void hashEkle(HashTablosu* tablo, uint32_t key);
bool hashAra(const HashTablosu* tablo, uint32_t key);
void hashYokEt(HashTablosu* tablo);

#ifdef __cplusplus
}
#endif
#endif