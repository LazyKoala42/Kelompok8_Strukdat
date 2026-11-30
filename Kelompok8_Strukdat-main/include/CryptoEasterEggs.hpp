#pragma once

#include <SDL.h>
#include <algorithm>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <string>
#include "../libs/stb_image.h"
#include "EasterEgg.hpp"
#include "SoundFX.hpp"

/**
 * ============================================================================
 * IMPLEMENTASI POLIMORFISME EASTER EGG - KELOMPOK 8 (TO THE MOON)
 * ============================================================================
 * Seluruh class di bawah adalah turunan EasterEgg. main.cpp tidak mengenal
 * jenisnya; ia hanya memanggil onTrigger(), renderUI(), getName(), dan
 * getScreenShake() lewat pointer EasterEgg* (polimorfisme).
 *
 *  Tag data         Class                      Jenis efek
 *  --------------   ------------------------   --------------------------------
 *  rocket           MoonshotRocketEgg          Animasi + hitung mundur + suara
 *  coin             CoinWalletEgg              Animasi koin masuk dompet + saldo
 *  crash            SupportBreakdownEgg        Grafik candlestick + screen shake
 *  panic            PanicTerminalEgg           Terminal log panik + gauge
 *  whale            WhaleSonarEgg              Radar sonar + tekstur SDL buatan
 *  diamond          DiamondHandsEgg            Grafik anjlok lalu pulih + berlian
 *  meme_pucuk       TopBuyerMemeEgg            GAMBAR PNG + animasi overlay
 *  meme_sideways    SidewaysMemeEgg            GAMBAR PNG + animasi overlay
 *  scam             ScamShieldEgg              Sirene + shake + checklist 2L
 *  compound         CompoundGrowthEgg          KALKULATOR interaktif + grafik
 */

namespace eggutil {

constexpr float PI_F = 3.14159265f;

inline float now() { return static_cast<float>(ImGui::GetTime()); }

// Format angka menjadi "1.250.000" (pemisah ribuan ala Indonesia)
inline std::string formatThousands(long long value) {
    bool negative = value < 0;
    unsigned long long v = negative ? static_cast<unsigned long long>(-value) : static_cast<unsigned long long>(value);
    std::string digits = std::to_string(v);
    std::string out;
    int counter = 0;
    for (int i = static_cast<int>(digits.size()) - 1; i >= 0; --i) {
        out.insert(out.begin(), digits[static_cast<size_t>(i)]);
        if (++counter % 3 == 0 && i > 0) out.insert(out.begin(), '.');
    }
    return negative ? "-" + out : out;
}

// Kanvas gambar: area kosong di panel gimmick yang di-clip agar tidak bocor
struct Canvas {
    ImVec2 pos;
    ImVec2 size;
    ImDrawList* dl;

    static Canvas begin(float minHeight, float reserveBottom = 0.0f) {
        Canvas c;
        c.pos = ImGui::GetCursorScreenPos();
        c.size = ImGui::GetContentRegionAvail();
        c.size.y -= reserveBottom;
        if (c.size.x < 220.0f) c.size.x = 220.0f;
        if (c.size.y < minHeight) c.size.y = minHeight;
        c.dl = ImGui::GetWindowDrawList();
        c.dl->PushClipRect(c.pos, c.max(), true);
        return c;
    }

    ImVec2 max() const { return ImVec2(pos.x + size.x, pos.y + size.y); }
    ImVec2 at(float fx, float fy) const { return ImVec2(pos.x + size.x * fx, pos.y + size.y * fy); }

    void frame(ImU32 bg, ImU32 border, float thickness = 1.5f) const {
        dl->AddRectFilled(pos, max(), bg, 8.0f);
        dl->AddRect(pos, max(), border, 8.0f, 0, thickness);
    }

    void end() const {
        dl->PopClipRect();
        ImGui::Dummy(size);
    }
};

} // namespace eggutil

// ============================================================================
// 1. MOONSHOT ROCKET - hitung mundur 3..2..1 lalu roket meluncur ke bulan
// ============================================================================
class MoonshotRocketEgg : public EasterEgg {
private:
    SoundFX* sfx;
    float triggerTime = 0.0f;
    static constexpr float COUNTDOWN = 1.5f;

public:
    explicit MoonshotRocketEgg(SoundFX* soundFx = nullptr) : sfx(soundFx) {}

    const char* getName() const override { return "Moonshot Rocket Launch"; }

    void onTrigger() override {
        triggerTime = eggutil::now();
        if (sfx) sfx->playRocketLaunch();
    }

    void renderUI(SDL_Renderer* renderer) override {
        (void)renderer;
        float elapsed = eggutil::now() - triggerTime;
        bool counting = elapsed < COUNTDOWN;
        float flight = counting ? 0.0f : std::fmod(elapsed - COUNTDOWN, 4.5f) / 4.5f;

        ImGui::TextColored(ImVec4(0.20f, 0.95f, 0.55f, 1.0f), "[GIMMICK AKTIF] MOONSHOT: ROKET MELUNCUR!");
        ImGui::Text("Ketinggian: %s km / 384.400 km",
                    eggutil::formatThousands(static_cast<long long>(flight * 384400.0f)).c_str());

        eggutil::Canvas c = eggutil::Canvas::begin(220.0f);
        c.frame(IM_COL32(10, 14, 28, 255), IM_COL32(45, 195, 120, 180));
        ImDrawList* dl = c.dl;

        // Bintang berkelip
        for (int i = 0; i < 32; ++i) {
            float sx = c.pos.x + std::fmod(i * 73.1f + 19.0f, c.size.x);
            float sy = c.pos.y + std::fmod(i * 41.7f + 13.0f, c.size.y);
            int alpha = 120 + static_cast<int>(120.0f * (0.5f + 0.5f * std::sin(elapsed * 3.0f + i)));
            dl->AddCircleFilled(ImVec2(sx, sy), (i % 3 == 0) ? 2.2f : 1.3f, IM_COL32(235, 245, 255, alpha));
        }

        // Bulan di kanan atas
        ImVec2 moon(c.pos.x + c.size.x - 62.0f, c.pos.y + 54.0f);
        dl->AddCircleFilled(moon, 36.0f, IM_COL32(250, 225, 135, 50));
        dl->AddCircleFilled(moon, 28.0f, IM_COL32(245, 232, 180, 255));
        dl->AddCircleFilled(ImVec2(moon.x - 9.0f, moon.y - 6.0f), 6.0f, IM_COL32(215, 198, 145, 255));
        dl->AddCircleFilled(ImVec2(moon.x + 10.0f, moon.y + 7.0f), 4.5f, IM_COL32(215, 198, 145, 255));

        // Landasan peluncuran
        dl->AddRectFilled(ImVec2(c.pos.x + 30.0f, c.pos.y + c.size.y - 22.0f),
                          ImVec2(c.pos.x + 110.0f, c.pos.y + c.size.y - 14.0f), IM_COL32(90, 100, 120, 255), 2.0f);

        float rx = c.pos.x + 65.0f + flight * (c.size.x - 140.0f);
        float ry = (c.pos.y + c.size.y - 45.0f) - flight * (c.size.y - 105.0f);
        if (counting) {
            rx += std::sin(elapsed * 60.0f) * 1.5f;   // Roket bergetar sebelum lepas landas
        } else {
            ry += std::sin(elapsed * 18.0f) * 2.0f;
            for (int s = 1; s <= 6; ++s) {           // Jejak asap
                float t = s * 9.0f;
                dl->AddCircleFilled(ImVec2(rx - t * 0.9f, ry + t * 0.55f), 10.0f - s * 1.1f,
                                    IM_COL32(200, 210, 225, 170 - s * 22));
            }
            float flameLen = 18.0f + 8.0f * std::sin(elapsed * 30.0f);
            dl->AddTriangleFilled(ImVec2(rx - 8, ry + 8),
                                  ImVec2(rx - 18 - flameLen, ry + 20 + flameLen * 0.4f),
                                  ImVec2(rx + 2, ry + 18), IM_COL32(255, 130, 20, 240));
        }

        // Badan roket
        dl->AddTriangleFilled(ImVec2(rx + 26, ry - 20), ImVec2(rx - 10, ry - 4), ImVec2(rx + 6, ry + 14),
                              IM_COL32(240, 245, 255, 255));
        dl->AddCircleFilled(ImVec2(rx + 6, ry - 4), 5.0f, IM_COL32(40, 180, 255, 255));

        if (counting) {
            int number = 3 - static_cast<int>(elapsed / 0.5f);
            char buf[8];
            std::snprintf(buf, sizeof(buf), "%d", number);
            ImVec2 center = c.at(0.5f, 0.45f);
            dl->AddCircleFilled(center, 42.0f, IM_COL32(20, 60, 40, 220));
            dl->AddCircle(center, 42.0f, IM_COL32(80, 255, 160, 255), 0, 3.0f);
            ImGui::SetWindowFontScale(3.0f);
            ImVec2 ts = ImGui::CalcTextSize(buf);
            dl->AddText(ImGui::GetFont(), ImGui::GetFontSize(), ImVec2(center.x - ts.x * 0.5f, center.y - ts.y * 0.5f),
                        IM_COL32(120, 255, 180, 255), buf);
            ImGui::SetWindowFontScale(1.0f);
        }

        dl->AddText(ImVec2(c.pos.x + 14, c.pos.y + 14), IM_COL32(80, 255, 160, 255),
                    counting ? "T-MINUS... SIAPKAN MENTAL" : "MOONSHOT MODE: +1.000% (katanya)");
        c.end();
    }
};

// ============================================================================
// 2. COIN WALLET - koin berjatuhan masuk dompet, saldo bertambah
// ============================================================================
class CoinWalletEgg : public EasterEgg {
private:
    SoundFX* sfx;
    float triggerTime = 0.0f;

public:
    explicit CoinWalletEgg(SoundFX* soundFx = nullptr) : sfx(soundFx) {}

    const char* getName() const override { return "Coin Drop Wallet"; }

    void onTrigger() override {
        triggerTime = eggutil::now();
        if (sfx) sfx->playCoinDrop();
    }

    void renderUI(SDL_Renderer* renderer) override {
        (void)renderer;
        float elapsed = eggutil::now() - triggerTime;
        long long coins = static_cast<long long>(std::min(elapsed, 8.0f) * 6.0f);
        long long balance = 1000000LL + coins * 250000LL;

        ImGui::TextColored(ImVec4(0.98f, 0.84f, 0.22f, 1.0f), "[GIMMICK AKTIF] KOIN CUAN MASUK DOMPET!");
        ImGui::Text("Saldo dompet: Rp %s", eggutil::formatThousands(balance).c_str());

        eggutil::Canvas c = eggutil::Canvas::begin(220.0f);
        c.frame(IM_COL32(12, 26, 18, 255), IM_COL32(25, 200, 110, 200));
        ImDrawList* dl = c.dl;

        // Dompet di bawah tengah
        float walletW = std::min(260.0f, c.size.x * 0.6f);
        float walletTop = c.pos.y + c.size.y - 70.0f;
        ImVec2 wMin(c.pos.x + (c.size.x - walletW) * 0.5f, walletTop);
        ImVec2 wMax(wMin.x + walletW, c.pos.y + c.size.y - 12.0f);

        // Koin jatuh lurus ke mulut dompet lalu "hilang" ke dalamnya
        for (int i = 0; i < 16; ++i) {
            float speed = 90.0f + (i % 4) * 30.0f;
            float fall = walletTop - c.pos.y + 20.0f;
            float y = c.pos.y - 15.0f + std::fmod(elapsed * speed + i * 47.0f, fall);
            float x = wMin.x + 18.0f + std::fmod(i * 61.0f, walletW - 36.0f);
            dl->AddCircleFilled(ImVec2(x, y), 10.0f, IM_COL32(245, 195, 40, 240));
            dl->AddCircle(ImVec2(x, y), 7.0f, IM_COL32(255, 235, 130, 255), 0, 1.5f);
            dl->AddText(ImVec2(x - 3.5f, y - 7.0f), IM_COL32(95, 60, 0, 255), "$");
        }

        // Badan dompet digambar setelah koin agar koin tampak masuk ke dalam
        dl->AddRectFilled(wMin, wMax, IM_COL32(120, 70, 35, 255), 10.0f);
        dl->AddRect(wMin, wMax, IM_COL32(200, 140, 80, 255), 10.0f, 0, 2.0f);
        dl->AddRectFilled(ImVec2(wMax.x - 46.0f, wMin.y + 14.0f), ImVec2(wMax.x + 4.0f, wMin.y + 40.0f),
                          IM_COL32(150, 90, 45, 255), 6.0f);
        dl->AddCircleFilled(ImVec2(wMax.x - 20.0f, wMin.y + 27.0f), 5.0f, IM_COL32(245, 200, 60, 255));
        dl->AddText(ImVec2(wMin.x + 14.0f, wMin.y + 20.0f), IM_COL32(255, 230, 170, 255), "DOMPET CUAN");

        // Teks "+Rp" yang melayang naik
        float floatY = std::fmod(elapsed * 40.0f, 60.0f);
        dl->AddText(ImVec2(wMax.x + 10.0f, wMin.y - floatY), IM_COL32(120, 255, 160, 255 - static_cast<int>(floatY * 4.0f)),
                    "+Rp 250.000");
        c.end();
    }
};

// ============================================================================
// 3. SUPPORT BREAKDOWN - candlestick hijau lalu merah jebol + guncangan layar
// ============================================================================
class SupportBreakdownEgg : public EasterEgg {
private:
    SoundFX* sfx;
    float triggerTime = -100.0f;

public:
    explicit SupportBreakdownEgg(SoundFX* soundFx = nullptr) : sfx(soundFx) {}

    const char* getName() const override { return "Support Breakdown Crash"; }

    void onTrigger() override {
        triggerTime = eggutil::now();
        if (sfx) sfx->playCrashAlert();
    }

    // Guncangan kuat sesaat ketika support jebol, lalu mereda
    float getScreenShake() const override {
        float t = eggutil::now() - triggerTime;
        return (t >= 0.0f && t < 0.8f) ? 8.0f * (1.0f - t / 0.8f) : 0.0f;
    }

    void renderUI(SDL_Renderer* renderer) override {
        (void)renderer;
        float elapsed = eggutil::now() - triggerTime;
        float progress = std::min(1.0f, elapsed / 1.4f);

        ImGui::TextColored(ImVec4(0.95f, 0.25f, 0.30f, 1.0f), "[GIMMICK AKTIF] SUPPORT JEBOL, HARGA BERGURGURAN!");
        ImGui::Text("Floating loss: -%.1f%% (waktunya evaluasi strategi)", progress * 87.5f);

        eggutil::Canvas c = eggutil::Canvas::begin(220.0f);
        c.frame(IM_COL32(22, 12, 16, 255), IM_COL32(225, 55, 70, 200));
        ImDrawList* dl = c.dl;

        for (int g = 1; g < 5; ++g) {
            float gy = c.pos.y + (c.size.y / 5.0f) * g;
            dl->AddLine(ImVec2(c.pos.x, gy), ImVec2(c.pos.x + c.size.x, gy), IM_COL32(65, 35, 42, 120));
        }

        // Garis support (putus-putus) yang ditembus harga
        float supportY = c.pos.y + 24.0f + 0.33f * (c.size.y - 48.0f);
        for (float x = c.pos.x + 6.0f; x < c.pos.x + c.size.x; x += 16.0f) {
            dl->AddLine(ImVec2(x, supportY), ImVec2(x + 8.0f, supportY), IM_COL32(250, 200, 60, 200), 2.0f);
        }
        dl->AddText(ImVec2(c.pos.x + c.size.x - 80.0f, supportY - 18.0f), IM_COL32(250, 200, 60, 255), "SUPPORT");

        const int numCandles = 12;
        float stepX = (c.size.x - 40.0f) / numCandles;
        const float heights[numCandles] = {0.70f, 0.62f, 0.55f, 0.44f, 0.32f, 0.25f,
                                           0.35f, 0.58f, 0.76f, 0.86f, 0.91f, 0.94f};

        for (int i = 0; i < numCandles; ++i) {
            float cx = c.pos.x + 22.0f + i * stepX + stepX * 0.5f;
            bool isGreen = (i < 6);
            float openFrac = (i == 0) ? 0.75f : heights[i - 1];
            float closeFrac = heights[i];
            if (!isGreen) {
                closeFrac = openFrac + (closeFrac - openFrac) * progress;
            }

            float y1 = c.pos.y + 24.0f + openFrac * (c.size.y - 48.0f);
            float y2 = c.pos.y + 24.0f + closeFrac * (c.size.y - 48.0f);
            float topY = std::min(y1, y2);
            float botY = std::max(y1, y2);
            if (botY - topY < 4.0f) botY = topY + 4.0f;

            ImU32 col = isGreen ? IM_COL32(30, 200, 115, 255) : IM_COL32(235, 50, 65, 255);
            dl->AddLine(ImVec2(cx, topY - 8.0f), ImVec2(cx, botY + 8.0f), col, 2.0f);
            dl->AddRectFilled(ImVec2(cx - stepX * 0.28f, topY), ImVec2(cx + stepX * 0.28f, botY), col, 1.0f);
        }

        bool blink = std::fmod(elapsed * 4.0f, 2.0f) < 1.0f;
        dl->AddText(ImVec2(c.pos.x + 14, c.pos.y + 12), blink ? IM_COL32(255, 95, 105, 255) : IM_COL32(255, 200, 200, 255),
                    "BREAKDOWN! SUPPORT TIDAK BERTAHAN");
        c.end();
    }
};

// ============================================================================
// 4. PANIC TERMINAL - log panik bergulir + gauge Fear & Greed
// ============================================================================
class PanicTerminalEgg : public EasterEgg {
private:
    SoundFX* sfx;
    float triggerTime = 0.0f;

public:
    explicit PanicTerminalEgg(SoundFX* soundFx = nullptr) : sfx(soundFx) {}

    const char* getName() const override { return "Panic Sell Terminal"; }

    void onTrigger() override {
        triggerTime = eggutil::now();
        if (sfx) sfx->playPanicBeep();
    }

    void renderUI(SDL_Renderer* renderer) override {
        (void)renderer;
        float elapsed = eggutil::now() - triggerTime;
        bool blink = std::fmod(elapsed * 3.0f, 2.0f) < 1.0f;

        ImGui::TextColored(ImVec4(1.0f, 0.72f, 0.15f, 1.0f), "[GIMMICK AKTIF] TERMINAL PANIK & VOLATILITAS!");

        eggutil::Canvas c = eggutil::Canvas::begin(240.0f);
        ImU32 bgCol = blink ? IM_COL32(45, 16, 16, 255) : IM_COL32(24, 14, 18, 255);
        ImU32 borderCol = blink ? IM_COL32(255, 70, 70, 255) : IM_COL32(255, 185, 40, 220);
        c.frame(bgCol, borderCol, 2.5f);
        ImDrawList* dl = c.dl;

        // Log terminal yang muncul satu per satu
        static const char* LOGS[] = {
            "> 09:00:01  SELL 2.000 lot @ MARKET ... FILLED",
            "> 09:00:02  Grup WA: \"JUAL SEMUA SEKARANG!!!\"",
            "> 09:00:03  Harga -7%  | antrean jual menumpuk",
            "> 09:00:04  Notifikasi: portofolio merah 23 baris",
            "> 09:00:05  Analis: \"tenang, ini cuma koreksi\"",
            "> 09:00:06  SELL 500 lot ... harga turun lagi -3%",
            "> 09:00:07  TIP: pakai rencana, bukan perasaan.",
        };
        const int total = static_cast<int>(sizeof(LOGS) / sizeof(LOGS[0]));
        int shown = std::min(total, 1 + static_cast<int>(elapsed / 0.6f));
        int first = std::max(0, shown - 5);
        for (int i = first; i < shown; ++i) {
            ImU32 col = (i == shown - 1) ? IM_COL32(255, 230, 120, 255) : IM_COL32(200, 160, 150, 220);
            dl->AddText(ImVec2(c.pos.x + 14.0f, c.pos.y + 12.0f + (i - first) * 18.0f), col, LOGS[i]);
        }

        ImVec2 center(c.pos.x + c.size.x * 0.5f, c.pos.y + c.size.y * 0.88f);
        float radius = std::min(c.size.x * 0.30f, c.size.y * 0.38f);

        dl->PathArcTo(center, radius, 3.14159f, 4.188f, 16);
        dl->PathStroke(IM_COL32(235, 55, 65, 255), 0, 10.0f);
        dl->PathArcTo(center, radius, 4.188f, 5.235f, 16);
        dl->PathStroke(IM_COL32(245, 185, 50, 255), 0, 10.0f);
        dl->PathArcTo(center, radius, 5.235f, 6.283f, 16);
        dl->PathStroke(IM_COL32(45, 200, 115, 255), 0, 10.0f);

        float angle = 3.45f + 0.35f * std::sin(elapsed * 10.0f);
        ImVec2 tip(center.x + std::cos(angle) * (radius - 10.0f), center.y + std::sin(angle) * (radius - 10.0f));
        dl->AddLine(center, tip, IM_COL32(255, 255, 255, 255), 3.0f);
        dl->AddCircleFilled(center, 6.0f, IM_COL32(255, 210, 80, 255));
        dl->AddText(ImVec2(center.x - radius - 10.0f, center.y - 18.0f), IM_COL32(255, 120, 120, 255), "TAKUT");
        dl->AddText(ImVec2(center.x + radius - 30.0f, center.y - 18.0f), IM_COL32(120, 255, 160, 255), "SERAKAH");

        c.end();
    }
};

// ============================================================================
// 5. WHALE SONAR - radar on-chain dengan tekstur koin pixel-art buatan sendiri
// ============================================================================
class WhaleSonarEgg : public EasterEgg {
private:
    SoundFX* sfx;
    float triggerTime = 0.0f;
    SDL_Texture* coinBadgeTex = nullptr;

    void ensureBadgeTexture(SDL_Renderer* renderer) {
        if (coinBadgeTex || !renderer) return;
        constexpr int W = 16;
        constexpr int H = 16;
        uint32_t pixels[W * H];
        for (int y = 0; y < H; ++y) {
            for (int x = 0; x < W; ++x) {
                float dx = x - 7.5f;
                float dy = y - 7.5f;
                float dist = std::sqrt(dx * dx + dy * dy);
                if (dist <= 6.8f) {
                    if (dist >= 5.3f) {
                        pixels[y * W + x] = 0xD99A1EFF;   // Ring emas gelap (RGBA8888)
                    } else if ((x == 7 || x == 8) && y >= 4 && y <= 11) {
                        pixels[y * W + x] = 0xF7D66BFF;   // Simbol batang terang
                    } else {
                        pixels[y * W + x] = 0xF5B82EFF;   // Emas utama
                    }
                } else {
                    pixels[y * W + x] = 0x00000000;
                }
            }
        }
        coinBadgeTex = SDL_CreateTexture(renderer, SDL_PIXELFORMAT_RGBA8888, SDL_TEXTUREACCESS_STATIC, W, H);
        if (coinBadgeTex) {
            SDL_SetTextureBlendMode(coinBadgeTex, SDL_BLENDMODE_BLEND);
            SDL_UpdateTexture(coinBadgeTex, nullptr, pixels, W * static_cast<int>(sizeof(uint32_t)));
        }
    }

public:
    explicit WhaleSonarEgg(SoundFX* soundFx = nullptr) : sfx(soundFx) {}

    ~WhaleSonarEgg() override {
        if (coinBadgeTex) {
            SDL_DestroyTexture(coinBadgeTex);
            coinBadgeTex = nullptr;
        }
    }

    const char* getName() const override { return "Whale Alert Sonar"; }

    void onTrigger() override {
        triggerTime = eggutil::now();
        if (sfx) sfx->playSonarPing();
    }

    void renderUI(SDL_Renderer* renderer) override {
        ensureBadgeTexture(renderer);
        float t = eggutil::now();
        float elapsed = t - triggerTime;

        ImGui::TextColored(ImVec4(0.25f, 0.85f, 1.0f, 1.0f), "[GIMMICK AKTIF] WHALE RADAR ON-CHAIN!");
        if (coinBadgeTex) {
            ImGui::Image((ImTextureID)(intptr_t)coinBadgeTex, ImVec2(20, 20));
            ImGui::SameLine();
        }
        int detected = std::min(3, 1 + static_cast<int>(elapsed / 1.2f));
        ImGui::Text("Whale terdeteksi: %d  (10.000 BTC -> cold wallet)", detected);

        eggutil::Canvas c = eggutil::Canvas::begin(200.0f);
        c.frame(IM_COL32(8, 22, 34, 255), IM_COL32(40, 180, 235, 190));
        ImDrawList* dl = c.dl;

        ImVec2 center(c.pos.x + c.size.x * 0.5f, c.pos.y + c.size.y * 0.54f);
        float maxR = std::min(c.size.x, c.size.y) * 0.40f;

        for (int r = 1; r <= 3; ++r) {
            dl->AddCircle(center, (maxR / 3.0f) * r, IM_COL32(30, 130, 175, 140), 32, 1.2f);
        }
        dl->AddLine(ImVec2(center.x - maxR, center.y), ImVec2(center.x + maxR, center.y), IM_COL32(30, 130, 175, 110));
        dl->AddLine(ImVec2(center.x, center.y - maxR), ImVec2(center.x, center.y + maxR), IM_COL32(30, 130, 175, 110));

        float angle = t * 2.2f;
        // Ekor sapuan radar (beberapa garis memudar)
        for (int k = 0; k < 8; ++k) {
            float a = angle - k * 0.06f;
            dl->AddLine(center, ImVec2(center.x + std::cos(a) * maxR, center.y + std::sin(a) * maxR),
                        IM_COL32(70, 235, 255, 255 - k * 30), 2.5f - k * 0.25f);
        }

        // Titik paus muncul bertahap
        const ImVec2 whales[3] = {ImVec2(0.48f, -0.35f), ImVec2(-0.55f, 0.20f), ImVec2(0.15f, 0.62f)};
        const char* labels[3] = {"WHALE!", "WHALE!", "WHALE!"};
        for (int i = 0; i < detected; ++i) {
            float pingAlpha = 0.5f + 0.5f * std::sin(t * 5.0f + i);
            ImVec2 p(center.x + maxR * whales[i].x, center.y + maxR * whales[i].y);
            dl->AddCircle(p, 6.0f + std::fmod(t * 12.0f + i * 5.0f, 18.0f), IM_COL32(80, 255, 200, 120));
            dl->AddCircleFilled(p, 6.0f, IM_COL32(80, 255, 200, static_cast<int>(255 * pingAlpha)));
            dl->AddText(ImVec2(p.x + 10, p.y - 7), IM_COL32(140, 255, 225, 255), labels[i]);
        }

        c.end();
    }
};

// ============================================================================
// 6. DIAMOND HANDS - animasi otomatis (berulang setiap 8 detik)
//    Fase 1 (0-5 dtk): harga anjlok, godaan jual bermunculan, berlian tetap
//                      digenggam dengan timer berjalan.
//    Fase 2 (5-8 dtk): harga pulih tajam, banner "LULUS" + kilau berlian.
// ============================================================================
class DiamondHandsEgg : public EasterEgg {
private:
    SoundFX* sfx;
    float triggerTime = -100.0f;
    bool successPlayed = false;
    static constexpr float HOLD = 5.0f;
    static constexpr float CYCLE = 8.0f;
    static constexpr int CRASH_POINTS = 40;
    static constexpr int RECOVER_POINTS = 20;

    // Harga (0 = atas kanvas, 1 = bawah) untuk titik ke-i grafik
    static float priceAt(int i) {
        if (i <= CRASH_POINTS) {
            float f = static_cast<float>(i) / CRASH_POINTS;
            return 0.30f + 0.52f * f + 0.05f * std::sin(i * 1.9f) * (1.0f - f * 0.5f);
        }
        float f = static_cast<float>(i - CRASH_POINTS) / RECOVER_POINTS;
        return 0.82f - 0.72f * f * (2.0f - f) + 0.02f * std::sin(i * 2.7f);
    }

    static void drawDiamond(ImDrawList* dl, ImVec2 c, float s, ImU32 fill, ImU32 edge) {
        ImVec2 p[5] = {ImVec2(c.x - 18 * s, c.y - 12 * s), ImVec2(c.x + 18 * s, c.y - 12 * s),
                       ImVec2(c.x + 28 * s, c.y),           ImVec2(c.x, c.y + 30 * s),
                       ImVec2(c.x - 28 * s, c.y)};
        dl->AddConvexPolyFilled(p, 5, fill);
        dl->AddPolyline(p, 5, edge, ImDrawFlags_Closed, 2.0f);
        dl->AddLine(p[4], p[2], edge, 1.5f);                              // Sabuk berlian
        dl->AddLine(ImVec2(c.x - 8 * s, c.y - 12 * s), ImVec2(c.x - 12 * s, c.y), edge, 1.0f);
        dl->AddLine(ImVec2(c.x + 8 * s, c.y - 12 * s), ImVec2(c.x + 12 * s, c.y), edge, 1.0f);
        dl->AddLine(ImVec2(c.x - 12 * s, c.y), p[3], edge, 1.0f);
        dl->AddLine(ImVec2(c.x + 12 * s, c.y), p[3], edge, 1.0f);
    }

public:
    explicit DiamondHandsEgg(SoundFX* soundFx = nullptr) : sfx(soundFx) {}

    const char* getName() const override { return "Diamond Hands Hold"; }

    void onTrigger() override {
        triggerTime = eggutil::now();
        successPlayed = false;
        if (sfx) sfx->playPanicBeep();
    }

    // Layar bergetar makin kuat selama fase menahan (hanya putaran pertama)
    float getScreenShake() const override {
        float t = eggutil::now() - triggerTime;
        return (t >= 0.0f && t < HOLD) ? 0.5f + t * 0.7f : 0.0f;
    }

    void renderUI(SDL_Renderer* renderer) override {
        (void)renderer;
        float total = eggutil::now() - triggerTime;
        float t = std::fmod(std::max(0.0f, total), CYCLE);
        bool holding = t < HOLD;
        if (!holding && !successPlayed) {
            successPlayed = true;
            if (sfx) sfx->playSuccess();
        }

        ImGui::TextColored(ImVec4(0.55f, 0.85f, 1.0f, 1.0f), "[GIMMICK AKTIF] DIAMOND HANDS: TAHAN, JANGAN DIJUAL!");
        if (holding) {
            ImGui::Text("Menahan aset... %.1f / %.0f detik  |  Harga: -%.0f%%", t, HOLD, t / HOLD * 52.0f);
        } else {
            ImGui::TextColored(ImVec4(0.3f, 1.0f, 0.55f, 1.0f), "Harga pulih! Hasil sabar: +%.0f%%",
                               std::min(1.0f, (t - HOLD) / 1.5f) * 120.0f);
        }

        eggutil::Canvas c = eggutil::Canvas::begin(240.0f);
        c.frame(IM_COL32(10, 18, 34, 255), IM_COL32(110, 190, 255, 200));
        ImDrawList* dl = c.dl;

        for (int g = 1; g < 5; ++g) {
            float gy = c.pos.y + (c.size.y / 5.0f) * g;
            dl->AddLine(ImVec2(c.pos.x, gy), ImVec2(c.pos.x + c.size.x, gy), IM_COL32(30, 45, 70, 140));
        }

        // Grafik harga digambar progresif mengikuti waktu
        int visible = holding ? static_cast<int>(t / HOLD * CRASH_POINTS)
                              : CRASH_POINTS + static_cast<int>(std::min(1.0f, (t - HOLD) / 1.5f) * RECOVER_POINTS);
        float chartW = c.size.x - 30.0f;
        auto pt = [&](int i) {
            return ImVec2(c.pos.x + 15.0f + chartW * i / (CRASH_POINTS + RECOVER_POINTS),
                          c.pos.y + 20.0f + priceAt(i) * (c.size.y - 40.0f));
        };
        for (int i = 1; i <= visible; ++i) {
            ImU32 col = (i <= CRASH_POINTS) ? IM_COL32(235, 70, 80, 255) : IM_COL32(45, 220, 120, 255);
            dl->AddLine(pt(i - 1), pt(i), col, 3.0f);
        }
        ImVec2 head = pt(std::max(0, visible));
        dl->AddCircleFilled(head, 5.0f, holding ? IM_COL32(255, 120, 120, 255) : IM_COL32(120, 255, 170, 255));

        // Berlian digenggam: bergetar saat menahan, berkilau saat lulus
        ImVec2 gem = c.at(0.80f, 0.70f);
        if (holding) {
            float shake = 1.0f + t * 0.8f;
            gem.x += std::sin(total * 47.0f) * shake;
            gem.y += std::cos(total * 39.0f) * shake;
        }
        float pulse = 1.0f + 0.08f * std::sin(total * 6.0f);
        dl->AddCircleFilled(gem, 44.0f * pulse, holding ? IM_COL32(60, 120, 220, 50) : IM_COL32(120, 230, 255, 80));
        drawDiamond(dl, gem, 1.2f * pulse, IM_COL32(120, 210, 255, 240), IM_COL32(235, 250, 255, 255));
        if (!holding) {
            for (int k = 0; k < 8; ++k) {
                float a = k * 0.785f + total * 2.0f;
                float r = 50.0f + 8.0f * std::sin(total * 5.0f + k);
                ImVec2 sp(gem.x + std::cos(a) * r, gem.y + std::sin(a) * r);
                dl->AddLine(ImVec2(sp.x - 5, sp.y), ImVec2(sp.x + 5, sp.y), IM_COL32(255, 255, 200, 255), 2.0f);
                dl->AddLine(ImVec2(sp.x, sp.y - 5), ImVec2(sp.x, sp.y + 5), IM_COL32(255, 255, 200, 255), 2.0f);
            }
        }

        // Cincin timer di sekeliling berlian
        float frac = holding ? t / HOLD : 1.0f;
        dl->PathArcTo(gem, 54.0f, -1.5708f, -1.5708f + frac * 6.2832f, 40);
        dl->PathStroke(holding ? IM_COL32(255, 200, 60, 255) : IM_COL32(80, 255, 160, 255), 0, 4.0f);

        if (holding) {
            static const char* TEMPTATIONS[] = {
                "JUAL SEKARANG?!", "Teman: \"cut aja bro\"", "-35% hari ini!",
                "Berita: pasar kacau", "Saldo tinggal setengah", "YAKIN MASIH TAHAN?",
            };
            // Dua popup godaan sekaligus, berganti setiap 0.8 detik
            for (int k = 0; k < 2; ++k) {
                int idx = (static_cast<int>(t / 0.8f) + k * 3) % 6;
                float appear = std::fmod(t, 0.8f) / 0.8f;
                ImVec2 p = c.at(0.08f + 0.22f * ((idx + k) % 3), 0.10f + 0.16f * ((idx * 2 + k) % 3));
                p.y -= appear * 6.0f;
                ImVec2 ts = ImGui::CalcTextSize(TEMPTATIONS[idx]);
                dl->AddRectFilled(ImVec2(p.x - 8, p.y - 5), ImVec2(p.x + ts.x + 8, p.y + ts.y + 5), IM_COL32(160, 30, 40, 235), 6.0f);
                dl->AddRect(ImVec2(p.x - 8, p.y - 5), ImVec2(p.x + ts.x + 8, p.y + ts.y + 5), IM_COL32(255, 120, 120, 255), 6.0f);
                dl->AddText(p, IM_COL32(255, 240, 240, 255), TEMPTATIONS[idx]);
            }
        } else {
            const char* msg = "LULUS! TANGAN BERLIAN SEJATI";
            ImVec2 mid = c.at(0.42f, 0.22f);
            ImVec2 ts = ImGui::CalcTextSize(msg);
            dl->AddRectFilled(ImVec2(mid.x - ts.x * 0.5f - 16, mid.y - 18), ImVec2(mid.x + ts.x * 0.5f + 16, mid.y + 18),
                              IM_COL32(20, 90, 60, 240), 8.0f);
            dl->AddRect(ImVec2(mid.x - ts.x * 0.5f - 16, mid.y - 18), ImVec2(mid.x + ts.x * 0.5f + 16, mid.y + 18),
                        IM_COL32(120, 255, 170, 255), 8.0f, 0, 2.0f);
            dl->AddText(ImVec2(mid.x - ts.x * 0.5f, mid.y - ts.y * 0.5f), IM_COL32(255, 255, 255, 255), msg);
        }
        c.end();
    }
};

// ============================================================================
// 7. MEME IMAGE - gambar PNG dari folder assets/ (stb_image) + animasi overlay
//    MemeImageEgg  : class dasar (memuat & menampilkan gambar)
//    TopBuyerMemeEgg / SidewaysMemeEgg : turunan yang meng-override
//    drawOverlay() untuk animasi khusus di atas gambar (inheritance bertingkat)
// ============================================================================
class MemeImageEgg : public EasterEgg {
protected:
    SoundFX* sfx;
    std::string name;
    std::string imagePath;
    std::string caption;
    std::string subCaption;
    SDL_Texture* texture = nullptr;
    int texW = 0;
    int texH = 0;
    bool loadAttempted = false;
    float triggerTime = 0.0f;

    // Konversi koordinat piksel asli gambar (480x300) ke posisi di layar
    static ImVec2 mapPx(ImVec2 imgMin, ImVec2 imgSize, float x, float y) {
        return ImVec2(imgMin.x + x / 480.0f * imgSize.x, imgMin.y + y / 300.0f * imgSize.y);
    }

    // Animasi tambahan di atas gambar. Default: tidak ada.
    virtual void drawOverlay(ImDrawList* dl, ImVec2 imgMin, ImVec2 imgSize, float elapsed) {
        (void)dl; (void)imgMin; (void)imgSize; (void)elapsed;
    }

    void ensureTexture(SDL_Renderer* renderer) {
        if (texture || loadAttempted || !renderer) return;
        loadAttempted = true;

        // Coba dari folder kerja (root proyek) lalu dari bin/ (../assets)
        const std::string candidates[2] = {imagePath, "../" + imagePath};
        for (const std::string& path : candidates) {
            int channels = 0;
            unsigned char* pixels = stbi_load(path.c_str(), &texW, &texH, &channels, 4);
            if (!pixels) continue;

            texture = SDL_CreateTexture(renderer, SDL_PIXELFORMAT_RGBA32, SDL_TEXTUREACCESS_STATIC, texW, texH);
            if (texture) {
                SDL_SetTextureBlendMode(texture, SDL_BLENDMODE_BLEND);
                SDL_UpdateTexture(texture, nullptr, pixels, texW * 4);
            }
            stbi_image_free(pixels);   // Data piksel sudah disalin ke tekstur
            if (texture) return;
        }
    }

public:
    MemeImageEgg(SoundFX* soundFx, const char* displayName, const char* path,
                 const char* captionText, const char* subCaptionText)
        : sfx(soundFx), name(displayName), imagePath(path), caption(captionText), subCaption(subCaptionText) {}

    ~MemeImageEgg() override {
        if (texture) {
            SDL_DestroyTexture(texture);
            texture = nullptr;
        }
    }

    const char* getName() const override { return name.c_str(); }

    void onTrigger() override {
        triggerTime = eggutil::now();
        if (sfx) sfx->playBoing();
    }

    void renderUI(SDL_Renderer* renderer) override {
        ensureTexture(renderer);
        float elapsed = eggutil::now() - triggerTime;

        ImGui::TextColored(ImVec4(1.0f, 0.55f, 0.85f, 1.0f), "[GIMMICK AKTIF] MARKET MEME: %s", name.c_str());
        ImGui::Spacing();

        float availW = ImGui::GetContentRegionAvail().x;
        if (texture && texW > 0 && texH > 0) {
            // Gambar meluncur masuk dari atas lalu "bernapas" pelan
            float slide = std::max(0.0f, 1.0f - elapsed / 0.45f);
            float breathe = 1.0f + 0.015f * std::sin(elapsed * 3.0f);
            float w = std::min(availW - 10.0f, 460.0f) * breathe;
            float h = w * static_cast<float>(texH) / static_cast<float>(texW);
            ImGui::SetCursorPosX(ImGui::GetCursorPosX() + std::max(0.0f, (availW - w) * 0.5f));
            ImGui::SetCursorPosY(ImGui::GetCursorPosY() - slide * slide * 80.0f);
            ImGui::Image((ImTextureID)(intptr_t)texture, ImVec2(w, h));

            ImVec2 imgMin = ImGui::GetItemRectMin();
            ImVec2 imgSize(w, h);
            ImDrawList* dl = ImGui::GetWindowDrawList();
            dl->PushClipRect(imgMin, ImVec2(imgMin.x + w, imgMin.y + h), true);
            drawOverlay(dl, imgMin, imgSize, elapsed);   // <-- virtual, beda per meme
            dl->PopClipRect();
        } else {
            ImGui::TextColored(ImVec4(1.0f, 0.4f, 0.4f, 1.0f), "Gambar tidak ditemukan: %s", imagePath.c_str());
            ImGui::TextWrapped("Pastikan folder assets/ ada di root proyek dan aplikasi dijalankan dari root proyek.");
        }

        // Caption berganti warna dan sedikit bergoyang
        ImGui::Spacing();
        ImGui::SetWindowFontScale(1.6f);
        float cw = ImGui::CalcTextSize(caption.c_str()).x;
        float wiggle = std::sin(elapsed * 5.0f) * 4.0f;
        ImGui::SetCursorPosX(ImGui::GetCursorPosX() + std::max(0.0f, (availW - cw) * 0.5f + wiggle));
        ImVec4 col;
        ImGui::ColorConvertHSVtoRGB(std::fmod(elapsed * 0.4f, 1.0f), 0.6f, 1.0f, col.x, col.y, col.z);
        col.w = 1.0f;
        ImGui::TextColored(col, "%s", caption.c_str());
        ImGui::SetWindowFontScale(1.0f);
        ImGui::TextWrapped("%s", subCaption.c_str());
    }
};

// Meme "Top Buyer": panah jatuh, keringat menetes, persentase rugi turun, kilat merah
class TopBuyerMemeEgg : public MemeImageEgg {
protected:
    void drawOverlay(ImDrawList* dl, ImVec2 m, ImVec2 s, float t) override {
        // Kilatan merah di tepi gambar
        int flash = static_cast<int>(60.0f + 50.0f * std::sin(t * 6.0f));
        dl->AddRect(m, ImVec2(m.x + s.x, m.y + s.y), IM_COL32(255, 40, 60, flash), 0.0f, 0, 6.0f);

        // Tetes keringat dari kepala figur di puncak grafik
        for (int k = 0; k < 3; ++k) {
            float ph = std::fmod(t * 1.4f + k * 0.33f, 1.0f);
            ImVec2 p = mapPx(m, s, 257.0f + k * 3.0f, 24.0f + ph * 40.0f);
            dl->AddCircleFilled(p, 3.0f, IM_COL32(120, 190, 255, static_cast<int>(255 * (1.0f - ph))));
        }

        // Panah merah memantul turun
        float bob = std::fabs(std::sin(t * 3.0f)) * 22.0f;
        ImVec2 a0 = mapPx(m, s, 400.0f, 82.0f + bob);
        ImVec2 a1 = mapPx(m, s, 428.0f, 135.0f + bob);
        dl->AddLine(a0, a1, IM_COL32(240, 60, 70, 255), 5.0f);
        dl->AddTriangleFilled(mapPx(m, s, 418.0f, 138.0f + bob), mapPx(m, s, 440.0f, 130.0f + bob),
                              mapPx(m, s, 436.0f, 155.0f + bob), IM_COL32(240, 60, 70, 255));

        // Persentase rugi yang terus turun
        char buf[24];
        std::snprintf(buf, sizeof(buf), "-%.1f%%", std::min(t, 6.0f) / 6.0f * 68.0f);
        ImGui::SetWindowFontScale(1.8f);
        dl->AddText(ImGui::GetFont(), ImGui::GetFontSize(), mapPx(m, s, 300.0f, 80.0f), IM_COL32(255, 80, 90, 255), buf);
        ImGui::SetWindowFontScale(1.0f);

        // Titik harga berjalan menuruni garis merah
        const float xs[7] = {245, 275, 300, 330, 360, 400, 460};
        const float ys[7] = {60, 120, 170, 160, 215, 240, 270};
        float u = std::fmod(t * 0.35f, 1.0f) * 6.0f;
        int seg = std::min(5, static_cast<int>(u));
        float f = u - seg;
        ImVec2 dot = mapPx(m, s, xs[seg] + (xs[seg + 1] - xs[seg]) * f, ys[seg] + (ys[seg + 1] - ys[seg]) * f);
        dl->AddCircleFilled(dot, 7.0f, IM_COL32(255, 60, 70, 255));
        dl->AddCircle(dot, 7.0f + std::fmod(t * 20.0f, 12.0f), IM_COL32(255, 60, 70, 140), 0, 2.0f);
    }

public:
    explicit TopBuyerMemeEgg(SoundFX* soundFx)
        : MemeImageEgg(soundFx, "Top Buyer", "assets/meme_pucuk.png", "TOP BUYER!",
                       "Bought at the very top, then the price turned around. Always plan your entry & exit.") {}
};

// Meme "Sideways": huruf Z melayang, jarum jam berputar cepat, titik harga datar, hitungan hari
class SidewaysMemeEgg : public MemeImageEgg {
protected:
    void drawOverlay(ImDrawList* dl, ImVec2 m, ImVec2 s, float t) override {
        // Huruf Z melayang naik dari kepala trader yang tertidur
        for (int k = 0; k < 4; ++k) {
            float ph = std::fmod(t * 0.45f + k * 0.25f, 1.0f);
            ImVec2 p = mapPx(m, s, 180.0f + ph * 70.0f + std::sin(ph * 9.0f + k) * 6.0f, 190.0f - ph * 110.0f);
            float scale = 1.0f + ph * 1.6f;
            ImGui::SetWindowFontScale(scale);
            dl->AddText(ImGui::GetFont(), ImGui::GetFontSize(), p, IM_COL32(200, 210, 255, static_cast<int>(255 * (1.0f - ph))), "Z");
            ImGui::SetWindowFontScale(1.0f);
        }

        // Jam dinding: jarum berputar cepat (waktu terus berjalan, harga diam)
        ImVec2 cc = mapPx(m, s, 425.0f, 165.0f);
        float r = 22.0f / 480.0f * s.x;
        float aMin = t * 6.0f - 1.5708f;
        float aHour = t * 0.5f - 1.5708f;
        dl->AddLine(cc, ImVec2(cc.x + std::cos(aMin) * r, cc.y + std::sin(aMin) * r), IM_COL32(30, 30, 30, 255), 2.0f);
        dl->AddLine(cc, ImVec2(cc.x + std::cos(aHour) * r * 0.6f, cc.y + std::sin(aHour) * r * 0.6f), IM_COL32(200, 40, 40, 255), 3.0f);
        dl->AddCircleFilled(cc, 3.0f, IM_COL32(30, 30, 30, 255));

        // Titik harga bolak-balik di garis datar
        float x = 10.0f + (0.5f + 0.5f * std::sin(t * 0.8f)) * 460.0f;
        float y = 95.0f + 6.0f * std::sin(x / 17.0f) + 3.0f * std::sin(x / 5.0f);
        ImVec2 dot = mapPx(m, s, x, y);
        dl->AddCircleFilled(dot, 6.0f, IM_COL32(250, 200, 60, 255));
        dl->AddCircle(dot, 6.0f + std::fmod(t * 15.0f, 10.0f), IM_COL32(250, 200, 60, 140), 0, 2.0f);

        // Layar monitor berkedip & penghitung hari
        int blink = static_cast<int>(40.0f + 40.0f * std::sin(t * 4.0f));
        dl->AddRectFilled(mapPx(m, s, 232.0f, 162.0f), mapPx(m, s, 328.0f, 223.0f), IM_COL32(120, 140, 255, blink));
        char buf[32];
        std::snprintf(buf, sizeof(buf), "DAY %d: STILL FLAT", 1 + static_cast<int>(t * 4.0f) % 180);
        dl->AddText(mapPx(m, s, 16.0f, 255.0f), IM_COL32(250, 200, 60, 255), buf);
    }

public:
    explicit SidewaysMemeEgg(SoundFX* soundFx)
        : MemeImageEgg(soundFx, "Sideways Forever", "assets/meme_sideways.png", "ZZZ... SIDEWAYS",
                       "The price goes nowhere for months. Patience is part of the strategy too.") {}
};

// ============================================================================
// 8. SCAM SHIELD - sirene + guncangan + banner bergerak + checklist interaktif
// ============================================================================
class ScamShieldEgg : public EasterEgg {
private:
    SoundFX* sfx;
    float triggerTime = -100.0f;
    bool checks[4] = {false, false, false, false};

public:
    explicit ScamShieldEgg(SoundFX* soundFx = nullptr) : sfx(soundFx) {}

    const char* getName() const override { return "Scam Shield (Waspada Investasi)"; }

    void onTrigger() override {
        triggerTime = eggutil::now();
        for (bool& c : checks) c = false;
        if (sfx) sfx->playSiren();
    }

    float getScreenShake() const override {
        float t = eggutil::now() - triggerTime;
        return (t >= 0.0f && t < 1.2f) ? 7.0f * (1.0f - t / 1.2f) : 0.0f;
    }

    void renderUI(SDL_Renderer* renderer) override {
        (void)renderer;
        float elapsed = eggutil::now() - triggerTime;
        bool flash = std::fmod(elapsed * 4.0f, 2.0f) < 1.0f;

        // Banner bergaris kuning-hitam yang bergerak
        eggutil::Canvas c = eggutil::Canvas::begin(70.0f);
        c.size.y = 70.0f;
        ImDrawList* dl = c.dl;
        dl->AddRectFilled(c.pos, c.max(), IM_COL32(25, 20, 10, 255), 6.0f);
        float offset = std::fmod(elapsed * 60.0f, 40.0f);
        for (float x = c.pos.x - 80.0f + offset; x < c.pos.x + c.size.x + 40.0f; x += 40.0f) {
            dl->AddQuadFilled(ImVec2(x, c.pos.y), ImVec2(x + 20, c.pos.y), ImVec2(x + 5, c.pos.y + 12), ImVec2(x - 15, c.pos.y + 12),
                              IM_COL32(250, 200, 30, 255));
            dl->AddQuadFilled(ImVec2(x, c.pos.y + 58), ImVec2(x + 20, c.pos.y + 58), ImVec2(x + 5, c.pos.y + 70), ImVec2(x - 15, c.pos.y + 70),
                              IM_COL32(250, 200, 30, 255));
        }
        const char* headline = "AWAS! CIRI-CIRI INVESTASI BODONG";
        ImGui::SetWindowFontScale(1.4f);
        ImVec2 ts = ImGui::CalcTextSize(headline);
        dl->AddText(ImGui::GetFont(), ImGui::GetFontSize(), ImVec2(c.pos.x + (c.size.x - ts.x) * 0.5f, c.pos.y + 35.0f - ts.y * 0.5f),
                    flash ? IM_COL32(255, 70, 70, 255) : IM_COL32(255, 230, 230, 255), headline);
        ImGui::SetWindowFontScale(1.0f);
        c.end();

        ImGui::Spacing();
        ImGui::TextColored(ImVec4(1.0f, 0.85f, 0.3f, 1.0f), "Cek mandiri prinsip 2L (Legal & Logis) sebelum menaruh uang:");
        ImGui::Checkbox("LEGAL: lembaga & produknya punya izin resmi", &checks[0]);
        ImGui::Checkbox("LOGIS: imbal hasil masuk akal (bukan 'pasti untung 10%/bulan')", &checks[1]);
        ImGui::Checkbox("Tidak ada skema 'ajak teman dapat bonus' berantai", &checks[2]);
        ImGui::Checkbox("Tidak diminta OTP, PIN, atau seed phrase dompet", &checks[3]);

        int done = 0;
        for (bool v : checks) done += v ? 1 : 0;
        ImGui::Spacing();
        if (done == 4) {
            ImGui::TextColored(ImVec4(0.3f, 1.0f, 0.55f, 1.0f), "4/4 lolos: boleh dipertimbangkan (tetap riset mandiri!).");
        } else {
            ImGui::TextColored(ImVec4(1.0f, 0.4f, 0.4f, 1.0f), "%d/4 lolos: JANGAN transfer dulu sebelum semuanya jelas.", done);
        }
        ImGui::Spacing();
        drawPyramid(elapsed);
    }

private:
    // Animasi skema piramida (berulang 7 detik):
    // anggota baru bergabung per lapis, uang mengalir ke atas, lalu skema runtuh.
    static void drawPyramid(float elapsed) {
        const float CYCLE = 7.0f;
        float t = std::fmod(std::max(0.0f, elapsed), CYCLE);
        bool collapse = t > 4.6f;
        float fallT = collapse ? (t - 4.6f) : 0.0f;

        eggutil::Canvas c = eggutil::Canvas::begin(190.0f);
        c.frame(IM_COL32(24, 12, 16, 255), collapse ? IM_COL32(255, 70, 70, 255) : IM_COL32(200, 120, 60, 200));
        ImDrawList* dl = c.dl;

        const int LEVELS = 4;
        float levelGap = (c.size.y - 70.0f) / (LEVELS - 1);
        int shownLevels = std::min(LEVELS, 1 + static_cast<int>(t / 0.9f));

        auto nodePos = [&](int level, int idx) {
            int count = 1 << level;   // 1, 2, 4, 8 anggota per lapis
            float spacing = c.size.x / (count + 1);
            return ImVec2(c.pos.x + spacing * (idx + 1), c.pos.y + 35.0f + level * levelGap);
        };

        for (int lv = 0; lv < shownLevels; ++lv) {
            int count = 1 << lv;
            for (int i = 0; i < count; ++i) {
                ImVec2 p = nodePos(lv, i);
                // Saat runtuh, lapis bawah jatuh lebih dulu
                float drop = collapse ? std::max(0.0f, fallT - (LEVELS - 1 - lv) * 0.25f) : 0.0f;
                p.y += drop * drop * 260.0f;
                p.x += collapse ? std::sin(i * 2.1f + lv) * drop * 40.0f : 0.0f;

                if (lv > 0 && !collapse) {   // Garis rekrutmen ke "upline"
                    ImVec2 up = nodePos(lv - 1, i / 2);
                    dl->AddLine(up, p, IM_COL32(150, 90, 60, 160), 1.5f);
                    // Koin uang mengalir dari bawah ke atas
                    float ph = std::fmod(t * 1.3f + i * 0.21f + lv * 0.37f, 1.0f);
                    ImVec2 coin(p.x + (up.x - p.x) * ph, p.y + (up.y - p.y) * ph);
                    dl->AddCircleFilled(coin, 4.0f, IM_COL32(250, 200, 50, 255));
                }

                bool newest = (lv == shownLevels - 1) && !collapse;
                ImU32 fill = lv == 0 ? IM_COL32(250, 200, 50, 255)        // Puncak: si pembuat skema
                           : collapse ? IM_COL32(200, 50, 60, 255)
                           : newest  ? IM_COL32(120, 180, 255, 255)
                                     : IM_COL32(230, 230, 240, 255);
                float r = lv == 0 ? 12.0f : 9.0f;
                dl->AddCircleFilled(p, r, fill);                         // Kepala
                dl->AddRectFilled(ImVec2(p.x - r * 0.8f, p.y + r), ImVec2(p.x + r * 0.8f, p.y + r * 2.0f), fill, 4.0f);
            }
        }

        const char* label = collapse ? "SKEMA RUNTUH: anggota baru habis, uang ikut hilang!"
                          : (shownLevels < LEVELS ? "Rekrut anggota baru... uang mengalir ke atas"
                                                  : "Bonus besar? Itu uang anggota di bawahmu!");
        bool blink = std::fmod(elapsed * 3.0f, 2.0f) < 1.0f;
        dl->AddText(ImVec2(c.pos.x + 12.0f, c.pos.y + 8.0f),
                    collapse ? (blink ? IM_COL32(255, 80, 80, 255) : IM_COL32(255, 200, 200, 255)) : IM_COL32(255, 210, 150, 255),
                    label);
        c.end();
    }
};

// ============================================================================
// 9. COMPOUND GROWTH - kalkulator bunga majemuk interaktif + grafik batang
// ============================================================================
class CompoundGrowthEgg : public EasterEgg {
private:
    SoundFX* sfx;
    float triggerTime = 0.0f;
    float principal = 10.0f;    // juta rupiah
    float monthly = 1.0f;       // juta rupiah per bulan
    float annualRate = 8.0f;    // persen per tahun
    int years = 10;
    static constexpr int MAX_YEARS = 40;

public:
    explicit CompoundGrowthEgg(SoundFX* soundFx = nullptr) : sfx(soundFx) {}

    const char* getName() const override { return "Compound Growth Calculator"; }

    void onTrigger() override {
        triggerTime = eggutil::now();
        if (sfx) sfx->playCoinDrop();
    }

    void renderUI(SDL_Renderer* renderer) override {
        (void)renderer;
        float elapsed = eggutil::now() - triggerTime;
        float grow = std::min(1.0f, elapsed / 1.2f);   // Animasi batang tumbuh

        ImGui::TextColored(ImVec4(0.45f, 1.0f, 0.65f, 1.0f), "[GIMMICK INTERAKTIF] KEAJAIBAN BUNGA BERBUNGA");
        ImGui::PushItemWidth(-200.0f);
        bool changed = false;
        changed |= ImGui::SliderFloat("Modal awal (juta Rp)", &principal, 0.0f, 100.0f, "%.0f");
        changed |= ImGui::SliderFloat("Setoran/bulan (juta Rp)", &monthly, 0.0f, 10.0f, "%.1f");
        changed |= ImGui::SliderFloat("Imbal hasil/tahun (%)", &annualRate, 0.0f, 20.0f, "%.1f");
        changed |= ImGui::SliderInt("Lama investasi (tahun)", &years, 1, MAX_YEARS);
        ImGui::PopItemWidth();
        if (changed) triggerTime = eggutil::now() - 1.2f;   // Langsung tampil penuh saat slider digeser

        // Simulasi bulanan: nilai = nilai * (1 + r/12) + setoran
        float values[MAX_YEARS + 1];
        float deposits[MAX_YEARS + 1];
        double value = principal;
        double deposit = principal;
        double r = annualRate / 100.0 / 12.0;
        values[0] = static_cast<float>(value);
        deposits[0] = static_cast<float>(deposit);
        for (int y = 1; y <= years; ++y) {
            for (int m = 0; m < 12; ++m) {
                value = value * (1.0 + r) + monthly;
                deposit += monthly;
            }
            values[y] = static_cast<float>(value);
            deposits[y] = static_cast<float>(deposit);
        }

        double gain = value - deposit;
        ImGui::Text("Total setor: Rp %.1f jt  |  Nilai akhir: Rp %.1f jt", deposit, value);
        ImGui::TextColored(ImVec4(0.3f, 1.0f, 0.55f, 1.0f), "Hasil dari bunga majemuk: Rp %.1f jt (%.0f%% dari setoran)",
                           gain, deposit > 0.0 ? gain / deposit * 100.0 : 0.0);

        eggutil::Canvas c = eggutil::Canvas::begin(150.0f);
        c.frame(IM_COL32(10, 24, 20, 255), IM_COL32(60, 200, 130, 200));
        ImDrawList* dl = c.dl;

        float maxV = std::max(1.0f, values[years]);
        float barArea = c.size.x - 30.0f;
        float barW = barArea / (years + 1);
        float baseY = c.pos.y + c.size.y - 22.0f;
        float chartH = c.size.y - 40.0f;
        for (int y = 0; y <= years; ++y) {
            float x0 = c.pos.x + 15.0f + y * barW + barW * 0.12f;
            float x1 = x0 + barW * 0.76f;
            float hTotal = values[y] / maxV * chartH * grow;
            float hDep = std::min(deposits[y], values[y]) / maxV * chartH * grow;
            dl->AddRectFilled(ImVec2(x0, baseY - hTotal), ImVec2(x1, baseY), IM_COL32(45, 210, 120, 255), 2.0f);
            dl->AddRectFilled(ImVec2(x0, baseY - hDep), ImVec2(x1, baseY), IM_COL32(60, 120, 220, 255), 2.0f);
        }
        dl->AddLine(ImVec2(c.pos.x + 10, baseY), ImVec2(c.pos.x + c.size.x - 10, baseY), IM_COL32(150, 170, 160, 255));
        dl->AddText(ImVec2(c.pos.x + 12, baseY + 3), IM_COL32(160, 180, 170, 255), "Tahun 0");
        char lastLabel[24];
        std::snprintf(lastLabel, sizeof(lastLabel), "Tahun %d", years);
        dl->AddText(ImVec2(c.pos.x + c.size.x - 70, baseY + 3), IM_COL32(160, 180, 170, 255), lastLabel);
        dl->AddRectFilled(ImVec2(c.pos.x + 12, c.pos.y + 10), ImVec2(c.pos.x + 24, c.pos.y + 22), IM_COL32(60, 120, 220, 255));
        dl->AddText(ImVec2(c.pos.x + 30, c.pos.y + 8), IM_COL32(220, 230, 240, 255), "Setoran");
        dl->AddRectFilled(ImVec2(c.pos.x + 100, c.pos.y + 10), ImVec2(c.pos.x + 112, c.pos.y + 22), IM_COL32(45, 210, 120, 255));
        dl->AddText(ImVec2(c.pos.x + 118, c.pos.y + 8), IM_COL32(220, 230, 240, 255), "Hasil bunga");
        c.end();
    }
};
