#pragma once

#include <cctype>
#include <cstddef>
#include <cstdint>
#include <string>
#include <vector>

class EasterEgg;

class CustomHashMap {
public:
    struct HashNode {
        std::string key;
        std::string displayKey;
        std::string translation;
        std::string category;
        std::string example;
        EasterEgg* gimmick;
        HashNode* next;

        HashNode(const std::string& normalizedKey,
                 const std::string& origKey,
                 const std::string& trans,
                 const std::string& cat,
                 const std::string& ex,
                 EasterEgg* egg)
            : key(normalizedKey),
              displayKey(origKey),
              translation(trans),
              category(cat),
              example(ex),
              gimmick(egg),
              next(nullptr) {}
    };

    struct BucketSnapshot {
        size_t bucketIndex;
        std::vector<std::string> chainKeys;
    };

    struct EntrySnapshot {
        std::string displayKey;
        std::string translation;
        std::string category;
        std::string example;
    };

private:
    HashNode** buckets;
    size_t capacity;
    size_t count;
    size_t collisionCount;
    size_t rehashCount;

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

    static size_t computeHash(const std::string& normalizedKey, size_t modCapacity) {
        uint64_t hash = 14695981039346656037ULL;
        constexpr uint64_t fnvPrime = 1099511628211ULL;
        for (unsigned char ch : normalizedKey) {
            hash ^= static_cast<uint64_t>(ch);
            hash *= fnvPrime;
        }
        return static_cast<size_t>(hash % modCapacity);
    }

    void rehash() {
        size_t newCapacity = nextPrime(capacity * 2);
        HashNode** newBuckets = new HashNode*[newCapacity]();
        size_t newCollisions = 0;

        for (size_t i = 0; i < capacity; ++i) {
            HashNode* current = buckets[i];
            while (current != nullptr) {
                HashNode* nextNode = current->next;
                size_t newIdx = computeHash(current->key, newCapacity);

                if (newBuckets[newIdx] != nullptr) {
                    ++newCollisions;
                }
                current->next = newBuckets[newIdx];
                newBuckets[newIdx] = current;

                current = nextNode;
            }
        }

        delete[] buckets;
        buckets = newBuckets;
        capacity = newCapacity;
        collisionCount = newCollisions;
        ++rehashCount;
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

    void insert(const std::string& key,
                const std::string& translation,
                EasterEgg* gimmick = nullptr) {
        insertEntry(key, translation, "Umum", "", gimmick);
    }

    void insertEntry(const std::string& key,
                     const std::string& translation,
                     const std::string& category,
                     const std::string& example,
                     EasterEgg* gimmick = nullptr) {
        std::string normalized = toLower(key);
        if (normalized.empty()) return;

        size_t idx = computeHash(normalized, capacity);
        HashNode* current = buckets[idx];

        while (current != nullptr) {
            if (current->key == normalized) {
                current->displayKey = key;
                current->translation = translation;
                current->category = category;
                current->example = example;
                current->gimmick = gimmick;
                return;
            }
            current = current->next;
        }

        if (static_cast<double>(count + 1) / static_cast<double>(capacity) > MAX_LOAD_FACTOR) {
            rehash();
            idx = computeHash(normalized, capacity);
        }

        if (buckets[idx] != nullptr) {
            ++collisionCount;
        }

        HashNode* newNode = new HashNode(normalized, key, translation, category, example, gimmick);
        newNode->next = buckets[idx];
        buckets[idx] = newNode;
        ++count;
    }

    bool search(const std::string& key,
                std::string& outTranslation,
                EasterEgg*& outGimmick) const {
        std::string dummyDisplay, dummyCat, dummyEx;
        return searchEntry(key, dummyDisplay, outTranslation, dummyCat, dummyEx, outGimmick);
    }

    bool searchEntry(const std::string& key,
                     std::string& outDisplayKey,
                     std::string& outTranslation,
                     std::string& outCategory,
                     std::string& outExample,
                     EasterEgg*& outGimmick) const {
        std::string normalized = toLower(key);
        if (normalized.empty()) return false;

        size_t idx = computeHash(normalized, capacity);
        HashNode* current = buckets[idx];
        while (current != nullptr) {
            if (current->key == normalized) {
                outDisplayKey = current->displayKey;
                outTranslation = current->translation;
                outCategory = current->category;
                outExample = current->example;
                outGimmick = current->gimmick;
                return true;
            }
            current = current->next;
        }
        return false;
    }

    bool remove(const std::string& key) {
        std::string normalized = toLower(key);
        if (normalized.empty() || !buckets) return false;

        size_t idx = computeHash(normalized, capacity);
        HashNode* current = buckets[idx];
        HashNode* prev = nullptr;

        while (current != nullptr) {
            if (current->key == normalized) {
                if (buckets[idx]->next != nullptr && collisionCount > 0) {
                    --collisionCount;
                }

                if (prev == nullptr) {
                    buckets[idx] = current->next;
                } else {
                    prev->next = current->next;
                }

                delete current;
                --count;
                return true;
            }
            prev = current;
            current = current->next;
        }
        return false;
    }

    std::vector<std::string> autocomplete(const std::string& query, size_t maxResults = 8) const {
        std::vector<std::string> prefixMatches;
        std::vector<std::string> substringMatches;
        std::string normQuery = toLower(query);

        for (size_t i = 0; i < capacity; ++i) {
            HashNode* current = buckets[i];
            while (current != nullptr) {
                if (normQuery.empty()) {
                    prefixMatches.push_back(current->displayKey);
                } else if (current->key.rfind(normQuery, 0) == 0) {
                    prefixMatches.push_back(current->displayKey);
                } else if (current->key.find(normQuery) != std::string::npos) {
                    substringMatches.push_back(current->displayKey);
                }
                current = current->next;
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

    std::vector<BucketSnapshot> getBucketSnapshot() const {
        std::vector<BucketSnapshot> snapshot;
        snapshot.reserve(capacity);
        for (size_t i = 0; i < capacity; ++i) {
            BucketSnapshot info;
            info.bucketIndex = i;
            HashNode* current = buckets[i];
            while (current != nullptr) {
                info.chainKeys.push_back(current->displayKey);
                current = current->next;
            }
            snapshot.push_back(info);
        }
        return snapshot;
    }

    std::vector<EntrySnapshot> getAllEntries() const {
        std::vector<EntrySnapshot> entries;
        entries.reserve(count);
        for (size_t i = 0; i < capacity; ++i) {
            HashNode* current = buckets[i];
            while (current != nullptr) {
                entries.push_back({
                    current->displayKey,
                    current->translation,
                    current->category,
                    current->example
                });
                current = current->next;
            }
        }
        return entries;
    }

    size_t getMaxChainLength() const {
        size_t maxLen = 0;
        for (size_t i = 0; i < capacity; ++i) {
            size_t len = 0;
            HashNode* current = buckets[i];
            while (current != nullptr) {
                ++len;
                current = current->next;
            }
            if (len > maxLen) maxLen = len;
        }
        return maxLen;
    }

    size_t getEmptyBucketCount() const {
        size_t emptyCount = 0;
        for (size_t i = 0; i < capacity; ++i) {
            if (buckets[i] == nullptr) ++emptyCount;
        }
        return emptyCount;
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
};