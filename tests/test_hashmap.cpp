#define SDL_MAIN_HANDLED
#include <cassert>
#include <iostream>
#include <string>
#include <vector>

// Minimal stub agar HashMap.hpp bisa di-test unit-level tanpa window SDL
#include "../include/HashMap.hpp"

class DummyEgg : public EasterEgg {
public:
    int id;
    explicit DummyEgg(int i) : id(i) {}
    void renderUI(SDL_Renderer* renderer) override { (void)renderer; }
    const char* getName() const override { return "Dummy"; }
};

int main() {
    CustomHashMap map(5); // Mulai kecil untuk memicu dynamic rehashing
    assert(map.getCapacity() == 5);
    assert(map.getSize() == 0);

    DummyEgg egg1(1);
    DummyEgg egg2(2);

    // 1. Insert dasar + case-insensitive search
    map.insertEntry("To The Moon", "Harga Naik Meroket", "Slang", "Contoh 1", &egg1);
    map.insertEntry("Cut Loss", "Jual Rugi", "Risiko", "Contoh 2", &egg2);

    std::string trans;
    EasterEgg* outEgg = nullptr;
    assert(map.search("to the moon", trans, outEgg));
    assert(trans == "Harga Naik Meroket");
    assert(outEgg == &egg1);

    assert(map.search("CUT LOSS", trans, outEgg));
    assert(trans == "Jual Rugi");
    assert(outEgg == &egg2);

    // 2. Pencarian kata tidak ada
    assert(!map.search("Tidak Ada", trans, outEgg));

    // 3. Update key yang sama tidak menambah size
    map.insertEntry("to the moon", "Meroket Tajam", "Slang", "Update", &egg1);
    assert(map.getSize() == 2);
    assert(map.search("To The Moon", trans, outEgg));
    assert(trans == "Meroket Tajam");

    // 4. Trigger Dynamic Rehashing (kapasitas awal 5, load factor > 0.75 saat elemen ke-4)
    for (int i = 0; i < 20; ++i) {
        map.insert("Kata_" + std::to_string(i), "Arti_" + std::to_string(i), nullptr);
    }
    assert(map.getSize() == 22);
    assert(map.getCapacity() > 22); // Kapasitas sudah rehash berkali-kali
    assert(map.getRehashCount() >= 2);
    assert(map.getLoadFactor() <= 0.75);

    // Pastikan semua key lama & baru tetap ditemukan setelah rehash
    assert(map.search("To The Moon", trans, outEgg));
    assert(trans == "Meroket Tajam");
    for (int i = 0; i < 20; ++i) {
        assert(map.search("kata_" + std::to_string(i), trans, outEgg));
        assert(trans == "Arti_" + std::to_string(i));
    }

    // 5. Autocomplete test
    std::vector<std::string> ac = map.autocomplete("kata_1", 15);
    assert(!ac.empty());

    // 5b. Pengujian operasi Remove (head, middle/tail, dan key tidak ada)
    assert(map.remove("Kata_0"));
    assert(!map.search("Kata_0", trans, outEgg));
    assert(map.getSize() == 21);
    assert(!map.remove("Key_Yang_Tidak_Pernah_Ada"));   

    // 6. Clear & re-insert test
    map.clear();
    assert(map.getSize() == 0);
    assert(!map.search("To The Moon", trans, outEgg));

    std::cout << "[PASS] Semua unit test CustomHashMap berhasil (rehash="
              << "verified, case-insensitive, chaining, autocomplete)!" << std::endl;
    return 0;
}
