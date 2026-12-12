#include "avl.h"
#include <stdlib.h>

static int dugumYukseklik(const AVLdugum* dugum){
    if(dugum == NULL){
        return -1;
    }
    return dugum->yukseklik;
}


static int maks(int a, int b){
    return (a > b) ? a : b;
}


static int dengeFaktoru(const AVLdugum* dugum){
    if(dugum == NULL){
        return 0;
    }
    return dugumYukseklik(dugum->sol) - dugumYukseklik(dugum->sag);
}


static AVLdugum* dugumOlustur(uint32_t key){
    AVLdugum* yeniDugum = (AVLdugum*)malloc(sizeof(AVLdugum));
    if(yeniDugum == NULL){
        return NULL;
    }
    yeniDugum->key = key;
    yeniDugum->yukseklik = 0;
    yeniDugum->sol = NULL;
    yeniDugum->sag = NULL;
    return yeniDugum;
}


AVL* avlOlustur(){
    AVL* agac = (AVL*)malloc(sizeof(AVL));
    if(agac == NULL){
        return NULL;
    }
    agac->kok = NULL;
    return agac;
}


static AVLdugum* sagaDondur(AVLdugum* y){
    AVLdugum* x = y->sol;
    AVLdugum* T2 = x->sag;

    x->sag = y;
    y->sol = T2;
    
    y->yukseklik = maks(dugumYukseklik(y->sol), dugumYukseklik(y->sag)) + 1;
    x->yukseklik = maks(dugumYukseklik(x->sol), dugumYukseklik(x->sag)) + 1;
    
    return x;
}


static AVLdugum* solaDondur(AVLdugum* x){
    AVLdugum* y = x->sag;
    AVLdugum* T2 = y->sol;

    y->sol = x;
    x->sag = T2;

    x->yukseklik = maks(dugumYukseklik(x->sol), dugumYukseklik(x->sag)) + 1;
    y->yukseklik = maks(dugumYukseklik(y->sol), dugumYukseklik(y->sag)) + 1;

    return y;
}
