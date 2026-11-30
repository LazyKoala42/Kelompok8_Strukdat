#include <algorithm>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

#include "../include/HashMap.hpp"

static std::string trimStr(const std::string& s) {
    size_t start = s.find_first_not_of(" \t\r\n");
    if (start == std::string::npos) return "";
    size_t end = s.find_last_not_of(" \t\r\n");
    return s.substr(start, end - start + 1);
}

static bool loadDictionary(const std::string& path,
                           CustomHashMap& cryptoToIndo,
                           CustomHashMap& indoToCrypto) {
    std::ifstream file(path);
    if (!file.is_open()) return false;

    std::string line;
    while (std::getline(file, line)) {
        line = trimStr(line);
        if (line.empty() || line[0] == '#') continue;

        std::stringstream ss(line);
        std::string termEn, termId, category, example, eggTag;
        if (!std::getline(ss, termEn, '|')) continue;
        if (!std::getline(ss, termId, '|')) continue;
        std::getline(ss, category, '|');
        std::getline(ss, example, '|');
        std::getline(ss, eggTag, '|');

        termEn = trimStr(termEn);
        termId = trimStr(termId);
        category = trimStr(category);
        example = trimStr(example);
        if (category.empty()) category = "Umum";

        cryptoToIndo.insertEntry(termEn, termId, category, example, nullptr);
        indoToCrypto.insertEntry(termId, termEn, category, example, nullptr);
    }
    return cryptoToIndo.getSize() > 0;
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
    auto buckets = map.getBucketSnapshot();
    std::cout << "\n--- Hash Table Separate Chaining Visualizer ---\n";
    for (const auto& b : buckets) {
        std::cout << "Bucket [" << std::setw(2) << b.bucketIndex << "] : ";
        if (b.chainKeys.empty()) {
            std::cout << "nullptr\n";
        } else {
            for (size_t i = 0; i < b.chainKeys.size(); ++i) {
                std::cout << "[" << b.chainKeys[i] << "] -> ";
            }
            std::cout << "nullptr\n";
        }
    }
}

static void printAllDictionaryEntries(const CustomHashMap& map) {
    auto entries = map.getAllEntries();
    std::sort(entries.begin(), entries.end(), [](const auto& a, const auto& b) {
        return a.displayKey < b.displayKey;
    });

    std::cout << "\n========================================================================\n"
              << "  DAFTAR SELURUH ISTILAH KAMUS (" << entries.size() << " ENTRI)\n"
              << "========================================================================\n"
              << std::left << std::setw(20) << "Istilah EN/Kripto"
              << " | " << std::setw(32) << "Terjemahan Indonesia"
              << " | " << "Kategori\n"
              << "------------------------------------------------------------------------\n";
    for (const auto& e : entries) {
        std::cout << std::left << std::setw(20) << e.displayKey
                  << " | " << std::setw(32) << e.translation
                  << " | " << e.category << "\n";
    }
}

int main() {
    CustomHashMap cryptoToIndo(11);
    CustomHashMap indoToCrypto(11);

    const std::vector<std::string> candidatePaths = {
        "data/kamus_crypto.txt",
        "../data/kamus_crypto.txt"
    };

    bool loaded = false;
    for (const auto& p : candidatePaths) {
        if (loadDictionary(p, cryptoToIndo, indoToCrypto)) {
            std::cout << "[INFO] Dataset berhasil dimuat dari: " << p
                      << " (" << cryptoToIndo.getSize() << " istilah)\n";
            loaded = true;
            break;
        }
    }

    if (!loaded) {
        std::cout << "[WARN] File data/kamus_crypto.txt tidak ditemukan. Memuat data default...\n";
        cryptoToIndo.insertEntry("To The Moon", "Harga Naik Meroket Tajam", "Slang Market", "Koin baru itu langsung to the moon!", nullptr);
        indoToCrypto.insertEntry("Harga Naik Meroket Tajam", "To The Moon", "Slang Market", "Koin baru itu langsung to the moon!", nullptr);
    }

    int choice = -1;
    while (choice != 0) {
        std::cout << "\n=============================================\n"
                  << "  TO THE MOON - KAMUS KRIPTO CLI (KELOMPOK 8)\n"
                  << "=============================================\n"
                  << "1. Cari Istilah (Otomatis 2 Arah EN <-> ID)\n"
                  << "2. Autocomplete Saran Kata\n"
                  << "3. Tambah Istilah Baru (Uji Dynamic Rehashing)\n"
                  << "4. Hapus Istilah (Uji Separate Chaining Delete)\n"
                  << "5. Lihat Statistik & Visualizer Bucket\n"
                  << "6. Tampilkan Semua Daftar Istilah\n"
                  << "0. Keluar\n"
                  << "Pilih menu: ";

        if (!(std::cin >> choice)) break;
        std::cin.ignore();

        if (choice == 1) {
            std::string query;
            std::cout << "Masukkan istilah: ";
            std::getline(std::cin, query);

            std::string disp, trans, cat, ex;
            EasterEgg* egg = nullptr;

            if (cryptoToIndo.searchEntry(query, disp, trans, cat, ex, egg)) {
                std::cout << "\n[DITEMUKAN - Kripto/EN -> Indonesia]\n"
                          << "Istilah    : " << disp << " (Bucket #" << cryptoToIndo.computeBucketIndex(query) << ")\n"
                          << "Arti       : " << trans << "\n"
                          << "Kategori   : " << cat << "\n"
                          << "Contoh     : " << ex << "\n";
            } else if (indoToCrypto.searchEntry(query, disp, trans, cat, ex, egg)) {
                std::cout << "\n[DITEMUKAN - Indonesia -> Kripto/EN]\n"
                          << "Istilah    : " << disp << " (Bucket #" << indoToCrypto.computeBucketIndex(query) << ")\n"
                          << "Padanan EN : " << trans << "\n"
                          << "Kategori   : " << cat << "\n"
                          << "Contoh     : " << ex << "\n";
            } else {
                std::cout << "\n[TIDAK DITEMUKAN] Istilah persis \"" << query << "\" belum ada.\n";
                auto suggestEn = cryptoToIndo.autocomplete(query, 5);
                auto suggestId = indoToCrypto.autocomplete(query, 5);
                if (!suggestEn.empty() || !suggestId.empty()) {
                    std::cout << "Mungkin maksud Anda: ";
                    for (const auto& s : suggestEn) std::cout << "[" << s << "] ";
                    for (const auto& s : suggestId) std::cout << "[" << s << "] ";
                    std::cout << "\n";
                }
            }
        } else if (choice == 2) {
            std::string prefix;
            std::cout << "Ketik awalan/potongan kata: ";
            std::getline(std::cin, prefix);

            auto matchesEn = cryptoToIndo.autocomplete(prefix, 8);
            auto matchesId = indoToCrypto.autocomplete(prefix, 8);

            std::cout << "\nSaran (Kripto/EN): ";
            if (matchesEn.empty()) std::cout << "-";
            for (size_t i = 0; i < matchesEn.size(); ++i) {
                std::cout << matchesEn[i] << (i + 1 < matchesEn.size() ? ", " : "");
            }

            std::cout << "\nSaran (Indonesia): ";
            if (matchesId.empty()) std::cout << "-";
            for (size_t i = 0; i < matchesId.size(); ++i) {
                std::cout << matchesId[i] << (i + 1 < matchesId.size() ? ", " : "");
            }
            std::cout << "\n";
        } else if (choice == 3) {
            std::string en, id, cat, ex;
            std::cout << "Istilah Kripto/EN : "; std::getline(std::cin, en);
            std::cout << "Terjemahan ID     : "; std::getline(std::cin, id);
            std::cout << "Kategori          : "; std::getline(std::cin, cat);
            std::cout << "Contoh Kalimat    : "; std::getline(std::cin, ex);

            size_t oldCap = cryptoToIndo.getCapacity();
            cryptoToIndo.insertEntry(en, id, cat.empty() ? "Umum" : cat, ex, nullptr);
            indoToCrypto.insertEntry(id, en, cat.empty() ? "Umum" : cat, ex, nullptr);

            std::cout << "[SUKSES] Istilah ditambahkan! Kapasitas tabel: "
                      << oldCap << " -> " << cryptoToIndo.getCapacity() << "\n";
        } else if (choice == 4) {
            std::string target;
            std::cout << "Masukkan istilah yang akan dihapus: ";
            std::getline(std::cin, target);

            std::string disp, trans, cat, ex;
            EasterEgg* egg = nullptr;
            if (cryptoToIndo.searchEntry(target, disp, trans, cat, ex, egg)) {
                cryptoToIndo.remove(target);
                indoToCrypto.remove(trans);
                std::cout << "[TERHAPUS] \"" << disp << "\" beserta padanannya dihapus dari kedua HashMap.\n";
            } else if (indoToCrypto.searchEntry(target, disp, trans, cat, ex, egg)) {
                indoToCrypto.remove(target);
                cryptoToIndo.remove(trans);
                std::cout << "[TERHAPUS] \"" << disp << "\" beserta padanannya dihapus dari kedua HashMap.\n";
            } else {
                std::cout << "[GAGAL] Istilah tidak ditemukan.\n";
            }
        } else if (choice == 5) {
            printMapStats("CustomHashMap (Kripto -> Indonesia)", cryptoToIndo);
            printBucketVisualizer(cryptoToIndo);
        } else if (choice == 6) {
            printAllDictionaryEntries(cryptoToIndo);
        }
    }

    return 0;
}