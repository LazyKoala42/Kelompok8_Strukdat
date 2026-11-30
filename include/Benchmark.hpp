#pragma once

#include <algorithm>
#include <chrono>
#include <string>
#include <vector>
#include "HashMap.hpp"

/**
 * ============================================================================
 * BENCHMARK CUSTOM HASH MAP vs PENCARIAN LINEAR
 * ============================================================================
 * Dipakai bersama oleh tests/benchmark_hashmap.cpp (terminal) dan tab
 * "Benchmark O(1)" di GUI. Untuk setiap N:
 *  - insert N key ke CustomHashMap, lalu search seluruh key (rata-rata O(1))
 *  - pembanding: pencarian linear pada array (std::vector) -> O(N)
 * std::vector di sini hanya buffer data uji, BUKAN struktur data kamus.
 */
struct BenchmarkResult {
    size_t n = 0;
    size_t capacity = 0;
    size_t rehashCount = 0;
    size_t maxChain = 0;
    double loadFactor = 0.0;
    long long insertUs = 0;
    long long searchUs = 0;
    double hashNsPerSearch = 0.0;     // rata-rata waktu 1 pencarian di hash map
    double linearNsPerSearch = 0.0;   // rata-rata waktu 1 pencarian linear
    bool allFound = false;
};

inline BenchmarkResult runHashMapBenchmark(size_t n, size_t linearSamples = 200) {
    using Clock = std::chrono::high_resolution_clock;
    BenchmarkResult r;
    r.n = n;

    std::vector<std::string> keys;
    keys.reserve(n);
    for (size_t i = 0; i < n; ++i) keys.push_back("crypto_term_token_" + std::to_string(i));

    CustomHashMap map(11);
    auto t0 = Clock::now();
    for (size_t i = 0; i < n; ++i) {
        map.insertEntry(keys[i], "Terjemahan_" + std::to_string(i), "Benchmark", "", "", nullptr);
    }
    auto t1 = Clock::now();

    CustomHashMap::Entry entry;
    size_t found = 0;
    auto t2 = Clock::now();
    for (size_t i = 0; i < n; ++i) {
        if (map.searchEntry(keys[i], entry)) ++found;
    }
    auto t3 = Clock::now();

    // Pembanding O(N): cari sejumlah key secara berurutan dari awal array
    size_t samples = std::min(linearSamples, n);
    size_t linearFound = 0;
    auto t4 = Clock::now();
    for (size_t s = 0; s < samples; ++s) {
        const std::string& target = keys[(s * 7919) % n];   // sebar posisi key yang dicari
        for (size_t j = 0; j < n; ++j) {
            if (keys[j] == target) { ++linearFound; break; }
        }
    }
    auto t5 = Clock::now();

    auto ns = [](Clock::time_point a, Clock::time_point b) {
        return static_cast<double>(std::chrono::duration_cast<std::chrono::nanoseconds>(b - a).count());
    };
    r.capacity = map.getCapacity();
    r.rehashCount = map.getRehashCount();
    r.maxChain = map.getMaxChainLength();
    r.loadFactor = map.getLoadFactor();
    r.insertUs = static_cast<long long>(ns(t0, t1) / 1000.0);
    r.searchUs = static_cast<long long>(ns(t2, t3) / 1000.0);
    r.hashNsPerSearch = n ? ns(t2, t3) / static_cast<double>(n) : 0.0;
    r.linearNsPerSearch = samples ? ns(t4, t5) / static_cast<double>(samples) : 0.0;
    r.allFound = (found == n) && (linearFound == samples);
    return r;
}
