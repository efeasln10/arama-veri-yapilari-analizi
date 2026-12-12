#ifndef AVL_H
#define AVL_H
#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>

#ifdef __cplusplus
extern "C" {
    #endif
    
    typedef struct AVLdugum{
        uint32_t key;
        int yukseklik;
        struct AVLdugum* sol;
        struct AVLdugum* sag;
    } AVLdugum;

    typedef struct AVL{
        AVLdugum* kok;
    } AVL;

    AVL* avlOlustur();
    void avlEkle(AVL* agac, uint32_t key);
    bool avlAra(const AVL* agac, uint32_t key);
    int avlYukseklik(const AVL* agac);
    void avlYokEt(AVL* agac);

#ifdef __cplusplus    
}


#endif
#endif