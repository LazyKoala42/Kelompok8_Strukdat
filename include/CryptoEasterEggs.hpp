#pragma once

#include <SDL.h>
#include <algorithm>
#include <cmath>
#include <cstdio>
#include <vector>
#include "EasterEgg.hpp"
#include "SoundFX.hpp"

/**
 * ============================================================================
 * IMPLEMENTASI POLIMORFISME EASTER EGG - KELOMPOK 8 (TO THE MOON)
 * ============================================================================
 * Berisi 5 class turunan EasterEgg bertema pasar kripto, saham, dan finansial:
 * 1. RocketMoonEgg   -> Animasi roket meluncur ke bulan + bintang
 * 2. MoneyRainEgg    -> Animasi koin emas & uang jatuh ("Ka-ching!")
 * 3. CrashChartEgg   -> Grafik candlestick terjun bebas saat market anjlok
 * 4. MarginAlarmEgg  -> Terminal panic alarm + Fear & Greed gauge
 * 5. WhaleRadarEgg   -> Radar sonar laut mendeteksi pergerakan "Whale"
 */

class RocketMoonEgg : public EasterEgg {
private:
    SoundFX* sfx;
    float triggerTime = 0.0f;

public:
    explicit RocketMoonEgg(SoundFX* soundFx = nullptr) : sfx(soundFx) {}

    const char* getName() const override { return "To The Moon Launch"; }

    void onTrigger() override {
        triggerTime = static_cast<float>(ImGui::GetTime());
        if (sfx) sfx->playRocketLaunch();
    }

    void renderUI(SDL_Renderer* renderer) override {
        (void)renderer;
        float elapsed = static_cast<float>(ImGui::GetTime()) - triggerTime;
        float cycle = std::fmod(elapsed, 4.5f) / 4.5f;

        ImGui::TextColored(ImVec4(0.20f, 0.95f, 0.55f, 1.0f), "[GIMMICK AKTIF] ROKET MELUNCUR KE BULAN!");
        ImGui::Text("Altitude: %.0f km / 384,400 km", cycle * 384400.0f);

        ImVec2 canvasPos = ImGui::GetCursorScreenPos();
        ImVec2 canvasSize = ImGui::GetContentRegionAvail();
        if (canvasSize.x < 200.0f) canvasSize.x = 200.0f;
        if (canvasSize.y < 220.0f) canvasSize.y = 220.0f;

        ImDrawList* dl = ImGui::GetWindowDrawList();
        dl->AddRectFilled(canvasPos, ImVec2(canvasPos.x + canvasSize.x, canvasPos.y + canvasSize.y),
                          IM_COL32(10, 14, 28, 255), 8.0f);
        dl->AddRect(canvasPos, ImVec2(canvasPos.x + canvasSize.x, canvasPos.y + canvasSize.y),
                    IM_COL32(45, 195, 120, 180), 8.0f, 0, 1.5f);

        dl->PushClipRect(canvasPos, ImVec2(canvasPos.x + canvasSize.x, canvasPos.y + canvasSize.y), true);

        // Bintang berkelip
        for (int i = 0; i < 28; ++i) {
            float sx = canvasPos.x + std::fmod(i * 73.1f + 19.0f, canvasSize.x);
            float sy = canvasPos.y + std::fmod(i * 41.7f + 13.0f, canvasSize.y);
            int alpha = 120 + static_cast<int>(120.0f * (0.5f + 0.5f * std::sin(elapsed * 3.0f + i)));
            dl->AddCircleFilled(ImVec2(sx, sy), (i % 3 == 0) ? 2.2f : 1.3f, IM_COL32(235, 245, 255, alpha));
        }

        // Bulan purnama di kanan atas
        ImVec2 moonCenter(canvasPos.x + canvasSize.x - 62.0f, canvasPos.y + 54.0f);
        dl->AddCircleFilled(moonCenter, 36.0f, IM_COL32(250, 225, 135, 50));
        dl->AddCircleFilled(moonCenter, 28.0f, IM_COL32(245, 232, 180, 255));
        dl->AddCircleFilled(ImVec2(moonCenter.x - 9.0f, moonCenter.y - 6.0f), 6.0f, IM_COL32(215, 198, 145, 255));
        dl->AddCircleFilled(ImVec2(moonCenter.x + 10.0f, moonCenter.y + 7.0f), 4.5f, IM_COL32(215, 198, 145, 255));

        // Posisi roket bergerak diagonal ke bulan
        float rx = canvasPos.x + 65.0f + cycle * (canvasSize.x - 140.0f);
        float ry = (canvasPos.y + canvasSize.y - 45.0f) - cycle * (canvasSize.y - 105.0f);
        float wobble = std::sin(elapsed * 18.0f) * 2.0f;
        ry += wobble;

        // Jejak asap
        for (int s = 1; s <= 6; ++s) {
            float t = s * 9.0f;
            dl->AddCircleFilled(ImVec2(rx - t * 0.9f, ry + t * 0.55f),
                                10.0f - s * 1.1f,
                                IM_COL32(200, 210, 225, 170 - s * 22));
        }

        // Api pendorong
        float flameLen = 18.0f + 8.0f * std::sin(elapsed * 30.0f);
        dl->AddTriangleFilled(ImVec2(rx - 8, ry + 8),
                              ImVec2(rx - 18 - flameLen, ry + 20 + flameLen * 0.4f),
                              ImVec2(rx + 2, ry + 18),
                              IM_COL32(255, 130, 20, 240));

        // Badan roket (mengarah ke kanan atas)
        dl->AddTriangleFilled(ImVec2(rx + 26, ry - 20), ImVec2(rx - 10, ry - 4), ImVec2(rx + 6, ry + 14),
                              IM_COL32(240, 245, 255, 255));
        dl->AddCircleFilled(ImVec2(rx + 6, ry - 4), 5.0f, IM_COL32(40, 180, 255, 255));
        dl->AddText(ImVec2(canvasPos.x + 14, canvasPos.y + 14), IM_COL32(80, 255, 160, 255),
                    "HODL! TARGET: BULAN >> +1,000%");

        dl->PopClipRect();
        ImGui::Dummy(canvasSize);
    }
};

class MoneyRainEgg : public EasterEgg {
private:
    SoundFX* sfx;
    float triggerTime = 0.0f;

public:
    explicit MoneyRainEgg(SoundFX* soundFx = nullptr) : sfx(soundFx) {}

    const char* getName() const override { return "Ka-Ching! Money Rain"; }

    void onTrigger() override {
        triggerTime = static_cast<float>(ImGui::GetTime());
        if (sfx) sfx->playCashRegister();
    }

    void renderUI(SDL_Renderer* renderer) override {
        (void)renderer;
        float now = static_cast<float>(ImGui::GetTime());

        ImGui::TextColored(ImVec4(0.98f, 0.84f, 0.22f, 1.0f), "[GIMMICK AKTIF] KA-CHING! HUJAN CUAN!");
        ImGui::Text("Status Portfolio: HIJAU PEKAT (+420.69%%)");

        ImVec2 pos = ImGui::GetCursorScreenPos();
        ImVec2 size = ImGui::GetContentRegionAvail();
        if (size.x < 200.0f) size.x = 200.0f;
        if (size.y < 220.0f) size.y = 220.0f;

        ImDrawList* dl = ImGui::GetWindowDrawList();
        dl->AddRectFilled(pos, ImVec2(pos.x + size.x, pos.y + size.y), IM_COL32(12, 26, 18, 255), 8.0f);
        dl->AddRect(pos, ImVec2(pos.x + size.x, pos.y + size.y), IM_COL32(25, 200, 110, 200), 8.0f, 0, 1.5f);
        dl->PushClipRect(pos, ImVec2(pos.x + size.x, pos.y + size.y), true);

        // Koin emas & uang jatuh
        for (int i = 0; i < 20; ++i) {
            float speed = 65.0f + (i % 5) * 24.0f;
            float x = pos.x + 20.0f + std::fmod(i * 53.0f + std::sin(now * 2.0f + i) * 14.0f, size.x - 40.0f);
            float y = pos.y + std::fmod((now - triggerTime) * speed + i * 37.0f, size.y + 30.0f) - 15.0f;

            if (i % 2 == 0) {
                dl->AddCircleFilled(ImVec2(x, y), 11.0f, IM_COL32(245, 195, 40, 240));
                dl->AddCircle(ImVec2(x, y), 8.0f, IM_COL32(255, 235, 130, 255), 0, 1.5f);
                dl->AddText(ImVec2(x - 3.5f, y - 7.0f), IM_COL32(95, 60, 0, 255), "$");
            } else {
                dl->AddRectFilled(ImVec2(x - 13, y - 7), ImVec2(x + 13, y + 7), IM_COL32(40, 185, 95, 230), 2.0f);
                dl->AddText(ImVec2(x - 6.0f, y - 7.0f), IM_COL32(220, 255, 220, 255), "$$");
            }
        }

        // Banner tengah
        ImVec2 mid(pos.x + size.x * 0.5f, pos.y + size.y * 0.5f);
        dl->AddRectFilled(ImVec2(mid.x - 115, mid.y - 24), ImVec2(mid.x + 115, mid.y + 24),
                          IM_COL32(15, 45, 28, 230), 6.0f);
        dl->AddRect(ImVec2(mid.x - 115, mid.y - 24), ImVec2(mid.x + 115, mid.y + 24),
                    IM_COL32(250, 210, 60, 255), 6.0f, 0, 2.0f);
        dl->AddText(ImVec2(mid.x - 84, mid.y - 7), IM_COL32(255, 230, 90, 255), "KA-CHING! PROFIT MODE");

        dl->PopClipRect();
        ImGui::Dummy(size);
    }
};

class CrashChartEgg : public EasterEgg {
private:
    SoundFX* sfx;
    float triggerTime = 0.0f;

public:
    explicit CrashChartEgg(SoundFX* soundFx = nullptr) : sfx(soundFx) {}

    const char* getName() const override { return "Rugpull Candlestick Crash"; }

    void onTrigger() override {
        triggerTime = static_cast<float>(ImGui::GetTime());
        if (sfx) sfx->playCrashAlert();
    }

    void renderUI(SDL_Renderer* renderer) override {
        (void)renderer;
        float elapsed = static_cast<float>(ImGui::GetTime()) - triggerTime;
        float progress = std::min(1.0f, elapsed / 1.4f);

        ImGui::TextColored(ImVec4(0.95f, 0.25f, 0.30f, 1.0f), "[GIMMICK AKTIF] MARKET CRASH / RUGPULL!");
        ImGui::Text("Estimasi Kerugian: -%.1f%% (Waktunya Evaluasi Hidup)", progress * 99.4f);

        ImVec2 pos = ImGui::GetCursorScreenPos();
        ImVec2 size = ImGui::GetContentRegionAvail();
        if (size.x < 200.0f) size.x = 200.0f;
        if (size.y < 220.0f) size.y = 220.0f;

        ImDrawList* dl = ImGui::GetWindowDrawList();
        dl->AddRectFilled(pos, ImVec2(pos.x + size.x, pos.y + size.y), IM_COL32(22, 12, 16, 255), 8.0f);
        dl->AddRect(pos, ImVec2(pos.x + size.x, pos.y + size.y), IM_COL32(225, 55, 70, 200), 8.0f, 0, 1.5f);
        dl->PushClipRect(pos, ImVec2(pos.x + size.x, pos.y + size.y), true);

        // Grid bursa
        for (int g = 1; g < 5; ++g) {
            float gy = pos.y + (size.y / 5.0f) * g;
            dl->AddLine(ImVec2(pos.x, gy), ImVec2(pos.x + size.x, gy), IM_COL32(65, 35, 42, 120));
        }

        // Data candlestick (awal hijau naik -> lalu merah terjun bebas)
        const int numCandles = 12;
        float stepX = (size.x - 40.0f) / numCandles;
        const float heights[numCandles] = {0.70f, 0.62f, 0.55f, 0.44f, 0.32f, 0.25f, 0.35f, 0.58f, 0.76f, 0.86f, 0.91f, 0.94f};

        for (int i = 0; i < numCandles; ++i) {
            float cx = pos.x + 22.0f + i * stepX + stepX * 0.5f;
            bool isGreen = (i < 6);
            float openFrac = (i == 0) ? 0.75f : heights[i - 1];
            float closeFrac = heights[i];

            if (!isGreen) {
                closeFrac = openFrac + (closeFrac - openFrac) * progress;
            }

            float y1 = pos.y + 24.0f + openFrac * (size.y - 48.0f);
            float y2 = pos.y + 24.0f + closeFrac * (size.y - 48.0f);
            float topY = std::min(y1, y2);
            float botY = std::max(y1, y2);
            if (botY - topY < 4.0f) botY = topY + 4.0f;

            ImU32 col = isGreen ? IM_COL32(30, 200, 115, 255) : IM_COL32(235, 50, 65, 255);
            dl->AddLine(ImVec2(cx, topY - 8.0f), ImVec2(cx, botY + 8.0f), col, 2.0f);
            dl->AddRectFilled(ImVec2(cx - stepX * 0.28f, topY), ImVec2(cx + stepX * 0.28f, botY), col, 1.0f);
        }

        dl->AddText(ImVec2(pos.x + 14, pos.y + 12), IM_COL32(255, 95, 105, 255),
                    "SUPPORT JEBOL! -99.4%");

        dl->PopClipRect();
        ImGui::Dummy(size);
    }
};

class MarginAlarmEgg : public EasterEgg {
private:
    SoundFX* sfx;
    float triggerTime = 0.0f;

public:
    explicit MarginAlarmEgg(SoundFX* soundFx = nullptr) : sfx(soundFx) {}

    const char* getName() const override { return "Margin Call / Panic Terminal"; }

    void onTrigger() override {
        triggerTime = static_cast<float>(ImGui::GetTime());
        if (sfx) sfx->playMarginBeep();
    }

    void renderUI(SDL_Renderer* renderer) override {
        (void)renderer;
        float now = static_cast<float>(ImGui::GetTime());
        bool blink = std::fmod(now * 3.0f, 2.0f) < 1.0f;

        ImGui::TextColored(ImVec4(1.0f, 0.72f, 0.15f, 1.0f), "[GIMMICK AKTIF] PERINGATAN RISIKO & VOLATILITAS!");

        ImVec2 pos = ImGui::GetCursorScreenPos();
        ImVec2 size = ImGui::GetContentRegionAvail();
        if (size.x < 200.0f) size.x = 200.0f;
        if (size.y < 220.0f) size.y = 220.0f;

        ImDrawList* dl = ImGui::GetWindowDrawList();
        ImU32 bgCol = blink ? IM_COL32(45, 16, 16, 255) : IM_COL32(24, 14, 18, 255);
        ImU32 borderCol = blink ? IM_COL32(255, 70, 70, 255) : IM_COL32(255, 185, 40, 220);

        dl->AddRectFilled(pos, ImVec2(pos.x + size.x, pos.y + size.y), bgCol, 8.0f);
        dl->AddRect(pos, ImVec2(pos.x + size.x, pos.y + size.y), borderCol, 8.0f, 0, 2.5f);
        dl->PushClipRect(pos, ImVec2(pos.x + size.x, pos.y + size.y), true);

        ImVec2 center(pos.x + size.x * 0.5f, pos.y + size.y * 0.62f);
        float radius = std::min(size.x, size.y) * 0.30f;

        // Gauge Fear & Greed (setengah lingkaran)
        dl->PathArcTo(center, radius, 3.14159f, 4.188f, 16);
        dl->PathStroke(IM_COL32(235, 55, 65, 255), 0, 10.0f);
        dl->PathArcTo(center, radius, 4.188f, 5.235f, 16);
        dl->PathStroke(IM_COL32(245, 185, 50, 255), 0, 10.0f);
        dl->PathArcTo(center, radius, 5.235f, 6.283f, 16);
        dl->PathStroke(IM_COL32(45, 200, 115, 255), 0, 10.0f);

        // Jarum bergetar di zona Extreme Fear / Volatility
        float angle = 3.45f + 0.35f * std::sin((now - triggerTime) * 10.0f);
        ImVec2 tip(center.x + std::cos(angle) * (radius - 10.0f),
                   center.y + std::sin(angle) * (radius - 10.0f));
        dl->AddLine(center, tip, IM_COL32(255, 255, 255, 255), 3.0f);
        dl->AddCircleFilled(center, 6.0f, IM_COL32(255, 210, 80, 255));

        dl->AddText(ImVec2(pos.x + 16, pos.y + 14), borderCol,
                    blink ? "!! RISK ALERT: JANGAN PANIK, ATUR RISK MANAGEMENT !!" : "VOLATILITAS TINGGI TERDETEKSI");
        dl->AddText(ImVec2(center.x - 62, center.y + 16), IM_COL32(240, 240, 240, 255), "FEAR & GREED METER");

        dl->PopClipRect();
        ImGui::Dummy(size);
    }
};

class WhaleRadarEgg : public EasterEgg {
private:
    SoundFX* sfx;
    SDL_Texture* coinBadgeTex = nullptr;

    void ensureBadgeTexture(SDL_Renderer* renderer) {
        if (coinBadgeTex || !renderer) return;
        // Membuat pixel-art koin emas 16x16 langsung ke SDL_Texture menggunakan SDL_Renderer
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
                        pixels[y * W + x] = 0xD99A1EFF; // Ring emas gelap (RGBA8888)
                    } else if ((x == 7 || x == 8) && y >= 4 && y <= 11) {
                        pixels[y * W + x] = 0xF7D66BFF; // Simbol batang terang
                    } else {
                        pixels[y * W + x] = 0xF5B82EFF; // Emas utama
                    }
                } else {
                    pixels[y * W + x] = 0x00000000;
                }
            }
        }
        coinBadgeTex = SDL_CreateTexture(renderer, SDL_PIXELFORMAT_RGBA8888, SDL_TEXTUREACCESS_STATIC, W, H);
        if (coinBadgeTex) {
            SDL_SetTextureBlendMode(coinBadgeTex, SDL_BLENDMODE_BLEND);
            SDL_UpdateTexture(coinBadgeTex, nullptr, pixels, W * sizeof(uint32_t));
        }
    }

public:
    explicit WhaleRadarEgg(SoundFX* soundFx = nullptr) : sfx(soundFx) {}

    ~WhaleRadarEgg() override {
        if (coinBadgeTex) {
            SDL_DestroyTexture(coinBadgeTex);
            coinBadgeTex = nullptr;
        }
    }

    const char* getName() const override { return "Whale Alert Sonar"; }

    void onTrigger() override {
        if (sfx) sfx->playSonarPing();
    }

    void renderUI(SDL_Renderer* renderer) override {
        ensureBadgeTexture(renderer);
        float now = static_cast<float>(ImGui::GetTime());

        ImGui::TextColored(ImVec4(0.25f, 0.85f, 1.0f, 1.0f), "[GIMMICK AKTIF] WHALE RADAR ON-CHAIN!");
        if (coinBadgeTex) {
            ImGui::Image((ImTextureID)(intptr_t)coinBadgeTex, ImVec2(20, 20));
            ImGui::SameLine();
        }
        ImGui::Text("Transaksi Paus Terdeteksi: 10,000 BTC -> Cold Wallet");

        ImVec2 pos = ImGui::GetCursorScreenPos();
        ImVec2 size = ImGui::GetContentRegionAvail();
        if (size.x < 200.0f) size.x = 200.0f;
        if (size.y < 200.0f) size.y = 200.0f;

        ImDrawList* dl = ImGui::GetWindowDrawList();
        dl->AddRectFilled(pos, ImVec2(pos.x + size.x, pos.y + size.y), IM_COL32(8, 22, 34, 255), 8.0f);
        dl->AddRect(pos, ImVec2(pos.x + size.x, pos.y + size.y), IM_COL32(40, 180, 235, 190), 8.0f, 0, 1.5f);
        dl->PushClipRect(pos, ImVec2(pos.x + size.x, pos.y + size.y), true);

        ImVec2 center(pos.x + size.x * 0.5f, pos.y + size.y * 0.54f);
        float maxR = std::min(size.x, size.y) * 0.38f;

        for (int r = 1; r <= 3; ++r) {
            dl->AddCircle(center, (maxR / 3.0f) * r, IM_COL32(30, 130, 175, 140), 32, 1.2f);
        }
        dl->AddLine(ImVec2(center.x - maxR, center.y), ImVec2(center.x + maxR, center.y), IM_COL32(30, 130, 175, 110));
        dl->AddLine(ImVec2(center.x, center.y - maxR), ImVec2(center.x, center.y + maxR), IM_COL32(30, 130, 175, 110));

        // Garis sapuan radar berputar
        float angle = now * 2.2f;
        ImVec2 sweepEnd(center.x + std::cos(angle) * maxR, center.y + std::sin(angle) * maxR);
        dl->AddLine(center, sweepEnd, IM_COL32(70, 235, 255, 255), 2.5f);

        // Titik target paus berkedip
        float pingAlpha = 0.5f + 0.5f * std::sin(now * 5.0f);
        ImVec2 whalePos(center.x + maxR * 0.48f, center.y - maxR * 0.35f);
        dl->AddCircleFilled(whalePos, 6.0f, IM_COL32(80, 255, 200, static_cast<int>(255 * pingAlpha)));
        dl->AddText(ImVec2(whalePos.x + 10, whalePos.y - 7), IM_COL32(140, 255, 225, 255), "WHALE!");

        dl->PopClipRect();
        ImGui::Dummy(size);
    }
};
