#pragma once

#include <cctype>
#include <string>
#include "HashMap.hpp"

/**
 * ============================================================================
 * KAMUS DUA ARAH (English <-> Indonesia)
 * ============================================================================
 * Terdiri dari dua CustomHashMap:
 *   enToId : key = istilah English,   value = padanan Indonesia
 *   idToEn : key = padanan Indonesia, value = istilah English
 * Keduanya menyimpan pointer EasterEgg* yang sama, sehingga gimmick tetap
 * muncul dari arah mana pun kata dicari.
 */
struct Dictionary {
    CustomHashMap enToId{11};
    CustomHashMap idToEn{11};

    static std::string lower(const std::string& s) {
        std::string out = s;
        for (char& ch : out) ch = static_cast<char>(std::tolower(static_cast<unsigned char>(ch)));
        return out;
    }

    // Tambah / perbarui pasangan istilah. Jika pasangan lama berubah, key lama di
    // arah sebaliknya dihapus agar kedua hash map tidak menyimpan data basi.
    // Return: true jika salah satu hash map melakukan rehash.
    bool addTerm(const std::string& en, const std::string& id, const std::string& category,
                 const std::string& description, const std::string& example, EasterEgg* egg) {
        if (en.empty() || id.empty()) return false;
        size_t rehashBefore = enToId.getRehashCount() + idToEn.getRehashCount();

        CustomHashMap::Entry old;
        if (enToId.searchEntry(en, old) && lower(old.translation) != lower(id)) {
            idToEn.remove(old.translation);   // "en" dulu berpasangan dengan ID lain
        }
        if (idToEn.searchEntry(id, old) && lower(old.translation) != lower(en)) {
            enToId.remove(old.translation);   // "id" dulu berpasangan dengan EN lain
        }

        enToId.insertEntry(en, id, category, description, example, egg);
        idToEn.insertEntry(id, en, category, description, example, egg);

        return enToId.getRehashCount() + idToEn.getRehashCount() > rehashBefore;
    }

    // Hapus sebuah istilah beserta pasangannya dari KEDUA hash map.
    // keyIsEnglish = true jika key adalah istilah English (dicari di enToId).
    bool removeTerm(const std::string& key, bool keyIsEnglish) {
        CustomHashMap& primary = keyIsEnglish ? enToId : idToEn;
        CustomHashMap& reverse = keyIsEnglish ? idToEn : enToId;
        CustomHashMap::Entry e;
        if (!primary.searchEntry(key, e)) return false;
        primary.remove(key);
        reverse.remove(e.translation);
        return true;
    }
};
