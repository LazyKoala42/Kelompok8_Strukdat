#include <SDL.h>
#include <algorithm>
#include <cctype>
#include <cmath>
#include <cstdio>
#include <cstring>
#include <fstream>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

#include "../libs/imgui/imgui.h"
#include "../libs/imgui/imgui_impl_sdl2.h"
#include "../libs/imgui/imgui_impl_sdlrenderer2.h"

#include "CryptoEasterEggs.hpp"
#include "EasterEgg.hpp"
#include "HashMap.hpp"
#include "SoundFX.hpp"
#include "ThemeHelper.hpp"

struct TeamMember {
    const char* initials;
    const char* name;
    const char* nim;
    const char* focus;
    ImU32 accentColor;
};

static const TeamMember TEAM_MEMBERS[] = {
    {"TF", "Trio Fitrada",           "11251002", "Custom HashMap & Rehashing",   IM_COL32(45, 210, 130, 255)},
    {"CR", "Christian Ricardo",      "11251020", "Polimorfisme Easter Egg",      IM_COL32(245, 190, 45, 255)},
    {"JR", "Jerypa Raya",            "11251032", "Desain UI & Trading Theme",    IM_COL32(65, 195, 255, 255)},
    {"AN", "Ahmad Nur Farizi",       "11251048", "Dataset Kamus & File I/O",     IM_COL32(185, 130, 255, 255)},
    {"FC", "Felix Christian Wijaya", "11251072", "Hash Visualizer & Unit Test",  IM_COL32(255, 120, 95, 255)}
};

struct GimmickRegistry {
    RocketMoonEgg* rocket = nullptr;
    MoneyRainEgg* money = nullptr;
    CrashChartEgg* crash = nullptr;
    MarginAlarmEgg* alarm = nullptr;
    WhaleRadarEgg* whale = nullptr;
    std::vector<EasterEgg*> all;

    void init(SoundFX* sfx) {
        rocket = new RocketMoonEgg(sfx);
        money = new MoneyRainEgg(sfx);
        crash = new CrashChartEgg(sfx);
        alarm = new MarginAlarmEgg(sfx);
        whale = new WhaleRadarEgg(sfx);
        all = {rocket, money, crash, alarm, whale};
    }

    EasterEgg* resolve(const std::string& tag) const {
        if (tag == "rocket") return rocket;
        if (tag == "money") return money;
        if (tag == "crash") return crash;
        if (tag == "alarm") return alarm;
        if (tag == "whale") return whale;
        return nullptr;
    }

    void destroyAll() {
        for (EasterEgg* egg : all) {
            delete egg;
        }
        all.clear();
        rocket = nullptr;
        money = nullptr;
        crash = nullptr;
        alarm = nullptr;
        whale = nullptr;
    }
};

static std::string trimStr(const std::string& s) {
    size_t start = s.find_first_not_of(" \t\r\n");
    if (start == std::string::npos) return "";
    size_t end = s.find_last_not_of(" \t\r\n");
    return s.substr(start, end - start + 1);
}

static bool fileExists(const char* path) {
    std::ifstream f(path);
    return f.good();
}

static bool loadDictionaryFile(const std::string& path,
                               CustomHashMap& cryptoToIndo,
                               CustomHashMap& indoToCrypto,
                               const GimmickRegistry& gimmicks,
                               std::vector<std::string>& outSampleCryptoKeys) {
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
        eggTag = trimStr(eggTag);

        if (category.empty()) category = "Umum";
        EasterEgg* egg = gimmicks.resolve(eggTag);

        cryptoToIndo.insertEntry(termEn, termId, category, example, egg);
        indoToCrypto.insertEntry(termId, termEn, category, example, egg);
        outSampleCryptoKeys.push_back(termEn);
    }
    return !outSampleCryptoKeys.empty();
}

static void loadFallbackDictionary(CustomHashMap& cryptoToIndo,
                                   CustomHashMap& indoToCrypto,
                                   const GimmickRegistry& gimmicks,
                                   std::vector<std::string>& outSampleCryptoKeys) {
    struct Entry {
        const char* en;
        const char* id;
        const char* cat;
        const char* ex;
        const char* tag;
    };
    const Entry defaults[] = {
        {"To The Moon", "Harga Naik Meroket Tajam", "Slang Market", "Koin baru itu langsung to the moon!", "rocket"},
        {"Diamond Hands", "Mental Baja Tahan Aset", "Strategi", "Walau koreksi 40%, dia tetap diamond hands.", "money"},
        {"Paper Hands", "Panik Jual Saat Harga Turun", "Psikologi", "Baru turun sedikit langsung jual, dasar paper hands.", "alarm"},
        {"Whale", "Pemodal Raksasa Penggerak Pasar", "Pelaku Pasar", "Ada whale memborong ribuan lot di market.", "whale"},
        {"Cut Loss", "Jual Rugi Batasi Kerugian", "Manajemen Risiko", "Pasang batas cut loss agar modal tetap aman.", "crash"},
        {"Nyangkut", "Harga Jatuh Jauh Dibawah Modal", "Slang Lokal", "Modal nyangkut di pucuk gara-gara FOMO.", "crash"},
        {"Serok Bawah", "Beli Aset Saat Harga Murah", "Strategi", "Saat market merah waktunya serok bawah.", "alarm"},
        {"All-Time High", "Harga Tertinggi Sepanjang Masa", "Indikator", "BTC baru saja mencetak rekor all-time high.", "rocket"},
        {"Airdrop", "Bagi-Bagi Koin Gratis", "Kripto", "Dapat airdrop gratis dari testnet proyek baru.", "money"},
        {"Liquidated", "Modal Ludes Akibat Margin Kurang", "Risiko Tinggi", "Posisi leverage 50x langsung liquidated.", "crash"},
        {"Dividen", "Pembagian Laba ke Pemegang Saham", "Saham", "Emiten ini rutin membagikan dividen tahunan.", "money"},
        {"Cuan", "Keuntungan Finansial Bersih", "Slang Lokal", "Yang penting portofolio hari ini cuan!", "money"}
    };

    for (const auto& e : defaults) {
        EasterEgg* egg = gimmicks.resolve(e.tag);
        cryptoToIndo.insertEntry(e.en, e.id, e.cat, e.ex, egg);
        indoToCrypto.insertEntry(e.id, e.en, e.cat, e.ex, egg);
        outSampleCryptoKeys.push_back(e.en);
    }
}

static void drawBadgePill(const char* text, ImU32 bgCol, ImU32 textCol) {
    ImVec2 textSize = ImGui::CalcTextSize(text);
    ImVec2 pos = ImGui::GetCursorScreenPos();
    ImVec2 pad(10.0f, 4.0f);
    ImVec2 boxSize(textSize.x + pad.x * 2.0f, textSize.y + pad.y * 2.0f);

    ImDrawList* dl = ImGui::GetWindowDrawList();
    dl->AddRectFilled(pos, ImVec2(pos.x + boxSize.x, pos.y + boxSize.y), bgCol, 12.0f);
    dl->AddText(ImVec2(pos.x + pad.x, pos.y + pad.y), textCol, text);
    ImGui::Dummy(boxSize);
}

static void drawStatCard(const char* id, const char* label, const char* value, const char* sub, ImU32 accentCol) {
    ImGui::BeginChild(id, ImVec2(0, 84.0f), true, ImGuiWindowFlags_NoScrollbar);
    ImVec2 p = ImGui::GetWindowPos();
    ImVec2 s = ImGui::GetWindowSize();
    ImGui::GetWindowDrawList()->AddRectFilled(
        ImVec2(p.x, p.y), ImVec2(p.x + 5.0f, p.y + s.y), accentCol, 4.0f
    );
    ImGui::SetCursorPosX(ImGui::GetCursorPosX() + 6.0f);
    ImGui::TextDisabled("%s", label);
    ImGui::SetCursorPosX(ImGui::GetCursorPosX() + 6.0f);
    ImGui::TextColored(ImGui::ColorConvertU32ToFloat4(accentCol), "%s", value);
    ImGui::SetCursorPosX(ImGui::GetCursorPosX() + 6.0f);
    ImGui::TextDisabled("%s", sub);
    ImGui::EndChild();
}

int main(int argc, char* argv[]) {
    (void)argc;
    (void)argv;

    if (SDL_Init(SDL_INIT_VIDEO | SDL_INIT_TIMER | SDL_INIT_GAMECONTROLLER) != 0) {
        std::cerr << "Error SDL_Init: " << SDL_GetError() << std::endl;
        return -1;
    }

    SoundFX sfx;
    sfx.init();

    SDL_WindowFlags windowFlags = (SDL_WindowFlags)(SDL_WINDOW_RESIZABLE | SDL_WINDOW_ALLOW_HIGHDPI);
    SDL_Window* window = SDL_CreateWindow(
        "To The Moon // Kamus Kripto & Saham - Kelompok 8",
        SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED,
        1220, 800, windowFlags
    );

    if (!window) {
        std::cerr << "Error SDL_CreateWindow: " << SDL_GetError() << std::endl;
        sfx.shutdown();
        SDL_Quit();
        return -1;
    }

    SDL_Renderer* renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_PRESENTVSYNC | SDL_RENDERER_ACCELERATED);
    if (!renderer) {
        std::cerr << "Error SDL_CreateRenderer: " << SDL_GetError() << std::endl;
        SDL_DestroyWindow(window);
        sfx.shutdown();
        SDL_Quit();
        return -1;
    }

    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    ImGuiIO& io = ImGui::GetIO();
    io.ConfigFlags |= ImGuiConfigFlags_NavEnableKeyboard;

    // Muat font modern jika tersedia di Windows, fallback ke default jika di OS lain
    ImFont* bodyFont = nullptr;
    ImFont* titleFont = nullptr;
    const char* segoePath = "C:\\Windows\\Fonts\\segoeui.ttf";
    const char* segoeBoldPath = "C:\\Windows\\Fonts\\segoeuib.ttf";
    if (fileExists(segoePath)) {
        bodyFont = io.Fonts->AddFontFromFileTTF(segoePath, 17.0f);
        titleFont = io.Fonts->AddFontFromFileTTF(fileExists(segoeBoldPath) ? segoeBoldPath : segoePath, 23.0f);
    } else {
        bodyFont = io.Fonts->AddFontDefault();
        titleFont = bodyFont;
    }

    ThemeHelper::applyCryptoTheme();

    ImGui_ImplSDL2_InitForSDLRenderer(window, renderer);
    ImGui_ImplSDLRenderer2_Init(renderer);

    GimmickRegistry gimmicks;
    gimmicks.init(&sfx);

    CustomHashMap cryptoToIndo(11);
    CustomHashMap indoToCrypto(11);
    std::vector<std::string> sampleCryptoKeys;

    bool loadedFromFile = loadDictionaryFile("data/kamus_crypto.txt", cryptoToIndo, indoToCrypto, gimmicks, sampleCryptoKeys);
    if (!loadedFromFile) {
        loadedFromFile = loadDictionaryFile("../data/kamus_crypto.txt", cryptoToIndo, indoToCrypto, gimmicks, sampleCryptoKeys);
    }
    if (!loadedFromFile) {
        loadFallbackDictionary(cryptoToIndo, indoToCrypto, gimmicks, sampleCryptoKeys);
    }

    // State UI
    bool isCryptoToIndo = true;
    char searchBuf[128] = "";
    bool hasSearched = false;
    bool foundResult = false;
    std::string resDisplayKey;
    std::string resTranslation;
    std::string resCategory;
    std::string resExample;
    size_t resBucketIdx = 0;
    EasterEgg* activeGimmick = nullptr;
    size_t randomCursor = 0;
    std::vector<std::string> searchHistory;

    // Form tambah kata baru
    char newEnBuf[128] = "";
    char newIdBuf[128] = "";
    char newCatBuf[64] = "Slang Market";
    char newExBuf[256] = "";
    int newEggIdx = 0;
    std::string addFeedback;

    // State Visualizer & Navigasi Tab
    int visualizerTargetMap = 0;
    char hashProbeBuf[128] = "";
    bool focusKamusTabOnce = false;

    auto pushHistory = [&](const std::string& term) {
        auto it = std::find(searchHistory.begin(), searchHistory.end(), term);
        if (it != searchHistory.end()) searchHistory.erase(it);
        searchHistory.insert(searchHistory.begin(), term);
        if (searchHistory.size() > 5) searchHistory.resize(5);
    };

    auto performSearch = [&](const std::string& rawQuery) {
        std::string query = trimStr(rawQuery);
        if (query.empty()) return;

        CustomHashMap& activeMap = isCryptoToIndo ? cryptoToIndo : indoToCrypto;
        hasSearched = true;
        EasterEgg* foundEgg = nullptr;
        foundResult = activeMap.searchEntry(query, resDisplayKey, resTranslation, resCategory, resExample, foundEgg);
        if (foundResult) {
            resBucketIdx = activeMap.computeBucketIndex(query);
            activeGimmick = foundEgg;
            pushHistory(resDisplayKey);
            if (activeGimmick) {
                activeGimmick->onTrigger();
            }
        } else {
            activeGimmick = nullptr;
        }
    };

    auto triggerPreset = [&](const char* keyword) {
        isCryptoToIndo = true;
        std::snprintf(searchBuf, sizeof(searchBuf), "%s", keyword);
        performSearch(keyword);
        focusKamusTabOnce = true;
    };

    bool done = false;
    while (!done) {
        SDL_Event event;
        while (SDL_PollEvent(&event)) {
            ImGui_ImplSDL2_ProcessEvent(&event);
            if (event.type == SDL_QUIT) done = true;
            if (event.type == SDL_WINDOWEVENT &&
                event.window.event == SDL_WINDOWEVENT_CLOSE &&
                event.window.windowID == SDL_GetWindowID(window)) {
                done = true;
            }
        }

        ImGui_ImplSDLRenderer2_NewFrame();
        ImGui_ImplSDL2_NewFrame();
        ImGui::NewFrame();

        const ImGuiViewport* viewport = ImGui::GetMainViewport();
        ImGui::SetNextWindowPos(viewport->WorkPos);
        ImGui::SetNextWindowSize(viewport->WorkSize);
        ImGuiWindowFlags rootFlags = ImGuiWindowFlags_NoTitleBar | ImGuiWindowFlags_NoResize |
                                     ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoCollapse |
                                     ImGuiWindowFlags_NoScrollbar;

        ImGui::Begin("ToTheMoonRoot", nullptr, rootFlags);

        // ====================================================================
        // TOP TRADING TERMINAL HEADER
        // ====================================================================
        {
            ImVec2 hp = ImGui::GetCursorScreenPos();
            float hw = ImGui::GetContentRegionAvail().x;
            ImDrawList* dl = ImGui::GetWindowDrawList();
            dl->AddRectFilled(hp, ImVec2(hp.x + hw, hp.y + 52.0f), IM_COL32(18, 24, 36, 255), 8.0f);
            dl->AddRect(hp, ImVec2(hp.x + hw, hp.y + 52.0f), IM_COL32(45, 60, 85, 255), 8.0f);
            // Garis aksen emas-hijau di atas header
            dl->AddRectFilled(hp, ImVec2(hp.x + hw, hp.y + 3.0f), IM_COL32(245, 190, 45, 255), 4.0f);

            ImGui::SetCursorPos(ImVec2(ImGui::GetCursorPosX() + 14.0f, ImGui::GetCursorPosY() + 11.0f));
            if (titleFont) ImGui::PushFont(titleFont);
            ImGui::TextColored(ImVec4(0.98f, 0.80f, 0.22f, 1.0f), "TO THE MOON");
            if (titleFont) ImGui::PopFont();

            ImGui::SameLine();
            ImGui::SetCursorPosY(ImGui::GetCursorPosY() + 4.0f);
            ImGui::TextColored(ImVec4(0.75f, 0.82f, 0.92f, 1.0f), "  |  Kamus Kripto, Saham & Finansial Dwibahasa  |  Kelompok 8");

            // Status pill & Sound toggle di kanan header
            char statBadge[64];
            std::snprintf(statBadge, sizeof(statBadge), "HashMap: %zu Istilah | %zu Bucket",
                          cryptoToIndo.getSize(), cryptoToIndo.getCapacity());
            float badgeW = ImGui::CalcTextSize(statBadge).x + 28.0f;
            ImGui::SameLine(hw - badgeW - 120.0f);
            drawBadgePill(statBadge, IM_COL32(20, 75, 50, 255), IM_COL32(90, 245, 165, 255));

            ImGui::SameLine(hw - 105.0f);
            bool audioOn = sfx.isEnabled();
            if (ImGui::Checkbox("Sound FX", &audioOn)) {
                sfx.setEnabled(audioOn);
            }

            ImGui::SetCursorScreenPos(ImVec2(hp.x, hp.y + 58.0f));
        }

        // ====================================================================
        // LIVE MARKET TICKER STRIP
        // ====================================================================
        {
            struct TickerItem {
                const char* symbol;
                const char* delta;
                bool up;
            };
            const TickerItem items[] = {
                {"BTC/IDR", "+12.4% [BULLISH]", true},
                {"ETH/USD", "+8.2% [HALVING]", true},
                {"IHSG", "+1.8% [BLUE CHIP]", true},
                {"DOGE", "+42.0% [TO THE MOON]", true},
                {"MEME-X", "-99.4% [RUGPULL]", false},
                {"SOL/USD", "+15.3% [SEROK]", true},
                {"LEVERAGE 50x", "-100% [LIQUIDATED]", false}
            };

            float w = ImGui::GetContentRegionAvail().x;
            ImVec2 p = ImGui::GetCursorScreenPos();
            ImDrawList* dl = ImGui::GetWindowDrawList();
            dl->AddRectFilled(p, ImVec2(p.x + w, p.y + 26.0f), IM_COL32(14, 18, 26, 255), 5.0f);
            dl->PushClipRect(p, ImVec2(p.x + w, p.y + 26.0f), true);

            const float loopWidth = 1120.0f;
            float offset = std::fmod(static_cast<float>(ImGui::GetTime()) * 58.0f, loopWidth);
            for (int pass = 0; pass < 2; ++pass) {
                float x = p.x + 14.0f - offset + pass * loopWidth;
                for (const auto& item : items) {
                    dl->AddText(ImVec2(x, p.y + 5.0f), IM_COL32(220, 230, 245, 255), item.symbol);
                    x += ImGui::CalcTextSize(item.symbol).x + 6.0f;
                    dl->AddText(ImVec2(x, p.y + 5.0f),
                                item.up ? IM_COL32(45, 225, 130, 255) : IM_COL32(245, 75, 85, 255),
                                item.delta);
                    x += ImGui::CalcTextSize(item.delta).x + 26.0f;
                }
            }
            dl->PopClipRect();
            ImGui::Dummy(ImVec2(w, 30.0f));
        }

        // Sisakan ruang 36px di bawah untuk Footer Anggota Kelompok 8
        float bodyHeight = ImGui::GetContentRegionAvail().y - 36.0f;
        if (bodyHeight < 200.0f) bodyHeight = 200.0f;

        ImGui::BeginChild("MainBodyRegion", ImVec2(0, bodyHeight), false);

        if (ImGui::BeginTabBar("MainTabs")) {
            CustomHashMap& activeMap = isCryptoToIndo ? cryptoToIndo : indoToCrypto;

            // ================================================================
            // TAB 1: KAMUS DWIBAHASA & GIMMICK EASTER EGG
            // ================================================================
            ImGuiTabItemFlags kamusTabFlags = focusKamusTabOnce ? ImGuiTabItemFlags_SetSelected : ImGuiTabItemFlags_None;
            focusKamusTabOnce = false;

            if (ImGui::BeginTabItem("  Kamus & Easter Egg  ", nullptr, kamusTabFlags)) {
                float availW = ImGui::GetContentRegionAvail().x;
                float leftW = availW * 0.47f;

                // --- PANEL KIRI ---
                ImGui::BeginChild("LeftDictionaryPane", ImVec2(leftW, 0), true);

                // Segmented Language Toggle
                ImGui::TextColored(ImVec4(0.45f, 0.85f, 1.0f, 1.0f), "Arah Terjemahan:");
                ImGui::SameLine();
                if (isCryptoToIndo) {
                    ImGui::PushStyleColor(ImGuiCol_Button, ImVec4(0.10f, 0.58f, 0.36f, 1.0f));
                } else {
                    ImGui::PushStyleColor(ImGuiCol_Button, ImVec4(0.14f, 0.18f, 0.25f, 1.0f));
                }
                if (ImGui::Button("Kripto/EN -> Indonesia")) {
                    isCryptoToIndo = true;
                    hasSearched = false;
                    activeGimmick = nullptr;
                }
                ImGui::PopStyleColor();

                ImGui::SameLine();
                if (!isCryptoToIndo) {
                    ImGui::PushStyleColor(ImGuiCol_Button, ImVec4(0.10f, 0.58f, 0.36f, 1.0f));
                } else {
                    ImGui::PushStyleColor(ImGuiCol_Button, ImVec4(0.14f, 0.18f, 0.25f, 1.0f));
                }
                if (ImGui::Button("Indonesia -> Kripto/EN")) {
                    isCryptoToIndo = false;
                    hasSearched = false;
                    activeGimmick = nullptr;
                }
                ImGui::PopStyleColor();

                ImGui::Spacing();

                // Input Pencarian
                ImGui::SetNextItemWidth(ImGui::GetContentRegionAvail().x - 196.0f);
                bool enterPressed = ImGui::InputTextWithHint(
                    "##search",
                    isCryptoToIndo ? "Cari istilah (mis. To The Moon, Cut Loss)..." : "Cari arti Indo (mis. Cuan, Anjlok)...",
                    searchBuf, sizeof(searchBuf),
                    ImGuiInputTextFlags_EnterReturnsTrue
                );
                ImGui::SameLine();
                if (ImGui::Button("Cari", ImVec2(60, 0)) || enterPressed) {
                    performSearch(searchBuf);
                }
                ImGui::SameLine();
                if (ImGui::Button("Acak", ImVec2(58, 0)) && !sampleCryptoKeys.empty()) {
                    isCryptoToIndo = true;
                    const std::string& pick = sampleCryptoKeys[randomCursor % sampleCryptoKeys.size()];
                    ++randomCursor;
                    std::snprintf(searchBuf, sizeof(searchBuf), "%s", pick.c_str());
                    performSearch(searchBuf);
                }
                ImGui::SameLine();
                ImGui::PushStyleColor(ImGuiCol_Button, ImVec4(0.24f, 0.26f, 0.32f, 1.0f));
                if (ImGui::Button("Reset", ImVec2(58, 0))) {
                    searchBuf[0] = '\0';
                    hasSearched = false;
                    foundResult = false;
                    activeGimmick = nullptr;
                }
                ImGui::PopStyleColor();

                // Saran Autocomplete
                std::vector<std::string> suggestions = activeMap.autocomplete(trimStr(searchBuf), 6);
                if (!suggestions.empty()) {
                    ImGui::Spacing();
                    ImGui::TextDisabled(trimStr(searchBuf).empty() ? "Coba klik cepat (Autocomplete):" : "Saran kata:");
                    for (size_t i = 0; i < suggestions.size(); ++i) {
                        if (i > 0 && i % 3 != 0) ImGui::SameLine();
                        ImGui::PushStyleColor(ImGuiCol_Button, ImVec4(0.14f, 0.20f, 0.30f, 1.0f));
                        if (ImGui::SmallButton(suggestions[i].c_str())) {
                            std::snprintf(searchBuf, sizeof(searchBuf), "%s", suggestions[i].c_str());
                            performSearch(searchBuf);
                        }
                        ImGui::PopStyleColor();
                    }
                }

                // Riwayat Pencarian Terakhir
                if (!searchHistory.empty()) {
                    ImGui::Spacing();
                    ImGui::TextDisabled("Terakhir dicari:");
                    for (size_t i = 0; i < searchHistory.size(); ++i) {
                        ImGui::SameLine();
                        ImGui::PushID(static_cast<int>(i));
                        ImGui::PushStyleColor(ImGuiCol_Button, ImVec4(0.18f, 0.16f, 0.25f, 1.0f));
                        if (ImGui::SmallButton(searchHistory[i].c_str())) {
                            std::snprintf(searchBuf, sizeof(searchBuf), "%s", searchHistory[i].c_str());
                            performSearch(searchBuf);
                        }
                        ImGui::PopStyleColor();
                        ImGui::PopID();
                    }
                }

                ImGui::Spacing();
                ImGui::Separator();
                ImGui::Spacing();

                // Kartu Hasil Terjemahan
                if (!hasSearched) {
                    ImGui::BeginChild("PromptCard", ImVec2(0, 165), true);
                    ImGui::TextColored(ImVec4(0.98f, 0.80f, 0.22f, 1.0f), "SIAP MENCARI ISTILAH MARKET");
                    ImGui::Spacing();
                    ImGui::TextWrapped("Ketik kata kunci di kolom pencarian atau klik salah satu saran di atas. "
                                       "Setiap kata akan dicari menggunakan FNV-1a Custom Hash Map dalam waktu O(1) "
                                       "dan memicu Easter Egg visual sesuai maknanya.");
                    ImGui::EndChild();
                } else if (foundResult) {
                    ImGui::BeginChild("ResultCard", ImVec2(0, 195), true);
                    if (titleFont) ImGui::PushFont(titleFont);
                    ImGui::TextColored(ImVec4(0.98f, 0.82f, 0.25f, 1.0f), "%s", resDisplayKey.c_str());
                    if (titleFont) ImGui::PopFont();

                    ImGui::SameLine();
                    drawBadgePill(resCategory.c_str(), IM_COL32(30, 70, 115, 255), IM_COL32(140, 215, 255, 255));
                    ImGui::SameLine();
                    char bucketBadge[32];
                    std::snprintf(bucketBadge, sizeof(bucketBadge), "Bucket #%zu", resBucketIdx);
                    drawBadgePill(bucketBadge, IM_COL32(45, 55, 72, 255), IM_COL32(220, 230, 245, 255));

                    ImGui::Spacing();
                    ImGui::TextColored(ImVec4(0.20f, 0.95f, 0.55f, 1.0f), "Terjemahan: %s", resTranslation.c_str());

                    if (!resExample.empty()) {
                        ImGui::Spacing();
                        ImGui::TextDisabled("Contoh Kalimat:");
                        ImGui::TextWrapped("\"%s\"", resExample.c_str());
                    }

                    ImGui::Spacing();
                    if (activeGimmick) {
                        ImGui::TextColored(ImVec4(0.98f, 0.80f, 0.22f, 1.0f), "Easter Egg Aktif: %s", activeGimmick->getName());
                    } else {
                        ImGui::TextDisabled("Easter Egg: (Tidak ada gimmick khusus)");
                    }
                    ImGui::EndChild();
                } else {
                    ImGui::BeginChild("NotFoundCard", ImVec2(0, 115), true);
                    ImGui::TextColored(ImVec4(0.95f, 0.35f, 0.35f, 1.0f), "Istilah \"%s\" tidak ditemukan!", searchBuf);
                    ImGui::Spacing();
                    ImGui::TextWrapped("Coba periksa ejaan, klik saran Autocomplete di atas, atau tukar arah terjemahan.");
                    ImGui::EndChild();
                }

                ImGui::Spacing();
                if (ImGui::CollapsingHeader("+ Tambah Istilah Baru (Demo Dynamic Rehashing)")) {
                    ImGui::InputText("Istilah Kripto/EN", newEnBuf, sizeof(newEnBuf));
                    ImGui::InputText("Arti Indonesia", newIdBuf, sizeof(newIdBuf));
                    ImGui::InputText("Kategori", newCatBuf, sizeof(newCatBuf));
                    ImGui::InputText("Contoh Kalimat", newExBuf, sizeof(newExBuf));
                    const char* eggOptions[] = {"rocket", "money", "crash", "alarm", "whale", "none"};
                    ImGui::Combo("Pilih Gimmick", &newEggIdx, eggOptions, 6);

                    if (ImGui::Button("Simpan ke Hash Map")) {
                        std::string enStr = trimStr(newEnBuf);
                        std::string idStr = trimStr(newIdBuf);
                        if (enStr.empty() || idStr.empty()) {
                            addFeedback = "Istilah dan arti tidak boleh kosong!";
                        } else {
                            EasterEgg* egg = gimmicks.resolve(eggOptions[newEggIdx]);
                            size_t oldRehash = cryptoToIndo.getRehashCount();
                            cryptoToIndo.insertEntry(enStr, idStr, trimStr(newCatBuf), trimStr(newExBuf), egg);
                            indoToCrypto.insertEntry(idStr, enStr, trimStr(newCatBuf), trimStr(newExBuf), egg);
                            sampleCryptoKeys.push_back(enStr);

                            if (cryptoToIndo.getRehashCount() > oldRehash) {
                                addFeedback = "Berhasil! Dynamic Rehashing terpicu otomatis (kapasitas naik ke prima berikutnya).";
                            } else {
                                addFeedback = "Istilah baru berhasil dimasukkan ke kedua Hash Map!";
                            }
                            newEnBuf[0] = '\0';
                            newIdBuf[0] = '\0';
                            newExBuf[0] = '\0';
                        }
                    }
                    if (!addFeedback.empty()) {
                        ImGui::TextColored(ImVec4(0.30f, 0.95f, 0.60f, 1.0f), "%s", addFeedback.c_str());
                    }
                }

                ImGui::EndChild();

                ImGui::SameLine();

                // --- PANEL KANAN: GIMMICK STAGE ---
                ImGui::BeginChild("RightGimmickPane", ImVec2(0, 0), true);
                ImGui::TextColored(ImVec4(0.98f, 0.80f, 0.22f, 1.0f), "EASTER EGG & GIMMICK STAGE");
                if (activeGimmick) {
                    ImGui::SameLine(ImGui::GetContentRegionAvail().x - 115.0f);
                    if (ImGui::SmallButton("Replay Efek")) {
                        activeGimmick->onTrigger();
                    }
                }
                ImGui::Separator();
                ImGui::Spacing();

                if (activeGimmick) {
                    activeGimmick->renderUI(renderer);
                } else {
                    ImGui::TextWrapped("Belum ada Easter Egg aktif. Klik salah satu kartu demo cepat di bawah ini untuk langsung mencoba 5 jenis animasi gimmick:");
                    ImGui::Spacing();

                    struct QuickCard {
                        const char* keyword;
                        const char* title;
                        const char* desc;
                        ImVec4 color;
                    };
                    const QuickCard cards[] = {
                        {"To The Moon",   "1. Roket ke Bulan (RocketMoonEgg)",   "Animasi roket terbang menembus langit berbintang menuju bulan.", ImVec4(0.20f, 0.95f, 0.55f, 1.0f)},
                        {"Diamond Hands", "2. Hujan Cuan (MoneyRainEgg)",          "Koin emas & uang kertas berjatuhan + suara chime Ka-ching!",   ImVec4(0.98f, 0.82f, 0.22f, 1.0f)},
                        {"Cut Loss",      "3. Grafik Crash (CrashChartEgg)",       "Candlestick hijau berubah merah terjun bebas -99.4%.",          ImVec4(0.95f, 0.30f, 0.35f, 1.0f)},
                        {"Paper Hands",   "4. Panic Alarm (MarginAlarmEgg)",       "Layar berkedip darurat + jarum Fear & Greed bergetar.",        ImVec4(1.00f, 0.68f, 0.20f, 1.0f)},
                        {"Whale",         "5. Whale Sonar (WhaleRadarEgg)",        "Radar laut mendeteksi pergerakan modal raksasa on-chain.",      ImVec4(0.30f, 0.85f, 1.00f, 1.0f)}
                    };

                    for (const auto& c : cards) {
                        ImGui::PushID(c.keyword);
                        ImGui::BeginChild("QuickCardItem", ImVec2(0, 68.0f), true);
                        ImGui::TextColored(c.color, "%s", c.title);
                        ImGui::SameLine(ImGui::GetContentRegionAvail().x - 110.0f);
                        if (ImGui::SmallButton("Coba Sekarang")) {
                            triggerPreset(c.keyword);
                        }
                        ImGui::TextDisabled("%s", c.desc);
                        ImGui::EndChild();
                        ImGui::PopID();
                    }
                }
                ImGui::EndChild();

                ImGui::EndTabItem();
            }

            // ================================================================
            // TAB 2 (BONUS +10%): CUSTOM HASH MAP BUCKET VISUALIZER
            // ================================================================
            if (ImGui::BeginTabItem("  Hash Map Visualizer (Bonus)  ")) {
                ImGui::RadioButton("Hash Map: Kripto/EN -> Indonesia", &visualizerTargetMap, 0);
                ImGui::SameLine();
                ImGui::RadioButton("Hash Map: Indonesia -> Kripto/EN", &visualizerTargetMap, 1);

                const CustomHashMap& inspectMap = (visualizerTargetMap == 0) ? cryptoToIndo : indoToCrypto;

                ImGui::Spacing();
                char valSize[32], valCap[32], valCol[32], valRehash[32];
                std::snprintf(valSize, sizeof(valSize), "%zu Istilah", inspectMap.getSize());
                std::snprintf(valCap, sizeof(valCap), "%zu Bucket (Prima)", inspectMap.getCapacity());
                std::snprintf(valCol, sizeof(valCol), "%zu Collision", inspectMap.getCollisionCount());
                std::snprintf(valRehash, sizeof(valRehash), "%zu Kali", inspectMap.getRehashCount());

                ImGui::Columns(4, "HashKpiCols", false);
                drawStatCard("KpiN", "JUMLAH ELEMEN (N)", valSize, "Total key tersimpan", IM_COL32(45, 220, 130, 255));
                ImGui::NextColumn();
                drawStatCard("KpiM", "KAPASITAS TABEL (M)", valCap, "Selalu bilangan prima", IM_COL32(70, 195, 255, 255));
                ImGui::NextColumn();
                drawStatCard("KpiC", "SEPARATE CHAINING", valCol, "Tabrakan indeks hash", IM_COL32(250, 195, 50, 255));
                ImGui::NextColumn();
                drawStatCard("KpiR", "DYNAMIC REHASHING", valRehash, "Terpicu saat alpha > 0.75", IM_COL32(195, 135, 255, 255));
                ImGui::Columns(1);

                ImGui::Spacing();
                float lf = static_cast<float>(inspectMap.getLoadFactor());
                ImVec4 lfCol = (lf < 0.50f) ? ImVec4(0.15f, 0.80f, 0.45f, 1.0f)
                             : (lf < 0.70f) ? ImVec4(0.95f, 0.75f, 0.20f, 1.0f)
                                            : ImVec4(0.95f, 0.35f, 0.30f, 1.0f);
                ImGui::PushStyleColor(ImGuiCol_PlotHistogram, lfCol);
                char lfOverlay[72];
                std::snprintf(lfOverlay, sizeof(lfOverlay), "Load Factor (alpha = N/M): %.3f  /  Batas Rehash: 0.750", lf);
                ImGui::ProgressBar(std::min(1.0f, lf / 0.75f), ImVec2(-1.0f, 24.0f), lfOverlay);
                ImGui::PopStyleColor();

                ImGui::Spacing();
                ImGui::SetNextItemWidth(320.0f);
                ImGui::InputTextWithHint("##probe", "Uji indeks hash kata (mis. Whale)...", hashProbeBuf, sizeof(hashProbeBuf));
                int probedBucket = -1;
                if (trimStr(hashProbeBuf).size() > 0) {
                    probedBucket = static_cast<int>(inspectMap.computeBucketIndex(trimStr(hashProbeBuf)));
                    ImGui::SameLine();
                    ImGui::TextColored(ImVec4(0.98f, 0.82f, 0.25f, 1.0f),
                                       "-> FNV-1a(\"%s\") %% %zu = Bucket [%d]",
                                       trimStr(hashProbeBuf).c_str(), inspectMap.getCapacity(), probedBucket);
                }

                ImGui::Spacing();
                ImGui::BeginChild("BucketTableScroll", ImVec2(0, 0), true);
                if (ImGui::BeginTable("BucketsTable", 3, ImGuiTableFlags_Borders | ImGuiTableFlags_RowBg | ImGuiTableFlags_Resizable)) {
                    ImGui::TableSetupColumn("Index Bucket", ImGuiTableColumnFlags_WidthFixed, 120.0f);
                    ImGui::TableSetupColumn("Status Chain", ImGuiTableColumnFlags_WidthFixed, 150.0f);
                    ImGui::TableSetupColumn("Linked List Nodes (Separate Chaining)", ImGuiTableColumnFlags_WidthStretch);
                    ImGui::TableHeadersRow();

                    std::vector<CustomHashMap::BucketSnapshot> snapshot = inspectMap.getBucketSnapshot();
                    for (const auto& bucket : snapshot) {
                        ImGui::TableNextRow();
                        if (probedBucket == static_cast<int>(bucket.bucketIndex)) {
                            ImGui::TableSetBgColor(ImGuiTableBgTarget_RowBg0, IM_COL32(65, 55, 18, 200));
                        }

                        ImGui::TableSetColumnIndex(0);
                        ImGui::Text("[%zu]", bucket.bucketIndex);

                        ImGui::TableSetColumnIndex(1);
                        if (bucket.chainKeys.empty()) {
                            ImGui::TextDisabled("0 (Kosong)");
                        } else if (bucket.chainKeys.size() == 1) {
                            ImGui::TextColored(ImVec4(0.20f, 0.90f, 0.50f, 1.0f), "1 node (Ideal)");
                        } else {
                            ImGui::TextColored(ImVec4(1.0f, 0.78f, 0.25f, 1.0f), "%zu node (Chaining)", bucket.chainKeys.size());
                        }

                        ImGui::TableSetColumnIndex(2);
                        if (bucket.chainKeys.empty()) {
                            ImGui::TextDisabled("NULL");
                        } else {
                            std::string chainText;
                            for (size_t j = 0; j < bucket.chainKeys.size(); ++j) {
                                chainText += "[" + bucket.chainKeys[j] + "] -> ";
                            }
                            chainText += "NULL";
                            ImGui::TextUnformatted(chainText.c_str());
                        }
                    }
                    ImGui::EndTable();
                }
                ImGui::EndChild();

                ImGui::EndTabItem();
            }

            // ================================================================
            // TAB 3: TIM KELOMPOK 8 & PANDUAN PENGGUNAAN
            // ================================================================
            if (ImGui::BeginTabItem("  Tim Kelompok 8 & Panduan  ")) {
                ImGui::TextColored(ImVec4(0.98f, 0.80f, 0.22f, 1.0f), "ANGGOTA KELOMPOK 8 — TO THE MOON (CUSTOM HASH MAP)");
                ImGui::Separator();
                ImGui::Spacing();

                // Tampilkan 5 kartu anggota dalam grid 3 + 2
                for (int i = 0; i < 5; ++i) {
                    const TeamMember& m = TEAM_MEMBERS[i];
                    if (i == 1 || i == 2 || i == 4) ImGui::SameLine();
                    float cardW = (i < 3) ? (ImGui::GetContentRegionAvail().x - (2 - i) * 10.0f) / (3 - i)
                                          : (ImGui::GetContentRegionAvail().x - (4 - i) * 10.0f) / (5 - i);
                    ImGui::PushID(i);
                    ImGui::BeginChild("MemberCard", ImVec2(cardW, 92.0f), true, ImGuiWindowFlags_NoScrollbar);
                    ImVec2 cp = ImGui::GetWindowPos();
                    ImDrawList* dl = ImGui::GetWindowDrawList();
                    ImVec2 avatarCenter(cp.x + 34.0f, cp.y + 46.0f);
                    dl->AddCircleFilled(avatarCenter, 22.0f, m.accentColor);
                    ImVec2 initSz = ImGui::CalcTextSize(m.initials);
                    dl->AddText(ImVec2(avatarCenter.x - initSz.x * 0.5f, avatarCenter.y - initSz.y * 0.5f),
                                IM_COL32(12, 16, 24, 255), m.initials);

                    ImGui::SetCursorPos(ImVec2(68.0f, 14.0f));
                    ImGui::TextColored(ImVec4(0.96f, 0.97f, 0.99f, 1.0f), "%s", m.name);
                    ImGui::SetCursorPosX(68.0f);
                    ImGui::TextColored(ImGui::ColorConvertU32ToFloat4(m.accentColor), "NIM: %s", m.nim);
                    ImGui::SetCursorPosX(68.0f);
                    ImGui::TextDisabled("%s", m.focus);
                    ImGui::EndChild();
                    ImGui::PopID();
                }

                ImGui::Spacing();
                ImGui::TextColored(ImVec4(0.45f, 0.85f, 1.0f, 1.0f), "CONTOH CARA PENGGUNAAN & DEMO CEPAT");
                ImGui::Separator();
                ImGui::Spacing();

                ImGui::BeginChild("GuideBox", ImVec2(0, 0), true);
                ImGui::BulletText("Pencarian Kripto -> Indonesia: ketik 'To The Moon', 'Diamond Hands', 'Cut Loss', 'Whale', atau 'Paper Hands' lalu tekan Enter.");
                ImGui::BulletText("Pencarian Indonesia -> Kripto: klik tombol 'Indonesia -> Kripto/EN', lalu cari 'Cuan', 'Anjlok', 'Dividen', atau 'Paus Pasar'.");
                ImGui::BulletText("Case-Insensitive & Autocomplete: huruf besar/kecil bebas (mis. 'WHALE' atau 'whale') dan saran kata muncul otomatis saat mengetik.");
                ImGui::BulletText("Demo Dynamic Rehashing: buka '+ Tambah Istilah Baru', tambahkan 1-2 kata baru, lalu cek tab 'Hash Map Visualizer' untuk melihat kapasitas prima naik otomatis.");

                ImGui::Spacing();
                ImGui::TextDisabled("Klik tombol di bawah untuk langsung melompat ke tab Kamus dan menguji gimmick:");
                const char* demoKeywords[] = {"To The Moon", "Diamond Hands", "Cut Loss", "Paper Hands", "Whale"};
                for (int i = 0; i < 5; ++i) {
                    if (i > 0) ImGui::SameLine();
                    if (ImGui::Button(demoKeywords[i])) {
                        triggerPreset(demoKeywords[i]);
                    }
                }
                ImGui::EndChild();

                ImGui::EndTabItem();
            }

            ImGui::EndTabBar();
        }

        ImGui::EndChild(); // MainBodyRegion

        // ====================================================================
        // FOOTER ANGGOTA KELOMPOK 8 (SELALU TERLIHAT)
        // ====================================================================
        {
            ImVec2 fp = ImGui::GetCursorScreenPos();
            float fw = ImGui::GetContentRegionAvail().x;
            ImDrawList* dl = ImGui::GetWindowDrawList();
            dl->AddRectFilled(fp, ImVec2(fp.x + fw, fp.y + 30.0f), IM_COL32(14, 19, 28, 255), 5.0f);
            dl->AddRect(fp, ImVec2(fp.x + fw, fp.y + 30.0f), IM_COL32(38, 50, 72, 255), 5.0f);

            const char* credits =
                "Kelompok 8:  Trio Fitrada (11251002)  |  Christian Ricardo (11251020)  |  "
                "Jerypa Raya (11251032)  |  Ahmad Nur Farizi (11251048)  |  Felix Christian Wijaya (11251072)";
            ImVec2 cSize = ImGui::CalcTextSize(credits);
            float cx = fp.x + std::max(10.0f, (fw - cSize.x) * 0.5f);
            dl->AddText(ImVec2(cx, fp.y + 6.0f), IM_COL32(195, 210, 230, 255), credits);
        }

        ImGui::End();

        ImGui::Render();
        SDL_SetRenderDrawColor(renderer, 14, 18, 26, 255);
        SDL_RenderClear(renderer);
        ImGui_ImplSDLRenderer2_RenderDrawData(ImGui::GetDrawData(), renderer);
        SDL_RenderPresent(renderer);
    }

    gimmicks.destroyAll();
    sfx.shutdown();

    ImGui_ImplSDLRenderer2_Shutdown();
    ImGui_ImplSDL2_Shutdown();
    ImGui::DestroyContext();

    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();

    return 0;
}
