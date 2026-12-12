#include "bst.h"
#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>
#include <stdint.h>
#include <stddef.h>

static BSTdugum* dugumOlustur(uint32_t key){
    BSTdugum* yeniDugum = (BSTdugum*)malloc(sizeof(BSTdugum));
    if(yeniDugum == NULL){
        return NULL;
    }
    yeniDugum->key = key;
    yeniDugum->sol = NULL;
    yeniDugum->sag = NULL;
    return yeniDugum;
}




BST* bstOlustur(){
    BST* agac = (BST*)malloc(sizeof(BST));
    if(agac == NULL){
        return NULL;
    }
    agac->kok = NULL;
    return agac;
}




void bstEkle(BST* agac, uint32_t key){
    if(agac == NULL){
        return;
    }
    
    BSTdugum* yeniDugum = dugumOlustur(key);
    
    if(yeniDugum == NULL){
        return;
    }

    if(agac->kok == NULL){
        agac->kok = yeniDugum;
        return;
    }

    BSTdugum* mevcut = agac->kok;
    BSTdugum* ebeveyn = NULL;
    
    while (mevcut != NULL) {
        ebeveyn = mevcut;
        if (key < mevcut->key) {
            mevcut = mevcut->sol;
        } else if (key > mevcut->key) {
            mevcut = mevcut->sag;
        } else {
            free(yeniDugum);
            return; 
        }
    }
    
    if(key < ebeveyn->key){
        ebeveyn->sol = yeniDugum;
    } else {
        ebeveyn->sag = yeniDugum;
    }
}




bool bstAra(const BST* agac, uint32_t key){
    if(agac == NULL || agac->kok == NULL){
        return false;
    }
    const BSTdugum* mevcut = agac->kok;
    while(mevcut != NULL){
        if(key == mevcut->key){
            return true;
        } else if(key < mevcut->key){
            mevcut = mevcut->sol;
        } else{
            mevcut = mevcut->sag;
        }
        
        }
        return false;
}




int bstYukseklik(const BST* agac) {
    if (agac == NULL || agac->kok == NULL)
        return -1;

    size_t kapasite = 64;
    const BSTdugum** kuyruk = (const BSTdugum**)malloc(sizeof(const BSTdugum*) * kapasite);
    if (kuyruk == NULL)
        return -1;

    size_t bas = 0;
    size_t son = 0;
    kuyruk[son++] = agac->kok;

    int yukseklik = -1;

    while (bas < son) {
        size_t seviyeBoyutu = son - bas;
        yukseklik++;

        for (size_t i = 0; i < seviyeBoyutu; i++) {
            const BSTdugum* mevcut = kuyruk[bas++];

            if (son + 2 > kapasite) {
                kapasite *= 2;
                const BSTdugum** yeniKuyruk = (const BSTdugum**)realloc(kuyruk, sizeof(const BSTdugum*) * kapasite);
                if (yeniKuyruk == NULL) {
                    free(kuyruk);
                    return -1;
                }
                kuyruk = yeniKuyruk;
            }

            if (mevcut->sol != NULL)
                kuyruk[son++] = mevcut->sol;
            if (mevcut->sag != NULL)
                kuyruk[son++] = mevcut->sag;
        }
    }

    free(kuyruk);
    return yukseklik;
}




void bstYokEt(BST* agac){
    if(agac == NULL)
        return;
    
    if(agac->kok != NULL){
        size_t kapasite = 64;
        BSTdugum** yigin = (BSTdugum**)malloc(sizeof(BSTdugum*) * kapasite);
        if(yigin == NULL){
            free(agac);
            return;
        }
        
        size_t tepe = 0;
        yigin[tepe++] = agac->kok;

        while(tepe > 0){
            BSTdugum* mevcut = yigin[--tepe];
            if(tepe + 2 > kapasite){
                kapasite *= 2;
                BSTdugum** yeniYigin = (BSTdugum**)realloc(yigin, sizeof(BSTdugum*) * kapasite);
                if(yeniYigin == NULL){
                    free(yigin);
                    return;
                }
                yigin = yeniYigin;
            }
            if(mevcut->sol != NULL){
                yigin[tepe++] = mevcut->sol;
            }
            if(mevcut->sag != NULL){
                yigin[tepe++] = mevcut->sag;
            }
            free(mevcut);
        }
            free(yigin);
        }
            free(agac);        
        }