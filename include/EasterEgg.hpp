#pragma once

#include <SDL.h>
#include "../libs/imgui/imgui.h"

/**
 * ============================================================================
 * INTERFACE DASAR EASTER EGG (GIMMICK)
 * ============================================================================
 * Kontrak polimorfisme untuk seluruh aksi visual gimmick Kelompok 8.
 * Setiap jenis gimmick mengimplementasikan renderUI() dan onTrigger() sendiri.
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
};
