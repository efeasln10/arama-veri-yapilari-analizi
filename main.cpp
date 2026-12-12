#include <iostream>
#include <fstream>
#include <vector>
#include <random>
#include <chrono>
#include <iomanip>
#include <cstdint>

#include "siraliDizi_ikiliArama.h"
#include "bst.h"
#include "avl.h"
#include "hash_tablosu.h"

static std::vector<uint32_t> veriUret(size_t n, bool siraliMi, std::mt19937& rng){
    std::vector<uint32_t> veriler(n);

    if(siraliMi){
        for(size_t i=0; i<n; ++i){
            veriler[i] = static_cast<uint32_t>(i);
        }
    } else{
        std::uniform_int_distribution<uint32_t> dagilim(0, UINT32_MAX);
        for(size_t i=0; i<n; ++i){
            veriler[i] = dagilim(rng);
        }
    }
    return veriler;
}

static std::vector<uint32_t> sorguUret(const std::vector<uint32_t>& veriler, size_t sorguSayisi, std::mt19937& rng) {
    std::vector<uint32_t> sorgular(sorguSayisi);
    std::uniform_int_distribution<size_t> indeksDagilimi(0, veriler.size() - 1);
    std::uniform_int_distribution<uint32_t> rastgeleDagilim(0, UINT32_MAX);

    for (size_t i = 0; i < sorguSayisi; ++i) {
        if (i % 2 == 0) {
            sorgular[i] = veriler[indeksDagilimi(rng)];
        } else {
            sorgular[i] = rastgeleDagilim(rng);
        }
    }
    return sorgular;
}


int main() {
    std::mt19937 rng(42);
    const std::vector<size_t> boyutlar = {1000, 10000, 50000, 100000, 200000};
    const size_t SORGU_SAYISI = 100000;

    std::ofstream csv("sonuclar.csv");
    csv << "Dagilim,N,SD_Kurulum_ms,BST_Kurulum_ms,AVL_Kurulum_ms,HT_Kurulum_ms,"
        << "SD_Arama_ns,BST_Arama_ns,AVL_Arama_ns,HT_Arama_ns,BST_Yukseklik,AVL_Yukseklik\n";

    std::cout << std::fixed << std::setprecision(2);
    std::cout << "Dagilim  | N       | Kurulum (ms) [SD / BST / AVL / HT]       | Arama (ns) [SD / BST / AVL / HT]         | Yukseklik [BST / AVL]\n";
    std::cout << "-------------------------------------------------------------------------------------------------------------------------------\n";

    // Derleyicinin arama döngülerini optimize edip silmesini engellemek için sayaç
    volatile size_t toplamBulunan = 0;

    for (bool siraliMi : {false, true}) {
        std::string dagilimAdi = siraliMi ? "Sirali" : "Rastgele";

        for (size_t n : boyutlar) {
            std::vector<uint32_t> veriler = veriUret(n, siraliMi, rng);
            std::vector<uint32_t> sorgular = sorguUret(veriler, SORGU_SAYISI, rng);

            // 1. SIRALI DIZI + IKILI ARAMA
            auto t1 = std::chrono::steady_clock::now();
            SiraliDizi* sd = siraliDiziOlustur(veriler.data(), veriler.size());
            auto t2 = std::chrono::steady_clock::now();
            double sdKurulumMs = std::chrono::duration<double, std::milli>(t2 - t1).count();

            size_t bulunan = 0;
            t1 = std::chrono::steady_clock::now();
            for (uint32_t q : sorgular) {
                if (siraliDiziIkiliArama(sd, q)) bulunan++;
            }
            t2 = std::chrono::steady_clock::now();
            double sdAramaNs = std::chrono::duration<double, std::nano>(t2 - t1).count() / SORGU_SAYISI;
            toplamBulunan += bulunan;

            // 2. BINARY SEARCH TREE (BST)
            t1 = std::chrono::steady_clock::now();
            BST* bst = bstOlustur();
            for (uint32_t x : veriler) {
                bstEkle(bst, x);
            }
            t2 = std::chrono::steady_clock::now();
            double bstKurulumMs = std::chrono::duration<double, std::milli>(t2 - t1).count();

            bulunan = 0;
            t1 = std::chrono::steady_clock::now();
            for (uint32_t q : sorgular) {
                if (bstAra(bst, q)) bulunan++;
            }
            t2 = std::chrono::steady_clock::now();
            double bstAramaNs = std::chrono::duration<double, std::nano>(t2 - t1).count() / SORGU_SAYISI;
            toplamBulunan += bulunan;
            int bstH = bstYukseklik(bst);

            // 3. AVL AGACI
            t1 = std::chrono::steady_clock::now();
            AVL* avl = avlOlustur();
            for (uint32_t x : veriler) {
                avlEkle(avl, x);
            }
            t2 = std::chrono::steady_clock::now();
            double avlKurulumMs = std::chrono::duration<double, std::milli>(t2 - t1).count();

            bulunan = 0;
            t1 = std::chrono::steady_clock::now();
            for (uint32_t q : sorgular) {
                if (avlAra(avl, q)) bulunan++;
            }
            t2 = std::chrono::steady_clock::now();
            double avlAramaNs = std::chrono::duration<double, std::nano>(t2 - t1).count() / SORGU_SAYISI;
            toplamBulunan += bulunan;
            int avlH = avlYukseklik(avl);

            // 4. HASH TABLOSU (AYRI ZINCIRLEME)
            t1 = std::chrono::steady_clock::now();
            HashTablosu* ht = hashOlustur(16);
            for (uint32_t x : veriler) {
                hashEkle(ht, x);
            }
            t2 = std::chrono::steady_clock::now();
            double htKurulumMs = std::chrono::duration<double, std::milli>(t2 - t1).count();

            bulunan = 0;
            t1 = std::chrono::steady_clock::now();
            for (uint32_t q : sorgular) {
                if (hashAra(ht, q)) bulunan++;
            }
            t2 = std::chrono::steady_clock::now();
            double htAramaNs = std::chrono::duration<double, std::nano>(t2 - t1).count() / SORGU_SAYISI;
            toplamBulunan += bulunan;

            // Terminal ve CSV ciktisi
            std::cout << std::left << std::setw(8) << dagilimAdi << " | "
                      << std::setw(7) << n << " | "
                      << std::setw(8) << sdKurulumMs << " / "
                      << std::setw(8) << bstKurulumMs << " / "
                      << std::setw(8) << avlKurulumMs << " / "
                      << std::setw(8) << htKurulumMs << " | "
                      << std::setw(8) << sdAramaNs << " / "
                      << std::setw(8) << bstAramaNs << " / "
                      << std::setw(8) << avlAramaNs << " / "
                      << std::setw(8) << htAramaNs << " | "
                      << std::setw(7) << bstH << " / " << avlH << "\n";

            csv << dagilimAdi << "," << n << ","
                << sdKurulumMs << "," << bstKurulumMs << "," << avlKurulumMs << "," << htKurulumMs << ","
                << sdAramaNs << "," << bstAramaNs << "," << avlAramaNs << "," << htAramaNs << ","
                << bstH << "," << avlH << "\n";

            // Bellek temizligi
            siraliDiziYokEt(sd);
            bstYokEt(bst);
            avlYokEt(avl);
            hashYokEt(ht);
        }
    }

    csv.close();
    std::cout << "\nDeney tamamlandi. Sonuclar 'sonuclar.csv' dosyasina kaydedildi. (Kontrol sayaci: " << toplamBulunan << ")\n";
    return 0;
}