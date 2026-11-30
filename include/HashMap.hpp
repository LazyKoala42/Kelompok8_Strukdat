#pragma once

#include <cctype>
#include <cstddef>
#include <cstdint>
#include <string>
#include <vector>
#include "EasterEgg.hpp"

/**
 * ============================================================================
 * CUSTOM HASH MAP - KELOMPOK 8 (TO THE MOON)
 * ============================================================================
 * Implementasi Hash Table mandiri dari nol tanpa std::unordered_map / std::map:
 * 1. Struct HashNode (key, displayKey, translation, category, description,
 *    example, gimmick, next)
 * 2. Fungsi Hash Mandiri: FNV-1a 64-bit pada key yang dinormalisasi (lowercase)
 * 3. Collision Handling: Separate Chaining menggunakan Custom Linked List
 * 4. Dynamic Rehashing: kapasitas digandakan ke bilangan prima berikutnya
 *    ketika Load Factor (alpha = count / capacity) > 0.75
 * 5. Penghapusan node (remove) dengan menyambung ulang pointer linked list
 * 6. Destruktor manual untuk membebaskan seluruh node dan array bucket
 *
 * Catatan kepemilikan memori:
 * CustomHashMap memiliki dan mendealokasikan seluruh HashNode dan array buckets.
 * Pointer EasterEgg* dikelola terpisah oleh GimmickRegistry (main.cpp) agar satu
 * instance EasterEgg dapat dipakai bersama di kamus dua arah tanpa double-free.
 */
class CustomHashMap {
public:
    struct HashNode {
        std::string key;          // Key huruf kecil untuk pencarian case-insensitive
        std::string displayKey;   // Key asli untuk tampilan UI & autocomplete
        std::string translation;  // Terjemahan singkat (bahasa lawan)
        std::string category;
        std::string description;  // Penjelasan makna istilah
        std::string example;      // Contoh kalimat
        EasterEgg* gimmick;       // Pointer ke gimmick (TIDAK dimiliki node)
        HashNode* next;           // Pointer ke node berikutnya dalam chain

        HashNode(const std::string& normalizedKey,
                 const std::string& origKey,
                 const std::string& trans,
                 const std::string& cat,
                 const std::string& desc,
                 const std::string& ex,
                 EasterEgg* egg)
            : key(normalizedKey),
              displayKey(origKey),
              translation(trans),
              category(cat),
              description(desc),
              example(ex),
              gimmick(egg),
              next(nullptr) {}
    };

    // Data hasil pencarian (salinan isi node) untuk ditampilkan di UI
    struct Entry {
        std::string displayKey;
        std::string translation;
        std::string category;
        std::string description;
        std::string example;
        EasterEgg* gimmick = nullptr;
    };

    struct BucketSnapshot {
        size_t bucketIndex;
        std::vector<std::string> chainKeys;
    };

private:
    HashNode** buckets;      // Array dinamis berisi pointer kepala tiap chain
    size_t capacity;         // Jumlah bucket (selalu bilangan prima)
    size_t count;            // Jumlah key tersimpan
    size_t collisionCount;   // Jumlah node yang masuk ke bucket yang sudah terisi
    size_t rehashCount;      // Berapa kali rehash terjadi

    static constexpr double MAX_LOAD_FACTOR = 0.75;

    static std::string toLower(const std::string& input) {
        std::string result;
        result.reserve(input.size());
        for (unsigned char ch : input) {
            result.push_back(static_cast<char>(std::tolower(ch)));
        }
        return result;
    }

    static bool isPrime(size_t n) {
        if (n < 2) return false;
        if (n == 2 || n == 3) return true;
        if (n % 2 == 0 || n % 3 == 0) return false;
        for (size_t i = 5; i * i <= n; i += 6) {
            if (n % i == 0 || n % (i + 2) == 0) return false;
        }
        return true;
    }

    static size_t nextPrime(size_t minVal) {
        size_t candidate = (minVal < 3) ? 3 : (minVal % 2 == 0 ? minVal + 1 : minVal);
        while (!isPrime(candidate)) {
            candidate += 2;
        }
        return candidate;
    }

    // FNV-1a 64-bit: XOR tiap byte lalu kalikan dengan FNV prime
    static size_t computeHash(const std::string& normalizedKey, size_t modCapacity) {
        uint64_t hash = 14695981039346656037ULL;      // FNV offset basis
        constexpr uint64_t fnvPrime = 1099511628211ULL;
        for (unsigned char ch : normalizedKey) {
            hash ^= static_cast<uint64_t>(ch);
            hash *= fnvPrime;
        }
        return static_cast<size_t>(hash % modCapacity);
    }

    // Hitung ulang jumlah collision dari kondisi tabel saat ini
    void recountCollisions() {
        collisionCount = 0;
        for (size_t i = 0; i < capacity; ++i) {
            size_t chainLen = 0;
            for (HashNode* cur = buckets[i]; cur != nullptr; cur = cur->next) ++chainLen;
            if (chainLen > 1) collisionCount += chainLen - 1;
        }
    }

    // Dynamic Rehashing: pindahkan seluruh node lama ke tabel prima yang lebih besar
    void rehash() {
        size_t newCapacity = nextPrime(capacity * 2);
        HashNode** newBuckets = new HashNode*[newCapacity]();

        for (size_t i = 0; i < capacity; ++i) {
            HashNode* current = buckets[i];
            while (current != nullptr) {
                HashNode* nextNode = current->next;
                size_t newIdx = computeHash(current->key, newCapacity);

                // Sisipkan di kepala chain bucket baru (node tidak dialokasi ulang)
                current->next = newBuckets[newIdx];
                newBuckets[newIdx] = current;

                current = nextNode;
            }
        }

        delete[] buckets;
        buckets = newBuckets;
        capacity = newCapacity;
        ++rehashCount;
        recountCollisions();
    }

    HashNode* findNode(const std::string& normalizedKey) const {
        size_t idx = computeHash(normalizedKey, capacity);
        for (HashNode* cur = buckets[idx]; cur != nullptr; cur = cur->next) {
            if (cur->key == normalizedKey) return cur;
        }
        return nullptr;
    }

public:
    explicit CustomHashMap(size_t initialCapacity = 11)
        : buckets(nullptr),
          capacity(isPrime(initialCapacity) ? initialCapacity : nextPrime(initialCapacity)),
          count(0),
          collisionCount(0),
          rehashCount(0) {
        buckets = new HashNode*[capacity]();
    }

    ~CustomHashMap() {
        clear();
        delete[] buckets;
        buckets = nullptr;
    }

    // Hash map memiliki pointer mentah, jadi copy dilarang (cegah double-free)
    CustomHashMap(const CustomHashMap&) = delete;
    CustomHashMap& operator=(const CustomHashMap&) = delete;

    void clear() {
        if (!buckets) return;
        for (size_t i = 0; i < capacity; ++i) {
            HashNode* current = buckets[i];
            while (current != nullptr) {
                HashNode* toDelete = current;
                current = current->next;
                delete toDelete;
            }
            buckets[i] = nullptr;
        }
        count = 0;
        collisionCount = 0;
    }

    // Versi sederhana sesuai skeleton tugas
    void insert(const std::string& key,
                const std::string& translation,
                EasterEgg* gimmick = nullptr) {
        insertEntry(key, translation, "Umum", "", "", gimmick);
    }

    // Insert lengkap. Jika key sudah ada, datanya diperbarui (size tidak bertambah).
    void insertEntry(const std::string& key,
                     const std::string& translation,
                     const std::string& category,
                     const std::string& description,
                     const std::string& example,
                     EasterEgg* gimmick = nullptr) {
        std::string normalized = toLower(key);
        if (normalized.empty()) return;

        if (HashNode* existing = findNode(normalized)) {
            existing->displayKey = key;
            existing->translation = translation;
            existing->category = category;
            existing->description = description;
            existing->example = example;
            existing->gimmick = gimmick;
            return;
        }

        // Cek load factor SEBELUM menambah node baru
        if (static_cast<double>(count + 1) / static_cast<double>(capacity) > MAX_LOAD_FACTOR) {
            rehash();
        }

        size_t idx = computeHash(normalized, capacity);
        if (buckets[idx] != nullptr) {
            ++collisionCount;   // Bucket sudah terisi -> separate chaining
        }

        HashNode* newNode = new HashNode(normalized, key, translation, category, description, example, gimmick);
        newNode->next = buckets[idx];
        buckets[idx] = newNode;
        ++count;
    }

    // Hapus key dari tabel. Mengembalikan true jika key ditemukan & dihapus.
    bool remove(const std::string& key) {
        std::string normalized = toLower(key);
        if (normalized.empty()) return false;

        size_t idx = computeHash(normalized, capacity);
        HashNode* prev = nullptr;
        HashNode* current = buckets[idx];
        while (current != nullptr) {
            if (current->key == normalized) {
                if (prev == nullptr) {
                    buckets[idx] = current->next;   // Hapus kepala chain
                } else {
                    prev->next = current->next;     // Sambung ulang pointer
                }
                bool wasChained = (prev != nullptr) || (buckets[idx] != nullptr);
                delete current;
                --count;
                if (wasChained && collisionCount > 0) --collisionCount;
                return true;
            }
            prev = current;
            current = current->next;
        }
        return false;
    }

    // Versi sederhana sesuai skeleton tugas
    bool search(const std::string& key,
                std::string& outTranslation,
                EasterEgg*& outGimmick) const {
        Entry e;
        if (!searchEntry(key, e)) return false;
        outTranslation = e.translation;
        outGimmick = e.gimmick;
        return true;
    }

    // Pencarian O(1) rata-rata: hitung hash -> telusuri chain di bucket tersebut
    bool searchEntry(const std::string& key, Entry& out) const {
        std::string normalized = toLower(key);
        if (normalized.empty()) return false;

        HashNode* node = findNode(normalized);
        if (!node) return false;

        out.displayKey = node->displayKey;
        out.translation = node->translation;
        out.category = node->category;
        out.description = node->description;
        out.example = node->example;
        out.gimmick = node->gimmick;
        return true;
    }

    bool contains(const std::string& key) const {
        std::string normalized = toLower(key);
        return !normalized.empty() && findNode(normalized) != nullptr;
    }

    // Bonus: Autocomplete (awalan diprioritaskan, lalu substring)
    std::vector<std::string> autocomplete(const std::string& query, size_t maxResults = 8) const {
        std::vector<std::string> prefixMatches;
        std::vector<std::string> substringMatches;
        std::string normQuery = toLower(query);

        for (size_t i = 0; i < capacity; ++i) {
            for (HashNode* cur = buckets[i]; cur != nullptr; cur = cur->next) {
                if (normQuery.empty() || cur->key.rfind(normQuery, 0) == 0) {
                    prefixMatches.push_back(cur->displayKey);
                } else if (cur->key.find(normQuery) != std::string::npos) {
                    substringMatches.push_back(cur->displayKey);
                }
            }
        }

        for (const std::string& match : substringMatches) {
            if (prefixMatches.size() >= maxResults) break;
            prefixMatches.push_back(match);
        }
        if (prefixMatches.size() > maxResults) {
            prefixMatches.resize(maxResults);
        }
        return prefixMatches;
    }

    // Bonus: Snapshot struktur bucket untuk Hash Map Visualizer di UI
    std::vector<BucketSnapshot> getBucketSnapshot() const {
        std::vector<BucketSnapshot> snapshot;
        snapshot.reserve(capacity);
        for (size_t i = 0; i < capacity; ++i) {
            BucketSnapshot info;
            info.bucketIndex = i;
            for (HashNode* cur = buckets[i]; cur != nullptr; cur = cur->next) {
                info.chainKeys.push_back(cur->displayKey);
            }
            snapshot.push_back(info);
        }
        return snapshot;
    }

    size_t computeBucketIndex(const std::string& key) const {
        return computeHash(toLower(key), capacity);
    }

    size_t getSize() const { return count; }
    size_t getCapacity() const { return capacity; }
    size_t getCollisionCount() const { return collisionCount; }
    size_t getRehashCount() const { return rehashCount; }

    double getLoadFactor() const {
        return capacity == 0 ? 0.0 : static_cast<double>(count) / static_cast<double>(capacity);
    }

    // ------------------------------------------------------------------
    // Fungsi statistik & ekspor (kontribusi Christian Ricardo, commit 857b970)
    // ------------------------------------------------------------------

    // Mengambil seluruh entri aktif untuk ekspor / tampilan daftar
    std::vector<Entry> getAllEntries() const {
        std::vector<Entry> entries;
        entries.reserve(count);
        for (size_t i = 0; i < capacity; ++i) {
            for (HashNode* cur = buckets[i]; cur != nullptr; cur = cur->next) {
                Entry e;
                e.displayKey = cur->displayKey;
                e.translation = cur->translation;
                e.category = cur->category;
                e.description = cur->description;
                e.example = cur->example;
                e.gimmick = cur->gimmick;
                entries.push_back(e);
            }
        }
        return entries;
    }

    // Panjang rantai terpanjang (worst-case jumlah perbandingan saat lookup)
    size_t getMaxChainLength() const {
        size_t maxLen = 0;
        for (size_t i = 0; i < capacity; ++i) {
            size_t len = 0;
            for (HashNode* cur = buckets[i]; cur != nullptr; cur = cur->next) ++len;
            if (len > maxLen) maxLen = len;
        }
        return maxLen;
    }

    // Jumlah bucket yang masih kosong
    size_t getEmptyBucketCount() const {
        size_t emptyCount = 0;
        for (size_t i = 0; i < capacity; ++i) {
            if (buckets[i] == nullptr) ++emptyCount;
        }
        return emptyCount;
    }
};
