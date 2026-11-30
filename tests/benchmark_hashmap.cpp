// ============================================================================
// BENCHMARK & ANALISIS DISTRIBUSI CUSTOM HASH MAP - KELOMPOK 8
// (dibuat oleh Christian Ricardo; logika benchmark kini di include/Benchmark.hpp
//  sehingga dipakai bersama oleh versi terminal ini dan tab "Benchmark O(1)" GUI)
// Jalankan:  make benchmark  |  tools.bat  |  ./benchmark_hashmap (CMake)
// ============================================================================
#define SDL_MAIN_HANDLED
#include <iomanip>
#include <iostream>
#include <vector>

#include "../include/Benchmark.hpp"

int main() {
    const std::vector<size_t> testSizes = {100, 1000, 10000, 50000, 100000};

    std::cout << "==============================================================================================\n"
              << "        BENCHMARK CUSTOM HASH MAP (FNV-1a 64-BIT) vs PENCARIAN LINEAR (ARRAY)\n"
              << "==============================================================================================\n"
              << std::left
              << std::setw(10) << "N Data"
              << std::setw(12) << "Kapasitas"
              << std::setw(9) << "Alpha"
              << std::setw(9) << "Rehash"
              << std::setw(11) << "MaxChain"
              << std::setw(15) << "Insert (us)"
              << std::setw(15) << "Hash ns/cari"
              << std::setw(15) << "Linear ns/cari"
              << "\n----------------------------------------------------------------------------------------------\n";

    for (size_t n : testSizes) {
        BenchmarkResult r = runHashMapBenchmark(n);
        if (!r.allFound) {
            std::cerr << "[ERROR] Gagal menemukan seluruh kunci pada N=" << n << "\n";
            return 1;
        }
        std::cout << std::left << std::fixed
                  << std::setw(10) << r.n
                  << std::setw(12) << r.capacity
                  << std::setw(9) << std::setprecision(3) << r.loadFactor
                  << std::setw(9) << r.rehashCount
                  << std::setw(11) << r.maxChain
                  << std::setw(15) << r.insertUs
                  << std::setw(15) << std::setprecision(1) << r.hashNsPerSearch
                  << std::setw(15) << std::setprecision(1) << r.linearNsPerSearch
                  << "\n";
    }

    std::cout << "==============================================================================================\n"
              << "Catatan: waktu per pencarian Hash Map relatif konstan -> O(1) rata-rata (load factor <= 0.75),\n"
              << "sedangkan pencarian linear tumbuh sebanding N -> O(N).\n";
    return 0;
}
