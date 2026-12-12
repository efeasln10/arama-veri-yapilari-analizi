#include "hash_tablosu.h"
#include <stdlib.h>

static size_t hashIndeksi(uint32_t key, size_t kapasite) {
    uint32_t h = key;
    h ^= h >> 16;              // Sıralı girdi testlerinde kümelenmeyi önlemek için
    h *= 0x85ebca6bU;
    h ^= h >> 13;
    h *= 0xc2b2ae35U;
    h ^= h >> 16;
    return (size_t)(h % kapasite);
}


static HashDugum* dugumOlustur(uint32_t key) {
    HashDugum* yeniDugum = (HashDugum*)malloc(sizeof(HashDugum));
    if (yeniDugum == NULL) {
        return NULL;
    }
    yeniDugum->key = key;
    yeniDugum->sonraki = NULL;
    return yeniDugum;
}

HashTablosu* hashOlustur(size_t baslangicBoyutu) {
    if(baslangicBoyutu == 0) {
        baslangicBoyutu = 16; 
    }
    
    HashTablosu* hashTablo = (HashTablosu*)malloc(sizeof(HashTablosu));
    if (hashTablo == NULL) {
        return NULL;
    }

    hashTablo->tablo = (HashDugum**)calloc(baslangicBoyutu, sizeof(HashDugum*));
    if (hashTablo->tablo == NULL) {
        free(hashTablo);
        return NULL;
    }

    hashTablo->kapasite = baslangicBoyutu;
    hashTablo->elemanSayisi = 0;
    return hashTablo;
}


static void yenidenBoyutlandir(HashTablosu* hashTablo){
    size_t yeniKapasite = hashTablo->kapasite*2;
    HashDugum** yeniTablo = (HashDugum**)calloc(yeniKapasite, sizeof(HashDugum*));
    if(yeniTablo == NULL){
        return;
    }
    for(size_t i=0; i<hashTablo->kapasite; i++){
        HashDugum* mevcut = hashTablo->tablo[i];
        while(mevcut != NULL){
            HashDugum* sonraki = mevcut->sonraki;
            size_t yeniIndeks = hashIndeksi(mevcut->key, yeniKapasite);
            mevcut->sonraki = yeniTablo[yeniIndeks];
            yeniTablo[yeniIndeks] = mevcut;
            mevcut = sonraki;
        }
    }

    free(hashTablo->tablo);
    hashTablo->tablo = yeniTablo;
    hashTablo->kapasite = yeniKapasite;
}


void hashEkle(HashTablosu* hashTablo, uint32_t key){
    if(hashTablo == NULL){
        return;
    }
   
    size_t indeks = hashIndeksi(key, hashTablo->kapasite);
    HashDugum* mevcut = hashTablo->tablo[indeks];
    while(mevcut != NULL){
        if(mevcut->key == key){
            return; 
        }
        mevcut = mevcut->sonraki;
    }
    HashDugum* yeniDugum = dugumOlustur(key);
    if(yeniDugum == NULL){
        return;
    }
    yeniDugum->sonraki = hashTablo->tablo[indeks];
    hashTablo->tablo[indeks] = yeniDugum;
    hashTablo->elemanSayisi++;

    if((double)hashTablo->elemanSayisi / hashTablo->kapasite > 0.75){
        yenidenBoyutlandir(hashTablo);
    }
}



bool hashAra(const HashTablosu* hashTablo, uint32_t key){
    if(hashTablo == NULL || hashTablo->tablo == NULL){
        return false;
    }
    size_t indeks = hashIndeksi(key, hashTablo->kapasite);
    const HashDugum* mevcut = hashTablo->tablo[indeks];
    while(mevcut != NULL){
        if(mevcut->key == key){
            return true;
        }
        mevcut = mevcut->sonraki;
    }
    return false;
}


void hashYokEt(HashTablosu* hashTablo){
    if(hashTablo == NULL){
        return;
    }
    for(size_t i=0; i<hashTablo->kapasite; i++){
        HashDugum* mevcut = hashTablo->tablo[i];
        while(mevcut != NULL){
            HashDugum* sonraki = mevcut->sonraki;
            free(mevcut);
            mevcut = sonraki;
        }
    }
    free(hashTablo->tablo);
    free(hashTablo);
}