#pragma once

struct SDL_Renderer;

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