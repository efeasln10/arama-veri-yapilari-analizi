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



static AVLdugum* ekleYardimci(AVLdugum* dugum, uint32_t key){
    if(dugum == NULL){
        return dugumOlustur(key);
    }

    if(key < dugum->key){
        dugum->sol = ekleYardimci(dugum->sol, key);
    } else if(key > dugum->key){
        dugum->sag = ekleYardimci(dugum->sag, key);
    } else{
        return dugum;
    }
    dugum->yukseklik = 1 + maks(dugumYukseklik(dugum->sol), dugumYukseklik(dugum->sag));
    int denge = dengeFaktoru(dugum);

    if(denge > 1 && key < dugum->sol->key){
        return sagaDondur(dugum);
    }
    if(denge < -1 && key > dugum->sag->key){
        return solaDondur(dugum);
    }
    if(denge > 1 && key > dugum->sol->key){
        dugum->sol = solaDondur(dugum->sol);
        return sagaDondur(dugum);
    }
    if(denge < -1 && key < dugum->sag->key){
        dugum->sag = sagaDondur(dugum->sag);
        return solaDondur(dugum);
    }
    return dugum;    
}


void avlEkle(AVL* agac, uint32_t key){
    if(agac == NULL){
        return;
    }
    agac->kok = ekleYardimci(agac->kok, key);
}



bool avlAra(const AVL* agac, uint32_t key){
    if(agac == NULL || agac->kok == NULL){
        return false;
    }
    const AVLdugum* mevcut = agac->kok;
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



int avlYukseklik(const AVL* agac){
    if(agac == NULL || agac->kok == NULL){
        return -1;
    }
    return dugumYukseklik(agac->kok);
}


void yokEtYardimci(AVLdugum* dugum){
    if(dugum == NULL)
        return;

    yokEtYardimci(dugum->sol);
    yokEtYardimci(dugum->sag);
    free(dugum);    
}


void avlYokEt(AVL* agac){
    if(agac == NULL)
        return;

    yokEtYardimci(agac->kok);
    free(agac);    
}

