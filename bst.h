#ifndef BST_H
#define BST_H

#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>

#ifdef __cplusplus
extern "C" {
    #endif

typedef struct BSTdugum{
    uint32_t key;
    struct BSTdugum* sol;
    struct BSTdugum* sag;
}BSTdugum;

typedef struct BST{
    BSTdugum* kok;
}BST;

BST* bstOlustur();
void bstEkle(BST* agac, uint32_t key);
bool bstAra(const BST* agac, uint32_t key);
int bstYukseklik(const BST* agac);
void bstYokEt(BST* agac);


#ifdef __cplusplus
}

#endif
#endif