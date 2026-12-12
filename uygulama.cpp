#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <random>
#include <chrono>
#include <iomanip>
#include <cstdint>

#include "siraliDizi_ikiliArama.h"
#include "bst.h"
#include "avl.h"
#include "hash_tablosu.h"

// Metin anahtarini 32-bit isaretsiz tamsayiya donusturen FNV-1a hash fonksiyonu
static uint32_t fnv1a32(const std::string& metin) {
    uint32_t hash = 2166136261U;
    for (unsigned char c : metin) {
        hash ^= static_cast<uint32_t>(c);
        hash *= 16777619U;
    }
    return hash;
}

int main() {
    const std::string dosyaAdi = "words_alpha.txt"; // ~370.105 benzersiz Ingilizce sozcuk
    std::ifstream dosya(dosyaAdi);
    if (!dosya.is_open()) {
        std::cerr << "HATA: '" << dosyaAdi << "' bulunamadi!\n"
                  << "Indirmek icin: curl -L -o words_alpha.txt https://raw.githubusercontent.com/dwyl/english-words/master/words_alpha.txt\n";
        return 1;
    }

    std::vector<std::string> kelimeler;
    std::vector<uint32_t> anahtarlar;
    std::string satir;

    while (std::getline(dosya, satir)) {
        if (!satir.empty() && satir.back() == '\r') {
            satir.pop_back();
        }
        if (!satir.empty()) {
            kelimeler.push_back(satir);
            anahtarlar.push_back(fnv1a32(satir));
        }
    }
    dosya.close();

    std::cout << "Yuklenen toplam kayit sayisi: " << anahtarlar.size() << "\n";
    if (anahtarlar.size() < 100000) {
        std::cerr << "UYARI: Veri kumesi en az 100.000 kayit icermelidir!\n";
        return 1;
    }

    // 10.000 arama sorgusu hazirla (%50 sozlukte mevcut, %50 sozlukte olmayan uretilmis kelime)
    const size_t SORGU_SAYISI = 10000;
    std::mt19937 rng(42);
    std::uniform_int_distribution<size_t> indeksDagilim(0, kelimeler.size() - 1);
    std::vector<uint32_t> sorguAnahtarlari(SORGU_SAYISI);

    for (size_t i = 0; i < SORGU_SAYISI; ++i) {
        if (i % 2 == 0) {
            sorguAnahtarlari[i] = anahtarlar[indeksDagilim(rng)];
        } else {
            sorguAnahtarlari[i] = fnv1a32(kelimeler[indeksDagilim(rng)] + "_yok_" + std::to_string(i));
        }
    }

    volatile size_t bulunanSayac = 0;

    // 1. Sirali Dizi
    auto t1 = std::chrono::steady_clock::now();
    SiraliDizi* sd = siraliDiziOlustur(anahtarlar.data(), anahtarlar.size());
    auto t2 = std::chrono::steady_clock::now();
    double sdKurMs = std::chrono::duration<double, std::milli>(t2 - t1).count();

    size_t bulunan = 0;
    t1 = std::chrono::steady_clock::now();
    for (uint32_t q : sorguAnahtarlari) if (siraliDiziIkiliArama(sd, q)) bulunan++;
    t2 = std::chrono::steady_clock::now();
    double sdAraNs = std::chrono::duration<double, std::nano>(t2 - t1).count() / SORGU_SAYISI;
    bulunanSayac += bulunan;

    // 2. BST
    t1 = std::chrono::steady_clock::now();
    BST* bst = bstOlustur();
    for (uint32_t k : anahtarlar) bstEkle(bst, k);
    t2 = std::chrono::steady_clock::now();
    double bstKurMs = std::chrono::duration<double, std::milli>(t2 - t1).count();

    bulunan = 0;
    t1 = std::chrono::steady_clock::now();
    for (uint32_t q : sorguAnahtarlari) if (bstAra(bst, q)) bulunan++;
    t2 = std::chrono::steady_clock::now();
    double bstAraNs = std::chrono::duration<double, std::nano>(t2 - t1).count() / SORGU_SAYISI;
    bulunanSayac += bulunan;

    // 3. AVL
    t1 = std::chrono::steady_clock::now();
    AVL* avl = avlOlustur();
    for (uint32_t k : anahtarlar) avlEkle(avl, k);
    t2 = std::chrono::steady_clock::now();
    double avlKurMs = std::chrono::duration<double, std::milli>(t2 - t1).count();

    bulunan = 0;
    t1 = std::chrono::steady_clock::now();
    for (uint32_t q : sorguAnahtarlari) if (avlAra(avl, q)) bulunan++;
    t2 = std::chrono::steady_clock::now();
    double avlAraNs = std::chrono::duration<double, std::nano>(t2 - t1).count() / SORGU_SAYISI;
    bulunanSayac += bulunan;

    // 4. Hash Tablosu
    t1 = std::chrono::steady_clock::now();
    HashTablosu* ht = hashOlustur(16);
    for (uint32_t k : anahtarlar) hashEkle(ht, k);
    t2 = std::chrono::steady_clock::now();
    double htKurMs = std::chrono::duration<double, std::milli>(t2 - t1).count();

    bulunan = 0;
    t1 = std::chrono::steady_clock::now();
    for (uint32_t q : sorguAnahtarlari) if (hashAra(ht, q)) bulunan++;
    t2 = std::chrono::steady_clock::now();
    double htAraNs = std::chrono::duration<double, std::nano>(t2 - t1).count() / SORGU_SAYISI;
    bulunanSayac += bulunan;

    std::cout << std::fixed << std::setprecision(2);
    std::cout << "\nVeri Yapisi   | Kurulum (ms) | Ort. Arama (ns) | Yukseklik\n";
    std::cout << "-----------------------------------------------------------\n";
    std::cout << "Sirali Dizi   | " << std::setw(12) << sdKurMs  << " | " << std::setw(15) << sdAraNs  << " | -\n";
    std::cout << "BST           | " << std::setw(12) << bstKurMs << " | " << std::setw(15) << bstAraNs << " | " << bstYukseklik(bst) << "\n";
    std::cout << "AVL Agaci     | " << std::setw(12) << avlKurMs << " | " << std::setw(15) << avlAraNs << " | " << avlYukseklik(avl) << "\n";
    std::cout << "Hash Tablosu  | " << std::setw(12) << htKurMs  << " | " << std::setw(15) << htAraNs  << " | -\n";
    std::cout << "\nSorgu Sayisi: " << SORGU_SAYISI << " | Toplam Eslesme Kontrolu: " << bulunanSayac << "\n";

    siraliDiziYokEt(sd);
    bstYokEt(bst);
    avlYokEt(avl);
    hashYokEt(ht);
    return 0;
}