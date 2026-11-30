// ============================================================================
// UNIT TEST CUSTOM HASH MAP + KONSISTENSI FILE KAMUS - KELOMPOK 8
// Jalankan dari ROOT proyek:  make test  |  test.bat  |  ctest
// ============================================================================
#define SDL_MAIN_HANDLED
#include <algorithm>
#include <fstream>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

#include "../include/Dictionary.hpp"
#include "../include/HashMap.hpp"

static int failures = 0;
static int checks = 0;

#define CHECK(cond)                                                                  \
    do {                                                                             \
        ++checks;                                                                    \
        if (!(cond)) {                                                               \
            ++failures;                                                              \
            std::cerr << "  [GAGAL] " << __FILE__ << ":" << __LINE__ << "  " #cond "\n"; \
        }                                                                            \
    } while (0)

class DummyEgg : public EasterEgg {
public:
    int id;
    explicit DummyEgg(int i) : id(i) {}
    void renderUI(SDL_Renderer* renderer) override { (void)renderer; }
    const char* getName() const override { return "Dummy"; }
};

static std::string trim(const std::string& s) {
    size_t a = s.find_first_not_of(" \t\r\n");
    if (a == std::string::npos) return "";
    size_t b = s.find_last_not_of(" \t\r\n");
    return s.substr(a, b - a + 1);
}

static void testBasicOperations() {
    std::cout << "[1] Insert, search case-insensitive, update\n";
    CustomHashMap map(5);
    CHECK(map.getCapacity() == 5);
    CHECK(map.getSize() == 0);

    DummyEgg egg1(1), egg2(2);
    map.insertEntry("Whale", "Paus Pasar", "Pelaku Pasar", "Pemodal besar", "Contoh 1", &egg1);
    map.insertEntry("Cut Loss", "Jual Rugi", "Risiko", "Batasi rugi", "Contoh 2", &egg2);

    std::string trans;
    EasterEgg* outEgg = nullptr;
    CHECK(map.search("whale", trans, outEgg));
    CHECK(trans == "Paus Pasar");
    CHECK(outEgg == &egg1);
    CHECK(map.search("CUT LOSS", trans, outEgg));
    CHECK(outEgg == &egg2);
    CHECK(!map.search("Tidak Ada", trans, outEgg));
    CHECK(!map.search("", trans, outEgg));

    CustomHashMap::Entry e;
    CHECK(map.searchEntry("WhAlE", e));
    CHECK(e.displayKey == "Whale" && e.description == "Pemodal besar" && e.category == "Pelaku Pasar");

    map.insertEntry("whale", "Paus", "Pelaku Pasar", "Diperbarui", "", &egg1);
    CHECK(map.getSize() == 2);
    CHECK(map.search("Whale", trans, outEgg) && trans == "Paus");
}

static void testRehashing() {
    std::cout << "[2] Dynamic rehashing ke bilangan prima\n";
    CustomHashMap map(5);
    std::string trans;
    EasterEgg* outEgg = nullptr;
    for (int i = 0; i < 100; ++i) {
        map.insert("Kata_" + std::to_string(i), "Arti_" + std::to_string(i));
        CHECK(map.getLoadFactor() <= 0.75);
    }
    CHECK(map.getSize() == 100);
    CHECK(map.getRehashCount() >= 4);

    size_t cap = map.getCapacity();
    bool prime = cap > 1;
    for (size_t d = 2; d * d <= cap; ++d) if (cap % d == 0) prime = false;
    CHECK(prime);

    for (int i = 0; i < 100; ++i) {
        CHECK(map.search("KATA_" + std::to_string(i), trans, outEgg) && trans == "Arti_" + std::to_string(i));
    }

    // Jumlah collision = total node - jumlah bucket terisi
    size_t usedBuckets = 0;
    for (const auto& b : map.getBucketSnapshot()) if (!b.chainKeys.empty()) ++usedBuckets;
    CHECK(map.getCollisionCount() == map.getSize() - usedBuckets);
}

static void testRemove() {
    std::cout << "[3] Remove node (kepala, tengah, ekor chain)\n";
    CustomHashMap map(3);   // Kecil -> banyak chaining sebelum rehash
    for (int i = 0; i < 30; ++i) map.insert("k" + std::to_string(i), "v" + std::to_string(i));

    std::string trans;
    EasterEgg* outEgg = nullptr;
    for (int i = 0; i < 30; i += 2) CHECK(map.remove("K" + std::to_string(i)));
    CHECK(!map.remove("k0"));          // Sudah dihapus
    CHECK(!map.remove("tidak-ada"));
    CHECK(map.getSize() == 15);
    for (int i = 0; i < 30; ++i) {
        bool found = map.search("k" + std::to_string(i), trans, outEgg);
        CHECK(found == (i % 2 == 1));
    }
    size_t usedBuckets = 0, nodes = 0;
    for (const auto& b : map.getBucketSnapshot()) {
        if (!b.chainKeys.empty()) ++usedBuckets;
        nodes += b.chainKeys.size();
    }
    CHECK(nodes == 15);
    CHECK(map.getCollisionCount() == map.getSize() - usedBuckets);

    // Statistik tambahan (getMaxChainLength, getEmptyBucketCount, getAllEntries)
    size_t maxChain = 0;
    for (const auto& b : map.getBucketSnapshot()) maxChain = std::max(maxChain, b.chainKeys.size());
    CHECK(map.getMaxChainLength() == maxChain);
    CHECK(map.getEmptyBucketCount() == map.getCapacity() - usedBuckets);
    std::vector<CustomHashMap::Entry> all = map.getAllEntries();
    CHECK(all.size() == map.getSize());
    for (const auto& e : all) CHECK(map.contains(e.displayKey));
}

static void testAutocompleteAndClear() {
    std::cout << "[4] Autocomplete & clear\n";
    CustomHashMap map;
    map.insert("Cut Loss", "Jual Rugi");
    map.insert("Cuan", "Profit");
    map.insert("Stop Loss", "Batas Rugi");
    std::vector<std::string> ac = map.autocomplete("cu", 10);
    CHECK(ac.size() == 2);
    std::vector<std::string> sub = map.autocomplete("loss", 10);
    CHECK(sub.size() == 2);
    CHECK(map.autocomplete("", 2).size() == 2);

    map.clear();
    std::string trans;
    EasterEgg* outEgg = nullptr;
    CHECK(map.getSize() == 0);
    CHECK(!map.search("Cuan", trans, outEgg));
    map.insert("Cuan", "Profit");
    CHECK(map.search("cuan", trans, outEgg));
}

// Kamus dua arah tetap konsisten ketika pasangan istilah diubah
static void testTwoWayDictionary() {
    std::cout << "[5] Dictionary dua arah (update tanpa data basi)\n";
    Dictionary dict;
    DummyEgg egg(1);
    std::string trans;
    EasterEgg* outEgg = nullptr;

    dict.addTerm("Profit", "Cuan", "Slang", "", "", &egg);
    CHECK(dict.enToId.search("profit", trans, outEgg) && trans == "Cuan" && outEgg == &egg);
    CHECK(dict.idToEn.search("CUAN", trans, outEgg) && trans == "Profit" && outEgg == &egg);

    // Ubah padanan Indonesia: key "Cuan" lama harus hilang dari idToEn
    dict.addTerm("Profit", "Untung", "Slang", "", "", nullptr);
    CHECK(!dict.idToEn.contains("Cuan"));
    CHECK(dict.idToEn.search("untung", trans, outEgg) && trans == "Profit" && outEgg == nullptr);
    CHECK(dict.enToId.getSize() == 1 && dict.idToEn.getSize() == 1);

    // Padanan Indonesia dipakai istilah English lain: key English lama ikut dihapus
    dict.addTerm("Gain", "Untung", "Slang", "", "", nullptr);
    CHECK(!dict.enToId.contains("Profit"));
    CHECK(dict.idToEn.search("Untung", trans, outEgg) && trans == "Gain");
    CHECK(dict.enToId.getSize() == 1 && dict.idToEn.getSize() == 1);

    // Insert ulang yang sama persis (beda huruf besar/kecil) tidak menambah ukuran
    dict.addTerm("GAIN", "untung", "Slang", "", "", nullptr);
    CHECK(dict.enToId.getSize() == 1 && dict.idToEn.getSize() == 1);
    CHECK(!dict.addTerm("", "x", "", "", "", nullptr));

    // removeTerm menghapus pasangan dari kedua arah
    dict.addTerm("Whale", "Paus Pasar", "Pelaku", "", "", &egg);
    CHECK(dict.removeTerm("paus pasar", false));          // hapus lewat key Indonesia
    CHECK(!dict.enToId.contains("Whale") && !dict.idToEn.contains("Paus Pasar"));
    CHECK(dict.removeTerm("GAIN", true));                  // hapus lewat key English
    CHECK(dict.enToId.getSize() == 0 && dict.idToEn.getSize() == 0);
    CHECK(!dict.removeTerm("tidak ada", true));
}

// Pastikan setiap baris kamus bisa dicari dari DUA arah (bug versi lama)
static void testDictionaryFile() {
    std::cout << "[6] Konsistensi data/kamus_crypto.txt (dua arah)\n";
    std::ifstream file("data/kamus_crypto.txt");
    if (!file.is_open()) file.open("../data/kamus_crypto.txt");
    CHECK(file.is_open());
    if (!file.is_open()) return;

    const char* validTags[] = {"rocket", "coin", "crash", "panic", "whale", "diamond",
                               "meme_pucuk", "meme_sideways", "scam", "compound", "none"};

    CustomHashMap enToId, idToEn;
    std::vector<std::string> enList, idList;
    std::string line;
    int lineNo = 0;
    while (std::getline(file, line)) {
        ++lineNo;
        line = trim(line);
        if (line.empty() || line[0] == '#') continue;

        std::stringstream ss(line);
        std::string f[6];
        int n = 0;
        while (n < 6 && std::getline(ss, f[n], '|')) f[n] = trim(f[n]), ++n;
        if (n != 6) std::cerr << "  baris " << lineNo << " tidak punya 6 kolom\n";
        CHECK(n == 6);

        bool tagOk = false;
        for (const char* t : validTags) tagOk = tagOk || f[5] == t;
        if (!tagOk) std::cerr << "  baris " << lineNo << " tag tidak valid: " << f[5] << "\n";
        CHECK(tagOk);

        for (unsigned char ch : line) {
            if (ch >= 128) {
                std::cerr << "  baris " << lineNo << " berisi karakter non-ASCII\n";
                CHECK(false);
                break;
            }
        }

        if (enToId.contains(f[0])) std::cerr << "  duplikat English: " << f[0] << "\n";
        if (idToEn.contains(f[1])) std::cerr << "  duplikat Indonesia: " << f[1] << "\n";
        CHECK(!enToId.contains(f[0]));
        CHECK(!idToEn.contains(f[1]));

        enToId.insertEntry(f[0], f[1], f[2], f[3], f[4], nullptr);
        idToEn.insertEntry(f[1], f[0], f[2], f[3], f[4], nullptr);
        enList.push_back(f[0]);
        idList.push_back(f[1]);
    }

    CHECK(enList.size() >= 15);
    std::string trans;
    EasterEgg* outEgg = nullptr;
    for (size_t i = 0; i < enList.size(); ++i) {
        CHECK(enToId.search(enList[i], trans, outEgg) && trans == idList[i]);
        CHECK(idToEn.search(idList[i], trans, outEgg) && trans == enList[i]);
    }
    // Contoh yang dijanjikan di tab Panduan harus ditemukan di mode Indonesia -> English
    for (const char* w : {"Cuan", "Anjlok", "Dividen", "Paus Pasar"}) {
        CHECK(idToEn.search(w, trans, outEgg));
    }
    std::cout << "    " << enList.size() << " istilah, kapasitas " << enToId.getCapacity()
              << ", load factor " << enToId.getLoadFactor() << ", rehash " << enToId.getRehashCount() << "x\n";
}

int main() {
    testBasicOperations();
    testRehashing();
    testRemove();
    testAutocompleteAndClear();
    testTwoWayDictionary();
    testDictionaryFile();

    if (failures == 0) {
        std::cout << "[PASS] " << checks << " pengecekan berhasil (hash, chaining, rehash, remove, "
                     "autocomplete, kamus dua arah).\n";
        return 0;
    }
    std::cout << "[FAIL] " << failures << " dari " << checks << " pengecekan gagal.\n";
    return 1;
}
