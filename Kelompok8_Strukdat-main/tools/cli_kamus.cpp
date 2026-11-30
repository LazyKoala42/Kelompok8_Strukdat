// ============================================================================
// TO THE MOON - KAMUS KRIPTO VERSI CLI / TERMINAL - KELOMPOK 8
// (dibuat oleh Christian Ricardo, disesuaikan dengan format data 6 kolom
//  dan Dictionary dua arah)
// Jalankan dari ROOT proyek:  make cli  |  tools.bat  |  ./cli_kamus (CMake)
// ============================================================================
#define SDL_MAIN_HANDLED
#include <fstream>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

#include "../include/Dictionary.hpp"
#include "../include/HashMap.hpp"

static std::string trimStr(const std::string& s) {
    size_t start = s.find_first_not_of(" \t\r\n");
    if (start == std::string::npos) return "";
    size_t end = s.find_last_not_of(" \t\r\n");
    return s.substr(start, end - start + 1);
}

// Format baris: EN | ID | Kategori | Penjelasan | Contoh | Tag gimmick
static bool loadDictionary(const std::string& path, Dictionary& dict) {
    std::ifstream file(path);
    if (!file.is_open()) return false;

    std::string line;
    while (std::getline(file, line)) {
        line = trimStr(line);
        if (line.empty() || line[0] == '#') continue;

        std::stringstream ss(line);
        std::string f[6];
        int n = 0;
        while (n < 6 && std::getline(ss, f[n], '|')) {
            f[n] = trimStr(f[n]);
            ++n;
        }
        if (n < 2 || f[0].empty() || f[1].empty()) continue;
        // Versi CLI tidak menampilkan gimmick visual, jadi pointer gimmick = nullptr
        dict.addTerm(f[0], f[1], f[2].empty() ? "Umum" : f[2], f[3], f[4], nullptr);
    }
    return dict.enToId.getSize() > 0;
}

static void printMapStats(const std::string& label, const CustomHashMap& map) {
    std::cout << "\n=== Statistik " << label << " ===\n"
              << "Jumlah Entri      : " << map.getSize() << "\n"
              << "Kapasitas (Prima) : " << map.getCapacity() << "\n"
              << "Load Factor       : " << std::fixed << std::setprecision(3) << map.getLoadFactor() << "\n"
              << "Total Kolisi      : " << map.getCollisionCount() << "\n"
              << "Rehash Count      : " << map.getRehashCount() << "\n"
              << "Max Chain Length  : " << map.getMaxChainLength() << "\n"
              << "Bucket Kosong     : " << map.getEmptyBucketCount() << "/" << map.getCapacity() << "\n";
}

static void printBucketVisualizer(const CustomHashMap& map) {
    std::cout << "\n--- Hash Table Separate Chaining Visualizer ---\n";
    for (const auto& b : map.getBucketSnapshot()) {
        std::cout << "Bucket [" << std::setw(2) << b.bucketIndex << "] : ";
        for (const std::string& k : b.chainKeys) std::cout << "[" << k << "] -> ";
        std::cout << "nullptr\n";
    }
}

static void printEntry(const char* header, const CustomHashMap& map, const std::string& query,
                       const CustomHashMap::Entry& e, const char* transLabel) {
    std::cout << "\n[" << header << "]\n"
              << "Istilah    : " << e.displayKey << " (Bucket #" << map.computeBucketIndex(query) << ")\n"
              << transLabel << e.translation << "\n"
              << "Kategori   : " << e.category << "\n";
    if (!e.description.empty()) std::cout << "Arti       : " << e.description << "\n";
    if (!e.example.empty())     std::cout << "Contoh     : " << e.example << "\n";
}

static void printList(const std::vector<std::string>& items) {
    if (items.empty()) std::cout << "-";
    for (size_t i = 0; i < items.size(); ++i) {
        std::cout << items[i] << (i + 1 < items.size() ? ", " : "");
    }
}

int main() {
    Dictionary dict;

    const std::vector<std::string> candidatePaths = {"data/kamus_crypto.txt", "../data/kamus_crypto.txt"};
    bool loaded = false;
    for (const auto& p : candidatePaths) {
        if (loadDictionary(p, dict)) {
            std::cout << "[INFO] " << dict.enToId.getSize() << " istilah dimuat dari: " << p << "\n";
            loaded = true;
            break;
        }
    }
    if (!loaded) {
        std::cout << "[WARN] File data/kamus_crypto.txt tidak ditemukan. Memuat data default...\n";
        dict.addTerm("Moonshot", "Lonjakan Ekstrem", "Pergerakan Harga",
                     "Kenaikan harga sangat tinggi dalam waktu singkat.", "Token itu moonshot 30 kali lipat.", nullptr);
    }

    std::string choiceLine;
    while (true) {
        std::cout << "\n=============================================\n"
                  << "  TO THE MOON - KAMUS KRIPTO CLI (KELOMPOK 8)\n"
                  << "=============================================\n"
                  << "1. Cari Istilah (Otomatis 2 Arah EN <-> ID)\n"
                  << "2. Autocomplete Saran Kata\n"
                  << "3. Tambah Istilah Baru (Uji Dynamic Rehashing)\n"
                  << "4. Hapus Istilah (Uji Separate Chaining Delete)\n"
                  << "5. Lihat Statistik & Visualizer Bucket\n"
                  << "0. Keluar\n"
                  << "Pilih menu: ";

        if (!std::getline(std::cin, choiceLine)) break;   // EOF -> keluar dengan aman
        choiceLine = trimStr(choiceLine);
        if (choiceLine == "0") break;

        if (choiceLine == "1") {
            std::string query;
            std::cout << "Masukkan istilah: ";
            std::getline(std::cin, query);
            query = trimStr(query);

            CustomHashMap::Entry e;
            if (dict.enToId.searchEntry(query, e)) {
                printEntry("DITEMUKAN - English -> Indonesia", dict.enToId, query, e, "Indonesia  : ");
            } else if (dict.idToEn.searchEntry(query, e)) {
                printEntry("DITEMUKAN - Indonesia -> English", dict.idToEn, query, e, "English    : ");
            } else {
                std::cout << "\n[TIDAK DITEMUKAN] Istilah \"" << query << "\" belum ada di kamus.\n";
            }
        } else if (choiceLine == "2") {
            std::string prefix;
            std::cout << "Ketik awalan kata: ";
            std::getline(std::cin, prefix);
            prefix = trimStr(prefix);

            std::cout << "\nSaran (English)  : ";
            printList(dict.enToId.autocomplete(prefix, 8));
            std::cout << "\nSaran (Indonesia): ";
            printList(dict.idToEn.autocomplete(prefix, 8));
            std::cout << "\n";
        } else if (choiceLine == "3") {
            std::string en, id, cat, desc, ex;
            std::cout << "Istilah English   : "; std::getline(std::cin, en);
            std::cout << "Padanan Indonesia : "; std::getline(std::cin, id);
            std::cout << "Kategori          : "; std::getline(std::cin, cat);
            std::cout << "Penjelasan        : "; std::getline(std::cin, desc);
            std::cout << "Contoh Kalimat    : "; std::getline(std::cin, ex);
            en = trimStr(en);
            id = trimStr(id);
            cat = trimStr(cat);

            if (en.empty() || id.empty()) {
                std::cout << "[GAGAL] Istilah English dan padanan Indonesia wajib diisi.\n";
                continue;
            }
            size_t oldCap = dict.enToId.getCapacity();
            bool rehashed = dict.addTerm(en, id, cat.empty() ? "Umum" : cat, trimStr(desc), trimStr(ex), nullptr);
            std::cout << "[SUKSES] Istilah ditambahkan! Kapasitas tabel: " << oldCap << " -> "
                      << dict.enToId.getCapacity() << (rehashed ? "  (Dynamic Rehashing terjadi)" : "") << "\n";
        } else if (choiceLine == "4") {
            std::string target;
            std::cout << "Masukkan istilah yang akan dihapus: ";
            std::getline(std::cin, target);
            target = trimStr(target);

            CustomHashMap::Entry e;
            if (dict.enToId.searchEntry(target, e)) {
                dict.enToId.remove(target);
                dict.idToEn.remove(e.translation);
                std::cout << "[TERHAPUS] \"" << e.displayKey << "\" beserta padanannya dihapus dari kedua HashMap.\n";
            } else if (dict.idToEn.searchEntry(target, e)) {
                dict.idToEn.remove(target);
                dict.enToId.remove(e.translation);
                std::cout << "[TERHAPUS] \"" << e.displayKey << "\" beserta padanannya dihapus dari kedua HashMap.\n";
            } else {
                std::cout << "[GAGAL] Istilah tidak ditemukan.\n";
            }
        } else if (choiceLine == "5") {
            printMapStats("CustomHashMap (English -> Indonesia)", dict.enToId);
            printMapStats("CustomHashMap (Indonesia -> English)", dict.idToEn);
            printBucketVisualizer(dict.enToId);
        } else {
            std::cout << "[INFO] Menu tidak dikenal, pilih 0-5.\n";
        }
    }

    std::cout << "Sampai jumpa! To the moon (dengan manajemen risiko) :)\n";
    return 0;
}
