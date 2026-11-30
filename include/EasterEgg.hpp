#pragma once

#include <SDL.h>
#include "../libs/imgui/imgui.h"

/**
 * ============================================================================
 * INTERFACE DASAR EASTER EGG (GIMMICK)
 * ============================================================================
 * Kontrak polimorfisme untuk seluruh aksi gimmick Kelompok 8.
 * main.cpp hanya memegang pointer EasterEgg* lalu memanggil fungsi virtual di
 * bawah ini, sehingga tidak ada rantai if-else per jenis gimmick.
 */
class EasterEgg {
public:
    virtual ~EasterEgg() = default;

    // Dipanggil sekali ketika kata kunci gimmick baru saja ditemukan
    virtual void onTrigger() {}

    // Dipanggil setiap frame untuk me-render tampilan visual pada panel gimmick
    virtual void renderUI(SDL_Renderer* renderer) = 0;

    // Nama/label gimmick untuk ditampilkan di UI
    virtual const char* getName() const = 0;

    // Intensitas guncangan layar (pixel). 0 = tidak ada guncangan.
    // Gimmick tertentu meng-override fungsi ini untuk efek "screen shake".
    virtual float getScreenShake() const { return 0.0f; }
};
