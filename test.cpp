#include <iostream>
#include <cstdlib>
#include <vector>
#include <unordered_set>
#include <random>
#include <cmath>

#include "siraliDizi_ikiliArama.h"
#include "bst.h"
#include "avl.h"
#include "hash_tablosu.h"

static int avlDengeKontrol(const AVLdugum* dugum, bool& gecerli){
    if(dugum == nullptr){
        return -1;
    }

    int solYukseklik = avlDengeKontrol(dugum->sol, gecerli);
    int sagYukseklik = avlDengeKontrol(dugum->sag, gecerli);

    int gercekYukseklik = 1 + (solYukseklik > sagYukseklik ? solYukseklik : sagYukseklik);

    if (dugum->yukseklik != gercekYukseklik) {
        std::cerr << "HATA: AVL dugum yuksekligi tutarsiz! Anahtar: " << dugum->key
                  << " | Kayitli: " << dugum->yukseklik
                  << " | Gercek: " << gercekYukseklik << "\n";
        gecerli = false;
    }

    if (std::abs(solYukseklik - sagYukseklik) > 1) {
        std::cerr << "HATA: AVL denge kosulu bozuldu! Anahtar: " << dugum->key
                  << " | Denge farki: " << (solYukseklik - sagYukseklik) << "\n";
        gecerli = false;
    }

    return gercekYukseklik;
}



int main(){

    std::mt19937 rng(42);
    std::uniform_int_distribution<size_t> boyutDagilim(10, 2000);

    const int KUME_SAYISI = 50;

    for(int kume = 1; kume <= KUME_SAYISI; ++kume){
        size_t n = boyutDagilim(rng);
        uint32_t ustSinir = (kume <= 25) ? static_cast<uint32_t>(n / 2 + 5) : 100000000U;
        std::uniform_int_distribution<uint32_t> anahtarDagilim(0, ustSinir);
        
        std::vector<uint32_t> veriler(n);
        std::unordered_set<uint32_t> referansKume;
        
        BST* bst = bstOlustur();
        AVL* avl = avlOlustur();
        HashTablosu* hashTablo = hashOlustur(16);

        for(size_t i = 0; i<n; ++i){
            uint32_t key = anahtarDagilim(rng);
            veriler[i] = key;

            referansKume.insert(key);
            bstEkle(bst, key);
            avlEkle(avl, key);
            hashEkle(hashTablo, key);
        }

        SiraliDizi* sirali_dizi = siraliDiziOlustur(veriler.data(), veriler.size());

        bool avlGecerli = true;
        avlDengeKontrol(avl->kok, avlGecerli);
        if(!avlGecerli){
            std::cerr << "Kume" << kume << " icin AVL denge kontrolu basarisiz!\n";
            return 1;
        }

        for(size_t i=0; i<n*2; i++){
            uint32_t sorgu = (i<n) ? veriler[i] : anahtarDagilim(rng);

            bool beklenen = (referansKume.find(sorgu) != referansKume.end());
            bool sdSonuc = siraliDiziIkiliArama(sirali_dizi, sorgu);
            bool bstSonuc = bstAra(bst, sorgu);
            bool avlSonuc = avlAra(avl, sorgu);
            bool htSonuc = hashAra(hashTablo, sorgu);

            if(sdSonuc != beklenen || bstSonuc != beklenen || avlSonuc != beklenen || htSonuc != beklenen){

            std::cerr << "UYUSMAZLIK! Kume: " << kume << " | Sorgu: " << sorgu
                          << " | Beklenen: " << beklenen
                          << " | SD: " << sdSonuc << " BST: " << bstSonuc
                          << " AVL: " << avlSonuc << " HT: " << htSonuc << "\n";
                return 1;    
            }

        }

        siraliDiziYokEt(sirali_dizi);
        bstYokEt(bst);
        avlYokEt(avl);
        hashYokEt(hashTablo);
    }
    std::cout << "Test Basarili!\n";
    return 0;

}


