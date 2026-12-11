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