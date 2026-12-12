#include <iostream>
#include <fstream>
#include <vector>
#include <random>
#include <chrono>
#include <iomanip>
#include <cstdint>
#include <cmath>

#include "siraliDizi_ikiliArama.h"
#include "bst.h"
#include "avl.h"
#include "hash_tablosu.h"

static std::vector<uint32_t> veriUret(size_t n, bool siraliMi, std::mt19937& rng) {
    std::vector<uint32_t> veriler(n);
    if (siraliMi) {
        for (size_t i = 0; i < n; ++i) {
            veriler[i] = static_cast<uint32_t>(i);
        }
    } else {
        std::uniform_int_distribution<uint32_t> dagilim(0, UINT32_MAX);
        for (size_t i = 0; i < n; ++i) {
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
    const std::vector<size_t> rastgeleBoyutlar = {1000, 5000, 10000, 50000, 100000, 500000, 1000000};
    const std::vector<size_t> siraliBoyutlar   = {1000, 5000, 10000, 20000, 50000, 100000, 500000, 1000000};
    const size_t SORGU_SAYISI = 100000;
    const int TEKRAR_SAYISI = 5;

    std::ofstream csv("sonuclar_5tekrar.csv");
    csv << "Dagilim,N,SD_Kurulum_ms,BST_Kurulum_ms,AVL_Kurulum_ms,HT_Kurulum_ms,"
        << "SD_Arama_ns,BST_Arama_ns,AVL_Arama_ns,HT_Arama_ns,BST_Yukseklik,AVL_Yukseklik\n";

    std::ofstream oranCsv("oranlar.csv");
    oranCsv << "Dagilim,N,"
            << "BST_Kurulum_bolu_N2_ns,BST_Kurulum_bolu_NlogN_ns,"
            << "AVL_Kurulum_bolu_NlogN_ns,HT_Kurulum_bolu_N_ns,"
            << "SD_Arama_bolu_logN_ns,AVL_Arama_bolu_logN_ns,HT_Arama_ns\n";

    std::cout << std::fixed << std::setprecision(2);
    volatile size_t toplamBulunan = 0;

    for (bool siraliMi : {false, true}) {
        std::string dagilimAdi = siraliMi ? "Sirali" : "Rastgele";
        const auto& boyutlar = siraliMi ? siraliBoyutlar : rastgeleBoyutlar;

        std::cout << "\n=== " << dagilimAdi << " Girdi (5 Tekrar Ortalamasi) ===\n";
        std::cout << "N       | Kurulum (ms) [SD / BST / AVL / HT]          | Arama (ns) [SD / BST / AVL / HT]         | Yukseklik [BST / AVL]\n";
        std::cout << "--------------------------------------------------------------------------------------------------------------------------\n";

        for (size_t n : boyutlar) {
            bool bstAktif = (!siraliMi || n <= 20000); // Sirali eklemede BST ust siniri 20.000

            double topSdKur = 0, topBstKur = 0, topAvlKur = 0, topHtKur = 0;
            double topSdAra = 0, topBstAra = 0, topAvlAra = 0, topHtAra = 0;
            double topBstH = 0, topAvlH = 0;

            for (int tekrar = 0; tekrar < TEKRAR_SAYISI; ++tekrar) {
                std::mt19937 rng(42 + tekrar * 100);
                std::vector<uint32_t> veriler = veriUret(n, siraliMi, rng);
                std::vector<uint32_t> sorgular = sorguUret(veriler, SORGU_SAYISI, rng);

                // 1. SIRALI DIZI + IKILI ARAMA
                auto t1 = std::chrono::steady_clock::now();
                SiraliDizi* sd = siraliDiziOlustur(veriler.data(), veriler.size());
                auto t2 = std::chrono::steady_clock::now();
                topSdKur += std::chrono::duration<double, std::milli>(t2 - t1).count();

                size_t bulunan = 0;
                t1 = std::chrono::steady_clock::now();
                for (uint32_t q : sorgular) {
                    if (siraliDiziIkiliArama(sd, q)) bulunan++;
                }
                t2 = std::chrono::steady_clock::now();
                topSdAra += std::chrono::duration<double, std::nano>(t2 - t1).count() / SORGU_SAYISI;
                toplamBulunan += bulunan;
                siraliDiziYokEt(sd);

                // 2. BINARY SEARCH TREE (BST)
                if (bstAktif) {
                    t1 = std::chrono::steady_clock::now();
                    BST* bst = bstOlustur();
                    for (uint32_t x : veriler) {
                        bstEkle(bst, x);
                    }
                    t2 = std::chrono::steady_clock::now();
                    topBstKur += std::chrono::duration<double, std::milli>(t2 - t1).count();

                    bulunan = 0;
                    t1 = std::chrono::steady_clock::now();
                    for (uint32_t q : sorgular) {
                        if (bstAra(bst, q)) bulunan++;
                    }
                    t2 = std::chrono::steady_clock::now();
                    topBstAra += std::chrono::duration<double, std::nano>(t2 - t1).count() / SORGU_SAYISI;
                    toplamBulunan += bulunan;
                    topBstH += bstYukseklik(bst);
                    bstYokEt(bst);
                }

                // 3. AVL AGACI
                t1 = std::chrono::steady_clock::now();
                AVL* avl = avlOlustur();
                for (uint32_t x : veriler) {
                    avlEkle(avl, x);
                }
                t2 = std::chrono::steady_clock::now();
                topAvlKur += std::chrono::duration<double, std::milli>(t2 - t1).count();

                bulunan = 0;
                t1 = std::chrono::steady_clock::now();
                for (uint32_t q : sorgular) {
                    if (avlAra(avl, q)) bulunan++;
                }
                t2 = std::chrono::steady_clock::now();
                topAvlAra += std::chrono::duration<double, std::nano>(t2 - t1).count() / SORGU_SAYISI;
                toplamBulunan += bulunan;
                topAvlH += avlYukseklik(avl);
                avlYokEt(avl);

                // 4. HASH TABLOSU
                t1 = std::chrono::steady_clock::now();
                HashTablosu* ht = hashOlustur(16);
                for (uint32_t x : veriler) {
                    hashEkle(ht, x);
                }
                t2 = std::chrono::steady_clock::now();
                topHtKur += std::chrono::duration<double, std::milli>(t2 - t1).count();

                bulunan = 0;
                t1 = std::chrono::steady_clock::now();
                for (uint32_t q : sorgular) {
                    if (hashAra(ht, q)) bulunan++;
                }
                t2 = std::chrono::steady_clock::now();
                topHtAra += std::chrono::duration<double, std::nano>(t2 - t1).count() / SORGU_SAYISI;
                toplamBulunan += bulunan;
                hashYokEt(ht);
            }

            double ortSdKur  = topSdKur  / TEKRAR_SAYISI;
            double ortBstKur = bstAktif ? (topBstKur / TEKRAR_SAYISI) : -1.0;
            double ortAvlKur = topAvlKur / TEKRAR_SAYISI;
            double ortHtKur  = topHtKur  / TEKRAR_SAYISI;

            double ortSdAra  = topSdAra  / TEKRAR_SAYISI;
            double ortBstAra = bstAktif ? (topBstAra / TEKRAR_SAYISI) : -1.0;
            double ortAvlAra = topAvlAra / TEKRAR_SAYISI;
            double ortHtAra  = topHtAra  / TEKRAR_SAYISI;

            double ortBstH   = bstAktif ? (topBstH   / TEKRAR_SAYISI) : -1.0;
            double ortAvlH   = topAvlH   / TEKRAR_SAYISI;

            std::cout << std::left << std::setw(7) << n << " | "
                      << std::setw(8) << ortSdKur << " / "
                      << std::setw(8) << (bstAktif ? std::to_string(ortBstKur).substr(0, 8) : "SINIR") << " / "
                      << std::setw(8) << ortAvlKur << " / "
                      << std::setw(8) << ortHtKur << " | "
                      << std::setw(8) << ortSdAra << " / "
                      << std::setw(8) << (bstAktif ? std::to_string(ortBstAra).substr(0, 8) : "SINIR") << " / "
                      << std::setw(8) << ortAvlAra << " / "
                      << std::setw(8) << ortHtAra << " | "
                      << std::setw(7) << (bstAktif ? std::to_string(static_cast<int>(ortBstH)) : "-") << " / "
                      << static_cast<int>(ortAvlH) << "\n";

            csv << dagilimAdi << "," << n << ","
                << ortSdKur << "," << ortBstKur << "," << ortAvlKur << "," << ortHtKur << ","
                << ortSdAra << "," << ortBstAra << "," << ortAvlAra << "," << ortHtAra << ","
                << ortBstH << "," << ortAvlH << "\n";

            // T(n) / f(n) asimptotik oran hesabi (nanosaniye biriminde)
            double nd = static_cast<double>(n);
            double logN = std::log2(nd);
            double bstN2    = bstAktif ? ((ortBstKur * 1e6) / (nd * nd)) : -1.0;
            double bstNlogN = bstAktif ? ((ortBstKur * 1e6) / (nd * logN)) : -1.0;
            double avlNlogN = (ortAvlKur * 1e6) / (nd * logN);
            double htN      = (ortHtKur  * 1e6) / nd;

            oranCsv << dagilimAdi << "," << n << ","
                    << bstN2 << "," << bstNlogN << ","
                    << avlNlogN << "," << htN << ","
                    << (ortSdAra / logN) << "," << (ortAvlAra / logN) << "," << ortHtAra << "\n";
        }
    }

    csv.close();
    oranCsv.close();
    std::cout << "\nTamamlandi: 'sonuclar_5tekrar.csv' ve 'oranlar.csv' olusturuldu. (Kontrol: " << toplamBulunan << ")\n";
    return 0;
}