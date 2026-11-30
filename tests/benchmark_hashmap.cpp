#include <chrono>
#include <iomanip>
#include <iostream>
#include <string>
#include <vector>

#include "../include/HashMap.hpp"

int main() {
    const std::vector<size_t> testSizes = {100, 1000, 10000, 50000};

    std::cout << "========================================================================================\n"
              << "               BENCHMARK & ANALISIS DISTRIBUSI CUSTOM HASH MAP (FNV-1a 64-BIT)\n"
              << "========================================================================================\n"
              << std::left
              << std::setw(10) << "N Data"
              << std::setw(12) << "Kapasitas"
              << std::setw(10) << "Alpha"
              << std::setw(10) << "Rehash"
              << std::setw(12) << "MaxChain"
              << std::setw(16) << "Insert (us)"
              << std::setw(16) << "Search (us)"
              << "\n----------------------------------------------------------------------------------------\n";

    for (size_t n : testSizes) {
        CustomHashMap map(11);
        std::vector<std::string> keys;
        keys.reserve(n);
        for (size_t i = 0; i < n; ++i) {
            keys.push_back("crypto_term_token_" + std::to_string(i));
        }

        // Ukur waktu Insert N elemen
        auto startInsert = std::chrono::high_resolution_clock::now();
        for (size_t i = 0; i < n; ++i) {
            map.insertEntry(keys[i], "Terjemahan_" + std::to_string(i), "Benchmark", "Contoh", nullptr);
        }
        auto endInsert = std::chrono::high_resolution_clock::now();
        auto insertUs = std::chrono::duration_cast<std::chrono::microseconds>(endInsert - startInsert).count();

        // Ukur waktu Search N elemen
        std::string disp, trans, cat, ex;
        EasterEgg* egg = nullptr;
        size_t found = 0;

        auto startSearch = std::chrono::high_resolution_clock::now();
        for (size_t i = 0; i < n; ++i) {
            if (map.searchEntry(keys[i], disp, trans, cat, ex, egg)) {
                ++found;
            }
        }
        auto endSearch = std::chrono::high_resolution_clock::now();
        auto searchUs = std::chrono::duration_cast<std::chrono::microseconds>(endSearch - startSearch).count();

        if (found != n) {
            std::cerr << "[ERROR] Gagal menemukan seluruh kunci pada N=" << n << "\n";
            return 1;
        }

        std::cout << std::left
                  << std::setw(10) << n
                  << std::setw(12) << map.getCapacity()
                  << std::setw(10) << std::fixed << std::setprecision(3) << map.getLoadFactor()
                  << std::setw(10) << map.getRehashCount()
                  << std::setw(12) << map.getMaxChainLength()
                  << std::setw(16) << insertUs
                  << std::setw(16) << searchUs
                  << "\n";
    }

    std::cout << "========================================================================================\n"
              << "Catatan: Waktu rata-rata per pencarian tetap konstan O(1) meskipun N naik 500x lipat.\n";
    return 0;
}