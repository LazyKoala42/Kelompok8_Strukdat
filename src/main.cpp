#include <SDL.h>
#include <algorithm>
#include <cctype>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <ctime>
#include <fstream>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

#include "../libs/imgui/imgui.h"
#include "../libs/imgui/imgui_impl_sdl2.h"
#include "../libs/imgui/imgui_impl_sdlrenderer2.h"

// Implementasi stb_image cukup didefinisikan SEKALI di satu file .cpp (di sini)
#define STB_IMAGE_IMPLEMENTATION
#define STBI_ONLY_PNG
#if defined(__GNUC__)
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wunused-function"
#pragma GCC diagnostic ignored "-Wmissing-field-initializers"
#pragma GCC diagnostic ignored "-Wsign-compare"
#endif
#include "../libs/stb_image.h"
#if defined(__GNUC__)
#pragma GCC diagnostic pop
#endif
#undef STB_IMAGE_IMPLEMENTATION

#include "CryptoEasterEggs.hpp"
#include "Dictionary.hpp"
#include "EasterEgg.hpp"
#include "GuiPanels.hpp"
#include "HashMap.hpp"
#include "SoundFX.hpp"
#include "ThemeHelper.hpp"

// ============================================================================
// DATA ANGGOTA KELOMPOK
// ============================================================================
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

// ============================================================================
// REGISTRY GIMMICK
// Memiliki (owns) seluruh objek EasterEgg. Kamus hanya menyimpan pointer-nya,
// sehingga satu objek dipakai bersama oleh banyak kata & kedua arah kamus.
// ============================================================================
struct GimmickSlot {
    const char* tag;          // Tag di file kamus
    const char* demoKeyword;  // Kata contoh untuk tombol "Coba"
    const char* description;  // Deskripsi singkat untuk kartu demo
    ImVec4 color;
    EasterEgg* egg;
};

struct GimmickRegistry {
    std::vector<GimmickSlot> slots;

    void init(SoundFX* sfx) {
        slots = {
            {"rocket", "Moonshot", "Hitung mundur 3-2-1 lalu roket meluncur ke bulan.",
             ImVec4(0.20f, 0.95f, 0.55f, 1.0f), new MoonshotRocketEgg(sfx)},
            {"coin", "Profit", "Koin berjatuhan masuk dompet, saldo terus bertambah.",
             ImVec4(0.98f, 0.82f, 0.22f, 1.0f), new CoinWalletEgg(sfx)},
            {"crash", "Cut Loss", "Support jebol, candlestick merah + layar berguncang.",
             ImVec4(0.95f, 0.30f, 0.35f, 1.0f), new SupportBreakdownEgg(sfx)},
            {"panic", "Paper Hands", "Terminal log panik + jarum Fear & Greed bergetar.",
             ImVec4(1.00f, 0.68f, 0.20f, 1.0f), new PanicTerminalEgg(sfx)},
            {"whale", "Whale", "Radar sonar mendeteksi transaksi paus on-chain.",
             ImVec4(0.30f, 0.85f, 1.00f, 1.0f), new WhaleSonarEgg(sfx)},
            {"diamond", "Diamond Hands", "Harga anjlok, berlian tetap digenggam, lalu pulih.",
             ImVec4(0.55f, 0.80f, 1.00f, 1.0f), new DiamondHandsEgg(sfx)},
            {"meme_pucuk", "Top Buyer", "Meme PNG: buy at the top + animasi panah & keringat.",
             ImVec4(1.00f, 0.55f, 0.85f, 1.0f), new TopBuyerMemeEgg(sfx)},
            {"meme_sideways", "Sideways", "Meme PNG: price goes nowhere + Zzz & jam berputar.",
             ImVec4(0.75f, 0.65f, 1.00f, 1.0f), new SidewaysMemeEgg(sfx)},
            {"scam", "Ponzi Scheme", "Sirene + layar berguncang + checklist 2L.",
             ImVec4(1.00f, 0.40f, 0.40f, 1.0f), new ScamShieldEgg(sfx)},
            {"compound", "Compound Interest", "Kalkulator interaktif bunga majemuk + grafik.",
             ImVec4(0.45f, 1.00f, 0.65f, 1.0f), new CompoundGrowthEgg(sfx)},
        };
    }

    EasterEgg* resolve(const std::string& tag) const {
        for (const GimmickSlot& s : slots) {
            if (tag == s.tag) return s.egg;
        }
        return nullptr;   // "none" atau tag tidak dikenal -> tanpa gimmick
    }

    void destroyAll() {
        for (GimmickSlot& s : slots) {
            delete s.egg;     // Destruktor virtual -> SDL_Texture ikut dibersihkan
            s.egg = nullptr;
        }
        slots.clear();
    }
};

// ============================================================================
// UTILITAS STRING
// ============================================================================
static std::string trimStr(const std::string& s) {
    size_t start = s.find_first_not_of(" \t\r\n");
    if (start == std::string::npos) return "";
    size_t end = s.find_last_not_of(" \t\r\n");
    return s.substr(start, end - start + 1);
}

static std::string toLowerStr(const std::string& s) {
    std::string out = s;
    for (char& ch : out) ch = static_cast<char>(std::tolower(static_cast<unsigned char>(ch)));
    return out;
}

static bool fileExists(const char* path) {
    std::ifstream f(path);
    return f.good();
}

// ============================================================================
// MEMUAT FILE KAMUS
// ============================================================================
// Format baris: EN | ID | Kategori | Penjelasan | Contoh | Tag gimmick
static bool loadDictionaryFile(const std::string& path, Dictionary& dict, const GimmickRegistry& gimmicks) {
    std::ifstream file(path);
    if (!file.is_open()) return false;

    std::string line;
    int lineNo = 0;
    int loaded = 0;
    while (std::getline(file, line)) {
        ++lineNo;
        line = trimStr(line);
        if (line.empty() || line[0] == '#') continue;

        std::stringstream ss(line);
        std::string fields[6];
        int n = 0;
        while (n < 6 && std::getline(ss, fields[n], '|')) {
            fields[n] = trimStr(fields[n]);
            ++n;
        }
        if (n < 2 || fields[0].empty() || fields[1].empty()) {
            std::cerr << "[Kamus] Baris " << lineNo << " dilewati (format salah)\n";
            continue;
        }
        if (dict.enToId.contains(fields[0]) || dict.idToEn.contains(fields[1])) {
            std::cerr << "[Kamus] Peringatan baris " << lineNo << ": istilah duplikat '" << fields[0]
                      << "' / '" << fields[1] << "' (data lama ditimpa)\n";
        }

        std::string category = fields[2].empty() ? "Umum" : fields[2];
        EasterEgg* egg = gimmicks.resolve(fields[5]);
        if (!fields[5].empty() && fields[5] != "none" && egg == nullptr) {
            std::cerr << "[Kamus] Peringatan baris " << lineNo << ": tag gimmick '" << fields[5] << "' tidak dikenal\n";
        }
        dict.addTerm(fields[0], fields[1], category, fields[3], fields[4], egg);
        ++loaded;
    }
    std::cout << "[Kamus] " << loaded << " istilah dimuat dari " << path << "\n";
    return loaded > 0;
}

// Cadangan jika file data tidak ditemukan (aplikasi tetap bisa didemokan)
static void loadFallbackDictionary(Dictionary& dict, const GimmickRegistry& gimmicks) {
    struct Row { const char *en, *id, *cat, *desc, *ex, *tag; };
    const Row rows[] = {
        {"Moonshot", "Lonjakan Ekstrem", "Pergerakan Harga", "Kenaikan harga sangat tinggi dalam waktu singkat.", "Token itu moonshot 30 kali lipat.", "rocket"},
        {"Profit", "Cuan", "Slang Lokal", "Keuntungan dari selisih harga.", "Portofolio hari ini cuan.", "coin"},
        {"Cut Loss", "Jual Rugi", "Manajemen Risiko", "Menjual rugi untuk membatasi kerugian.", "Lebih baik cut loss sekarang.", "crash"},
        {"Paper Hands", "Mental Kerupuk", "Psikologi", "Buru-buru menjual saat harga turun sedikit.", "Baru turun dikit langsung jual.", "panic"},
        {"Whale", "Paus Pasar", "Pelaku Pasar", "Pemilik aset dalam jumlah sangat besar.", "Ada whale memindahkan 10.000 BTC.", "whale"},
        {"Diamond Hands", "Tangan Berlian", "Psikologi", "Tetap memegang aset walau harga bergejolak.", "Dia tetap tangan berlian.", "diamond"},
        {"Top Buyer", "Beli di Pucuk", "Slang Market", "Membeli tepat di harga tertinggi.", "Dia beli di pucuk.", "meme_pucuk"},
        {"Sideways", "Harga Datar", "Pergerakan Harga", "Harga bergerak mendatar tanpa tren.", "Sahamnya sideways terus.", "meme_sideways"},
        {"Ponzi Scheme", "Skema Ponzi", "Penipuan", "Membayar anggota lama dengan uang anggota baru.", "Waspada skema Ponzi.", "scam"},
        {"Compound Interest", "Bunga Majemuk", "Perencanaan Keuangan", "Bunga dihitung dari pokok + bunga sebelumnya.", "Mulai sejak muda.", "compound"},
        {"Dividend", "Dividen", "Saham", "Bagian laba yang dibagikan ke pemegang saham.", "Emiten rutin bagi dividen.", "coin"},
        {"Dump", "Anjlok", "Pergerakan Harga", "Penurunan harga drastis.", "Harga koin itu anjlok.", "crash"},
    };
    for (const Row& r : rows) {
        dict.addTerm(r.en, r.id, r.cat, r.desc, r.ex, gimmicks.resolve(r.tag));
    }
}

// ============================================================================
// KOMPONEN UI KECIL
// ============================================================================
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
    ImGui::BeginChild(id, ImVec2(0, 84.0f), ImGuiChildFlags_Borders, ImGuiWindowFlags_NoScrollbar);
    ImVec2 p = ImGui::GetWindowPos();
    ImVec2 s = ImGui::GetWindowSize();
    ImGui::GetWindowDrawList()->AddRectFilled(ImVec2(p.x, p.y), ImVec2(p.x + 5.0f, p.y + s.y), accentCol, 4.0f);
    ImGui::SetCursorPosX(ImGui::GetCursorPosX() + 6.0f);
    ImGui::TextDisabled("%s", label);
    ImGui::SetCursorPosX(ImGui::GetCursorPosX() + 6.0f);
    ImGui::TextColored(ImGui::ColorConvertU32ToFloat4(accentCol), "%s", value);
    ImGui::SetCursorPosX(ImGui::GetCursorPosX() + 6.0f);
    ImGui::TextDisabled("%s", sub);
    ImGui::EndChild();
}

// Tombol toggle dua kondisi (aktif = hijau)
static bool toggleButton(const char* label, bool active) {
    ImGui::PushStyleColor(ImGuiCol_Button, active ? ImVec4(0.10f, 0.58f, 0.36f, 1.0f) : ImVec4(0.14f, 0.18f, 0.25f, 1.0f));
    bool clicked = ImGui::Button(label);
    ImGui::PopStyleColor();
    return clicked;
}

struct HistoryItem {
    std::string term;
    bool enMode;
};

int main(int argc, char* argv[]) {
    (void)argc;
    (void)argv;
    std::srand(static_cast<unsigned>(std::time(nullptr)));

    if (SDL_Init(SDL_INIT_VIDEO | SDL_INIT_TIMER | SDL_INIT_GAMECONTROLLER) != 0) {
        std::cerr << "Error SDL_Init: " << SDL_GetError() << std::endl;
        return -1;
    }

    SoundFX sfx;
    if (!sfx.init()) {
        std::cerr << "[Audio] Perangkat audio tidak tersedia, efek suara dimatikan." << std::endl;
    }

    SDL_WindowFlags windowFlags = (SDL_WindowFlags)(SDL_WINDOW_RESIZABLE | SDL_WINDOW_ALLOW_HIGHDPI);
    SDL_Window* window = SDL_CreateWindow(
        "To The Moon // Kamus Kripto & Saham - Kelompok 8",
        SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED,
        1240, 820, windowFlags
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
    io.IniFilename = nullptr;   // Tidak membuat file imgui.ini

    // Font: Segoe UI (Windows) / DejaVu Sans (Linux) / font bawaan ImGui
    ImFont* bodyFont = nullptr;
    ImFont* titleFont = nullptr;
    const char* fontCandidates[][2] = {
        {"C:\\Windows\\Fonts\\segoeui.ttf", "C:\\Windows\\Fonts\\segoeuib.ttf"},
        {"/usr/share/fonts/truetype/dejavu/DejaVuSans.ttf", "/usr/share/fonts/truetype/dejavu/DejaVuSans-Bold.ttf"},
    };
    for (const auto& pair : fontCandidates) {
        if (fileExists(pair[0])) {
            bodyFont = io.Fonts->AddFontFromFileTTF(pair[0], 17.0f);
            titleFont = io.Fonts->AddFontFromFileTTF(fileExists(pair[1]) ? pair[1] : pair[0], 23.0f);
            break;
        }
    }
    if (!bodyFont) {
        bodyFont = io.Fonts->AddFontDefault();
        titleFont = bodyFont;
    }

    ThemeHelper::applyCryptoTheme();

    ImGui_ImplSDL2_InitForSDLRenderer(window, renderer);
    ImGui_ImplSDLRenderer2_Init(renderer);

    GimmickRegistry gimmicks;
    gimmicks.init(&sfx);

    Dictionary dict;
    bool loadedFromFile = loadDictionaryFile("data/kamus_crypto.txt", dict, gimmicks) ||
                          loadDictionaryFile("../data/kamus_crypto.txt", dict, gimmicks);
    if (!loadedFromFile) {
        std::cerr << "[Kamus] File data/kamus_crypto.txt tidak ditemukan, memakai kamus cadangan." << std::endl;
        loadFallbackDictionary(dict, gimmicks);
    }

    // ---------------- State UI ----------------
    bool isEnToId = true;
    char searchBuf[128] = "";
    bool hasSearched = false;
    bool foundResult = false;
    bool foundInOtherMode = false;
    std::string lastQuery;
    CustomHashMap::Entry result;
    size_t resBucketIdx = 0;
    EasterEgg* activeGimmick = nullptr;
    std::vector<HistoryItem> searchHistory;
    bool confirmDelete = false;          // Hapus istilah butuh 2x klik (konfirmasi)
    std::string deleteFeedback;
    gui::TermListState termListState;    // Tab Daftar Istilah
    gui::BenchmarkState benchState;      // Tab Benchmark

    // Form tambah istilah
    char newEnBuf[128] = "";
    char newIdBuf[128] = "";
    char newCatBuf[64] = "Slang Market";
    char newDescBuf[256] = "";
    char newExBuf[256] = "";
    int newEggIdx = static_cast<int>(gimmicks.slots.size());   // default: none
    std::string addFeedback;
    bool addFeedbackOk = true;

    // Visualizer & navigasi tab
    int visualizerTargetMap = 0;
    char hashProbeBuf[128] = "";
    bool focusKamusTabOnce = false;

    auto activeMap = [&]() -> CustomHashMap& { return isEnToId ? dict.enToId : dict.idToEn; };
    auto otherMap = [&]() -> CustomHashMap& { return isEnToId ? dict.idToEn : dict.enToId; };

    auto setMode = [&](bool enMode) {
        if (isEnToId != enMode) {
            isEnToId = enMode;
            hasSearched = false;
            activeGimmick = nullptr;
        }
    };

    auto pushHistory = [&](const std::string& term) {
        for (size_t i = 0; i < searchHistory.size(); ++i) {
            if (toLowerStr(searchHistory[i].term) == toLowerStr(term)) {
                searchHistory.erase(searchHistory.begin() + static_cast<long>(i));
                break;
            }
        }
        searchHistory.insert(searchHistory.begin(), HistoryItem{term, isEnToId});
        if (searchHistory.size() > 6) searchHistory.resize(6);
    };

    auto performSearch = [&](const std::string& rawQuery) {
        std::string query = trimStr(rawQuery);
        if (query.empty()) return;

        lastQuery = query;
        hasSearched = true;
        confirmDelete = false;
        deleteFeedback.clear();
        foundResult = activeMap().searchEntry(query, result);
        if (foundResult) {
            foundInOtherMode = false;
            resBucketIdx = activeMap().computeBucketIndex(query);
            activeGimmick = result.gimmick;
            pushHistory(result.displayKey);
            if (activeGimmick) activeGimmick->onTrigger();
        } else {
            foundInOtherMode = otherMap().contains(query);
            activeGimmick = nullptr;
        }
    };

    auto searchFor = [&](const std::string& term, bool enMode) {
        setMode(enMode);
        std::snprintf(searchBuf, sizeof(searchBuf), "%s", term.c_str());
        performSearch(term);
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

        // Screen shake polimorfik: gimmick yang aktif menentukan intensitasnya
        float shake = activeGimmick ? activeGimmick->getScreenShake() : 0.0f;
        float tNow = static_cast<float>(ImGui::GetTime());
        ImVec2 shakeOffset(std::sin(tNow * 71.0f) * shake, std::cos(tNow * 53.0f) * shake);

        const ImGuiViewport* viewport = ImGui::GetMainViewport();
        ImGui::SetNextWindowPos(ImVec2(viewport->WorkPos.x + shakeOffset.x, viewport->WorkPos.y + shakeOffset.y));
        ImGui::SetNextWindowSize(viewport->WorkSize);
        ImGuiWindowFlags rootFlags = ImGuiWindowFlags_NoTitleBar | ImGuiWindowFlags_NoResize |
                                     ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoCollapse |
                                     ImGuiWindowFlags_NoScrollbar | ImGuiWindowFlags_NoBringToFrontOnFocus;
        ImGui::Begin("ToTheMoonRoot", nullptr, rootFlags);

        // ====================================================================
        // HEADER TERMINAL TRADING
        // ====================================================================
        {
            ImVec2 hp = ImGui::GetCursorScreenPos();
            float hw = ImGui::GetContentRegionAvail().x;
            ImDrawList* dl = ImGui::GetWindowDrawList();
            dl->AddRectFilled(hp, ImVec2(hp.x + hw, hp.y + 52.0f), IM_COL32(18, 24, 36, 255), 8.0f);
            dl->AddRect(hp, ImVec2(hp.x + hw, hp.y + 52.0f), IM_COL32(45, 60, 85, 255), 8.0f);
            dl->AddRectFilled(hp, ImVec2(hp.x + hw, hp.y + 3.0f), IM_COL32(245, 190, 45, 255), 4.0f);

            ImGui::SetCursorPos(ImVec2(ImGui::GetCursorPosX() + 14.0f, ImGui::GetCursorPosY() + 11.0f));
            ImGui::PushFont(titleFont);
            ImGui::TextColored(ImVec4(0.98f, 0.80f, 0.22f, 1.0f), "TO THE MOON");
            ImGui::PopFont();

            ImGui::SameLine();
            ImGui::SetCursorPosY(ImGui::GetCursorPosY() + 4.0f);
            ImGui::TextColored(ImVec4(0.75f, 0.82f, 0.92f, 1.0f),
                               "  |  Kamus Kripto, Saham & Finansial (English <-> Indonesia)  |  Kelompok 8");

            char statBadge[64];
            std::snprintf(statBadge, sizeof(statBadge), "HashMap: %zu Istilah | %zu Bucket",
                          dict.enToId.getSize(), dict.enToId.getCapacity());
            float badgeW = ImGui::CalcTextSize(statBadge).x + 28.0f;
            ImGui::SameLine(hw - badgeW - 120.0f);
            drawBadgePill(statBadge, IM_COL32(20, 75, 50, 255), IM_COL32(90, 245, 165, 255));

            ImGui::SameLine(hw - 105.0f);
            bool audioOn = sfx.isEnabled();
            if (ImGui::Checkbox("Sound FX", &audioOn)) sfx.setEnabled(audioOn);
            if (!sfx.isAvailable() && ImGui::IsItemHovered()) {
                ImGui::SetTooltip("Perangkat audio tidak terdeteksi");
            }

            ImGui::SetCursorScreenPos(ImVec2(hp.x, hp.y + 58.0f));
        }

        // ====================================================================
        // TICKER PASAR BERJALAN
        // ====================================================================
        {
            struct TickerItem { const char* symbol; const char* delta; bool up; };
            const TickerItem items[] = {
                {"BTC/IDR", "+12.4% [MOONSHOT]", true},
                {"ETH/USD", "+8.2% [BREAKOUT]", true},
                {"IHSG", "+1.8% [DIVIDEN]", true},
                {"MEME-X", "-87.5% [DUMP]", false},
                {"SOL/USD", "+15.3% [SEROK BAWAH]", true},
                {"LEVERAGE 50x", "-100% [LIKUIDASI]", false},
                {"KOIN-BODONG", "-99% [SKEMA PONZI]", false},
            };

            float w = ImGui::GetContentRegionAvail().x;
            ImVec2 p = ImGui::GetCursorScreenPos();
            ImDrawList* dl = ImGui::GetWindowDrawList();
            dl->AddRectFilled(p, ImVec2(p.x + w, p.y + 26.0f), IM_COL32(14, 18, 26, 255), 5.0f);
            dl->PushClipRect(p, ImVec2(p.x + w, p.y + 26.0f), true);

            float loopWidth = 0.0f;
            for (const auto& item : items) {
                loopWidth += ImGui::CalcTextSize(item.symbol).x + 6.0f + ImGui::CalcTextSize(item.delta).x + 26.0f;
            }
            float offset = std::fmod(static_cast<float>(ImGui::GetTime()) * 58.0f, loopWidth);
            int passes = 2 + static_cast<int>(w / loopWidth);
            for (int pass = 0; pass < passes; ++pass) {
                float x = p.x + 14.0f - offset + pass * loopWidth;
                for (const auto& item : items) {
                    dl->AddText(ImVec2(x, p.y + 5.0f), IM_COL32(220, 230, 245, 255), item.symbol);
                    x += ImGui::CalcTextSize(item.symbol).x + 6.0f;
                    dl->AddText(ImVec2(x, p.y + 5.0f),
                                item.up ? IM_COL32(45, 225, 130, 255) : IM_COL32(245, 75, 85, 255), item.delta);
                    x += ImGui::CalcTextSize(item.delta).x + 26.0f;
                }
            }
            dl->PopClipRect();
            ImGui::Dummy(ImVec2(w, 30.0f));
        }

        float bodyHeight = ImGui::GetContentRegionAvail().y - 36.0f;
        if (bodyHeight < 200.0f) bodyHeight = 200.0f;
        ImGui::BeginChild("MainBodyRegion", ImVec2(0, bodyHeight), ImGuiChildFlags_None);

        if (ImGui::BeginTabBar("MainTabs")) {
            // ================================================================
            // TAB 1: KAMUS DWIBAHASA & GIMMICK
            // ================================================================
            ImGuiTabItemFlags kamusTabFlags = focusKamusTabOnce ? ImGuiTabItemFlags_SetSelected : ImGuiTabItemFlags_None;
            focusKamusTabOnce = false;

            if (ImGui::BeginTabItem("  Kamus & Easter Egg  ", nullptr, kamusTabFlags)) {
                float availW = ImGui::GetContentRegionAvail().x;
                float leftW = availW * 0.46f;

                // ------------------- PANEL KIRI -------------------
                ImGui::BeginChild("LeftDictionaryPane", ImVec2(leftW, 0), ImGuiChildFlags_Borders);

                ImGui::TextColored(ImVec4(0.45f, 0.85f, 1.0f, 1.0f), "Arah:");
                ImGui::SameLine();
                if (toggleButton("English -> Indonesia", isEnToId)) setMode(true);
                ImGui::SameLine();
                if (toggleButton("Indonesia -> English", !isEnToId)) setMode(false);
                ImGui::SameLine();
                if (ImGui::SmallButton("<->")) {
                    // Tukar arah sekaligus mencari terjemahan hasil terakhir
                    if (hasSearched && foundResult) {
                        searchFor(result.translation, !isEnToId);
                    } else {
                        setMode(!isEnToId);
                    }
                }
                if (ImGui::IsItemHovered()) ImGui::SetTooltip("Tukar arah terjemahan");

                ImGui::Spacing();
                ImGui::SetNextItemWidth(ImGui::GetContentRegionAvail().x - 196.0f);
                bool enterPressed = ImGui::InputTextWithHint(
                    "##search",
                    isEnToId ? "Cari istilah English (mis. Whale, Cut Loss)..."
                             : "Cari istilah Indonesia (mis. Cuan, Anjlok)...",
                    searchBuf, sizeof(searchBuf), ImGuiInputTextFlags_EnterReturnsTrue);
                ImGui::SameLine();
                if (ImGui::Button("Cari", ImVec2(60, 0)) || enterPressed) {
                    performSearch(searchBuf);
                }
                ImGui::SameLine();
                if (ImGui::Button("Acak", ImVec2(58, 0))) {
                    std::vector<std::string> all = activeMap().autocomplete("", activeMap().getSize());
                    if (!all.empty()) {
                        const std::string& pick = all[static_cast<size_t>(std::rand()) % all.size()];
                        std::snprintf(searchBuf, sizeof(searchBuf), "%s", pick.c_str());
                        performSearch(pick);
                    }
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

                // Autocomplete (bonus)
                std::string typed = trimStr(searchBuf);
                std::vector<std::string> suggestions = activeMap().autocomplete(typed, 6);
                if (!suggestions.empty()) {
                    ImGui::Spacing();
                    ImGui::TextDisabled(typed.empty() ? "Coba klik cepat:" : "Saran kata (autocomplete):");
                    for (size_t i = 0; i < suggestions.size(); ++i) {
                        if (i % 3 != 0) ImGui::SameLine();
                        ImGui::PushID(static_cast<int>(i));
                        ImGui::PushStyleColor(ImGuiCol_Button, ImVec4(0.14f, 0.20f, 0.30f, 1.0f));
                        if (ImGui::SmallButton(suggestions[i].c_str())) {
                            std::snprintf(searchBuf, sizeof(searchBuf), "%s", suggestions[i].c_str());
                            performSearch(suggestions[i]);
                        }
                        ImGui::PopStyleColor();
                        ImGui::PopID();
                    }
                }

                // Riwayat pencarian
                if (!searchHistory.empty()) {
                    ImGui::Spacing();
                    ImGui::TextDisabled("Terakhir dicari:");
                    for (size_t i = 0; i < searchHistory.size(); ++i) {
                        ImGui::SameLine();
                        ImGui::PushID(100 + static_cast<int>(i));
                        ImGui::PushStyleColor(ImGuiCol_Button, ImVec4(0.18f, 0.16f, 0.25f, 1.0f));
                        if (ImGui::SmallButton(searchHistory[i].term.c_str())) {
                            HistoryItem item = searchHistory[i];   // Salin: vector bisa berubah saat search
                            searchFor(item.term, item.enMode);
                        }
                        ImGui::PopStyleColor();
                        ImGui::PopID();
                    }
                }

                ImGui::Spacing();
                ImGui::Separator();
                ImGui::Spacing();

                // Kartu hasil
                if (!hasSearched) {
                    ImGui::BeginChild("PromptCard", ImVec2(0, 0), ImGuiChildFlags_Borders | ImGuiChildFlags_AutoResizeY);
                    if (!deleteFeedback.empty()) {
                        ImGui::TextColored(ImVec4(1.0f, 0.55f, 0.55f, 1.0f), "[TERHAPUS] %s", deleteFeedback.c_str());
                        ImGui::Spacing();
                    }
                    ImGui::TextColored(ImVec4(0.98f, 0.80f, 0.22f, 1.0f), "SIAP MENCARI ISTILAH MARKET");
                    ImGui::Spacing();
                    ImGui::TextWrapped("Ketik istilah lalu tekan Enter, atau klik saran di atas. Setiap kata dicari "
                                       "dengan Custom Hash Map (FNV-1a + separate chaining) dalam waktu O(1) rata-rata. "
                                       "Kata tertentu memicu Easter Egg di panel kanan.");
                    ImGui::EndChild();
                } else if (foundResult) {
                    ImGui::BeginChild("ResultCard", ImVec2(0, 0), ImGuiChildFlags_Borders | ImGuiChildFlags_AutoResizeY);
                    ImGui::PushFont(titleFont);
                    ImGui::TextColored(ImVec4(0.98f, 0.82f, 0.25f, 1.0f), "%s", result.displayKey.c_str());
                    ImGui::PopFont();

                    drawBadgePill(result.category.c_str(), IM_COL32(30, 70, 115, 255), IM_COL32(140, 215, 255, 255));
                    ImGui::SameLine();
                    char bucketBadge[32];
                    std::snprintf(bucketBadge, sizeof(bucketBadge), "Bucket #%zu", resBucketIdx);
                    drawBadgePill(bucketBadge, IM_COL32(45, 55, 72, 255), IM_COL32(220, 230, 245, 255));

                    ImGui::Spacing();
                    ImGui::TextColored(ImVec4(0.20f, 0.95f, 0.55f, 1.0f), "%s: %s",
                                       isEnToId ? "Bahasa Indonesia" : "English", result.translation.c_str());
                    if (!result.description.empty()) {
                        ImGui::Spacing();
                        ImGui::TextDisabled("Arti:");
                        ImGui::TextWrapped("%s", result.description.c_str());
                    }
                    if (!result.example.empty()) {
                        ImGui::Spacing();
                        ImGui::TextDisabled("Contoh kalimat:");
                        ImGui::TextWrapped("\"%s\"", result.example.c_str());
                    }
                    ImGui::Spacing();
                    if (activeGimmick) {
                        ImGui::TextColored(ImVec4(0.98f, 0.80f, 0.22f, 1.0f), "Easter Egg aktif: %s", activeGimmick->getName());
                    } else {
                        ImGui::TextDisabled("Easter Egg: (tidak ada gimmick khusus)");
                    }

                    // Hapus istilah dari kedua hash map (fitur CLI Christian, kini di GUI)
                    ImGui::Spacing();
                    ImGui::PushStyleColor(ImGuiCol_Button, confirmDelete ? ImVec4(0.75f, 0.15f, 0.20f, 1.0f)
                                                                         : ImVec4(0.35f, 0.16f, 0.20f, 1.0f));
                    if (ImGui::SmallButton(confirmDelete ? "Yakin? Klik lagi untuk menghapus" : "Hapus istilah ini")) {
                        if (!confirmDelete) {
                            confirmDelete = true;
                        } else {
                            std::string removed = result.displayKey;
                            if (dict.removeTerm(removed, isEnToId)) {
                                deleteFeedback = "\"" + removed + "\" dan padanannya dihapus dari kedua Hash Map.";
                            }
                            hasSearched = false;
                            activeGimmick = nullptr;
                            confirmDelete = false;
                            searchBuf[0] = '\0';
                        }
                    }
                    ImGui::PopStyleColor();
                    if (confirmDelete) {
                        ImGui::SameLine();
                        if (ImGui::SmallButton("Batal")) confirmDelete = false;
                    }
                    ImGui::EndChild();
                } else {
                    ImGui::BeginChild("NotFoundCard", ImVec2(0, 0), ImGuiChildFlags_Borders | ImGuiChildFlags_AutoResizeY);
                    ImGui::TextColored(ImVec4(0.95f, 0.35f, 0.35f, 1.0f), "Istilah \"%s\" tidak ditemukan.", lastQuery.c_str());
                    ImGui::Spacing();
                    if (foundInOtherMode) {
                        ImGui::TextWrapped("Kata ini ada di arah %s.", isEnToId ? "Indonesia -> English" : "English -> Indonesia");
                        if (ImGui::Button("Tukar arah & tampilkan")) {
                            searchFor(lastQuery, !isEnToId);
                        }
                    } else {
                        ImGui::TextWrapped("Periksa ejaan, klik saran autocomplete, atau tambahkan istilah baru lewat form di bawah.");
                    }
                    ImGui::EndChild();
                }

                // Form tambah istilah
                ImGui::Spacing();
                if (ImGui::CollapsingHeader("+ Tambah Istilah Baru (Demo Dynamic Rehashing)")) {
                    ImGui::InputText("Istilah English", newEnBuf, sizeof(newEnBuf));
                    ImGui::InputText("Padanan Indonesia", newIdBuf, sizeof(newIdBuf));
                    ImGui::InputText("Kategori", newCatBuf, sizeof(newCatBuf));
                    ImGui::InputText("Penjelasan", newDescBuf, sizeof(newDescBuf));
                    ImGui::InputText("Contoh Kalimat", newExBuf, sizeof(newExBuf));

                    int noneIdx = static_cast<int>(gimmicks.slots.size());
                    const char* preview = (newEggIdx >= 0 && newEggIdx < noneIdx) ? gimmicks.slots[static_cast<size_t>(newEggIdx)].tag : "none";
                    if (ImGui::BeginCombo("Gimmick", preview)) {
                        for (int i = 0; i <= noneIdx; ++i) {
                            const char* tag = (i < noneIdx) ? gimmicks.slots[static_cast<size_t>(i)].tag : "none";
                            if (ImGui::Selectable(tag, newEggIdx == i)) newEggIdx = i;
                        }
                        ImGui::EndCombo();
                    }

                    if (ImGui::Button("Simpan ke Hash Map")) {
                        std::string enStr = trimStr(newEnBuf);
                        std::string idStr = trimStr(newIdBuf);
                        if (enStr.empty() || idStr.empty()) {
                            addFeedback = "Istilah English dan padanan Indonesia tidak boleh kosong!";
                            addFeedbackOk = false;
                        } else {
                            EasterEgg* egg = (newEggIdx >= 0 && newEggIdx < noneIdx) ? gimmicks.slots[static_cast<size_t>(newEggIdx)].egg : nullptr;
                            bool existed = dict.enToId.contains(enStr);
                            std::string cat = trimStr(newCatBuf);
                            bool rehashed = dict.addTerm(enStr, idStr, cat.empty() ? "Umum" : cat,
                                                         trimStr(newDescBuf), trimStr(newExBuf), egg);
                            addFeedbackOk = true;
                            if (rehashed) {
                                addFeedback = "Tersimpan! Dynamic Rehashing terpicu (kapasitas naik ke prima berikutnya).";
                            } else if (existed) {
                                addFeedback = "Istilah sudah ada, datanya diperbarui di kedua Hash Map.";
                            } else {
                                addFeedback = "Istilah baru tersimpan di kedua Hash Map.";
                            }
                            newEnBuf[0] = '\0';
                            newIdBuf[0] = '\0';
                            newDescBuf[0] = '\0';
                            newExBuf[0] = '\0';
                            hasSearched = false;     // Hasil lama mungkin sudah berubah
                            activeGimmick = nullptr;
                        }
                    }
                    if (!addFeedback.empty()) {
                        ImGui::TextColored(addFeedbackOk ? ImVec4(0.30f, 0.95f, 0.60f, 1.0f) : ImVec4(1.0f, 0.4f, 0.4f, 1.0f),
                                           "%s", addFeedback.c_str());
                    }
                }

                ImGui::EndChild();
                ImGui::SameLine();

                // ------------------- PANEL KANAN: PANGGUNG GIMMICK -------------------
                ImGui::BeginChild("RightGimmickPane", ImVec2(0, 0), ImGuiChildFlags_Borders);
                ImGui::TextColored(ImVec4(0.98f, 0.80f, 0.22f, 1.0f), "EASTER EGG & GIMMICK STAGE");
                if (activeGimmick) {
                    ImGui::SameLine(ImGui::GetContentRegionAvail().x - 160.0f);
                    if (ImGui::SmallButton("Replay")) activeGimmick->onTrigger();
                    ImGui::SameLine();
                    if (ImGui::SmallButton("Tutup")) activeGimmick = nullptr;
                }
                ImGui::Separator();
                ImGui::Spacing();

                if (activeGimmick) {
                    activeGimmick->renderUI(renderer);   // <-- POLIMORFISME
                } else {
                    ImGui::TextWrapped("Belum ada Easter Egg aktif. Cari sebuah istilah atau klik \"Coba\" "
                                       "di salah satu dari %zu gimmick berikut:", gimmicks.slots.size());
                    ImGui::Spacing();
                    for (size_t i = 0; i < gimmicks.slots.size(); ++i) {
                        const GimmickSlot& s = gimmicks.slots[i];
                        ImGui::PushID(static_cast<int>(i));
                        ImGui::BeginChild("QuickCard", ImVec2(0, 0), ImGuiChildFlags_Borders | ImGuiChildFlags_AutoResizeY);
                        ImGui::TextColored(s.color, "%zu. %s", i + 1, s.egg->getName());
                        ImGui::SameLine(ImGui::GetContentRegionAvail().x - 60.0f);
                        if (ImGui::SmallButton("Coba")) {
                            searchFor(s.demoKeyword, true);
                        }
                        ImGui::TextDisabled("%s  (kata: %s)", s.description, s.demoKeyword);
                        ImGui::EndChild();
                        ImGui::PopID();
                    }
                }
                ImGui::EndChild();

                ImGui::EndTabItem();
            }

            // ================================================================
            // TAB: DAFTAR SELURUH ISTILAH + STATISTIK (getAllEntries)
            // ================================================================
            if (ImGui::BeginTabItem("  Daftar Istilah  ")) {
                std::string clickedTerm;
                bool clickedEnMode = true;
                if (gui::drawTermListPanel(termListState, dict, clickedTerm, clickedEnMode)) {
                    searchFor(clickedTerm, clickedEnMode);   // Pindah ke tab Kamus & tampilkan
                }
                ImGui::EndTabItem();
            }

            // ================================================================
            // TAB 2 (BONUS): HASH MAP BUCKET VISUALIZER
            // ================================================================
            if (ImGui::BeginTabItem("  Hash Map Visualizer (Bonus)  ")) {
                ImGui::RadioButton("Hash Map: English -> Indonesia", &visualizerTargetMap, 0);
                ImGui::SameLine();
                ImGui::RadioButton("Hash Map: Indonesia -> English", &visualizerTargetMap, 1);

                const CustomHashMap& inspectMap = (visualizerTargetMap == 0) ? dict.enToId : dict.idToEn;

                ImGui::Spacing();
                char valSize[32], valCap[32], valCol[32], valRehash[32];
                std::snprintf(valSize, sizeof(valSize), "%zu Istilah", inspectMap.getSize());
                std::snprintf(valCap, sizeof(valCap), "%zu Bucket (Prima)", inspectMap.getCapacity());
                std::snprintf(valCol, sizeof(valCol), "%zu Collision", inspectMap.getCollisionCount());
                std::snprintf(valRehash, sizeof(valRehash), "%zu Kali", inspectMap.getRehashCount());

                if (ImGui::BeginTable("HashKpi", 4)) {
                    ImGui::TableNextColumn();
                    drawStatCard("KpiN", "JUMLAH ELEMEN (N)", valSize, "Total key tersimpan", IM_COL32(45, 220, 130, 255));
                    ImGui::TableNextColumn();
                    drawStatCard("KpiM", "KAPASITAS TABEL (M)", valCap, "Selalu bilangan prima", IM_COL32(70, 195, 255, 255));
                    ImGui::TableNextColumn();
                    drawStatCard("KpiC", "SEPARATE CHAINING", valCol, "Node tambahan di bucket terisi", IM_COL32(250, 195, 50, 255));
                    ImGui::TableNextColumn();
                    drawStatCard("KpiR", "DYNAMIC REHASHING", valRehash, "Terpicu saat alpha > 0.75", IM_COL32(195, 135, 255, 255));
                    ImGui::EndTable();
                }

                ImGui::Spacing();
                float lf = static_cast<float>(inspectMap.getLoadFactor());
                ImVec4 lfCol = (lf < 0.50f) ? ImVec4(0.15f, 0.80f, 0.45f, 1.0f)
                             : (lf < 0.70f) ? ImVec4(0.95f, 0.75f, 0.20f, 1.0f)
                                            : ImVec4(0.95f, 0.35f, 0.30f, 1.0f);
                ImGui::PushStyleColor(ImGuiCol_PlotHistogram, lfCol);
                char lfOverlay[80];
                std::snprintf(lfOverlay, sizeof(lfOverlay), "Load Factor (alpha = N/M): %.3f  /  Batas Rehash: 0.750", lf);
                ImGui::ProgressBar(std::min(1.0f, lf / 0.75f), ImVec2(-1.0f, 24.0f), lfOverlay);
                ImGui::PopStyleColor();
                ImGui::TextDisabled("Rantai terpanjang (worst-case lookup): %zu node   |   Bucket kosong: %zu / %zu",
                                    inspectMap.getMaxChainLength(), inspectMap.getEmptyBucketCount(),
                                    inspectMap.getCapacity());

                ImGui::Spacing();
                ImGui::SetNextItemWidth(320.0f);
                ImGui::InputTextWithHint("##probe", "Uji indeks hash kata (mis. Whale)...", hashProbeBuf, sizeof(hashProbeBuf));
                int probedBucket = -1;
                std::string probe = trimStr(hashProbeBuf);
                if (!probe.empty()) {
                    probedBucket = static_cast<int>(inspectMap.computeBucketIndex(probe));
                    ImGui::SameLine();
                    ImGui::TextColored(ImVec4(0.98f, 0.82f, 0.25f, 1.0f), "-> FNV-1a(\"%s\") %% %zu = Bucket [%d]  %s",
                                       probe.c_str(), inspectMap.getCapacity(), probedBucket,
                                       inspectMap.contains(probe) ? "(ADA di tabel)" : "(belum ada)");
                }

                ImGui::Spacing();
                ImGui::BeginChild("BucketTableScroll", ImVec2(0, 0), ImGuiChildFlags_Borders);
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
                            for (const std::string& k : bucket.chainKeys) chainText += "[" + k + "] -> ";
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
            // TAB: BENCHMARK O(1) vs O(N) (benchmark Christian, kini di GUI)
            // ================================================================
            if (ImGui::BeginTabItem("  Benchmark O(1)  ")) {
                gui::drawBenchmarkPanel(benchState);
                ImGui::EndTabItem();
            }

            // ================================================================
            // TAB 3: TIM & PANDUAN
            // ================================================================
            if (ImGui::BeginTabItem("  Tim Kelompok 8 & Panduan  ")) {
                ImGui::TextColored(ImVec4(0.98f, 0.80f, 0.22f, 1.0f), "ANGGOTA KELOMPOK 8 - TO THE MOON (CUSTOM HASH MAP)");
                ImGui::Separator();
                ImGui::Spacing();

                if (ImGui::BeginTable("TeamGrid", 3)) {
                    for (int i = 0; i < 5; ++i) {
                        const TeamMember& m = TEAM_MEMBERS[i];
                        ImGui::TableNextColumn();
                        ImGui::PushID(i);
                        ImGui::BeginChild("MemberCard", ImVec2(0, 92.0f), ImGuiChildFlags_Borders, ImGuiWindowFlags_NoScrollbar);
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
                    ImGui::EndTable();
                }

                ImGui::Spacing();
                ImGui::TextColored(ImVec4(0.45f, 0.85f, 1.0f, 1.0f), "CARA PENGGUNAAN & DEMO CEPAT");
                ImGui::Separator();
                ImGui::Spacing();

                ImGui::BeginChild("GuideBox", ImVec2(0, 0), ImGuiChildFlags_Borders);
                ImGui::BulletText("English -> Indonesia: ketik 'Whale', 'Cut Loss', 'Moonshot', atau 'Diamond Hands' lalu Enter.");
                ImGui::BulletText("Indonesia -> English: klik 'Indonesia -> English', lalu cari 'Cuan', 'Anjlok', 'Dividen', atau 'Paus Pasar'.");
                ImGui::BulletText("Tombol '<->' menukar arah sekaligus mencari terjemahan dari hasil terakhir.");
                ImGui::BulletText("Huruf besar/kecil bebas ('WHALE' = 'whale'); saran kata muncul otomatis saat mengetik.");
                ImGui::BulletText("Demo Dynamic Rehashing: tambah beberapa istilah lewat form, lalu lihat tab 'Hash Map Visualizer'.");
                ImGui::Spacing();
                ImGui::TextDisabled("Klik untuk langsung mencoba setiap gimmick (%zu jenis):", gimmicks.slots.size());
                for (size_t i = 0; i < gimmicks.slots.size(); ++i) {
                    if (i % 5 != 0) ImGui::SameLine();
                    ImGui::PushID(200 + static_cast<int>(i));
                    if (ImGui::Button(gimmicks.slots[i].demoKeyword)) {
                        searchFor(gimmicks.slots[i].demoKeyword, true);
                    }
                    ImGui::PopID();
                }
                ImGui::EndChild();
                ImGui::EndTabItem();
            }

            ImGui::EndTabBar();
        }
        ImGui::EndChild();   // MainBodyRegion

        // ====================================================================
        // FOOTER ANGGOTA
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
            ImGui::Dummy(ImVec2(fw, 30.0f));
        }

        ImGui::End();

        ImGui::Render();
        SDL_SetRenderDrawColor(renderer, 14, 18, 26, 255);
        SDL_RenderClear(renderer);
        ImGui_ImplSDLRenderer2_RenderDrawData(ImGui::GetDrawData(), renderer);
        SDL_RenderPresent(renderer);
    }

    // Urutan pembersihan: gimmick (punya SDL_Texture) dihapus SEBELUM renderer
    activeGimmick = nullptr;
    gimmicks.destroyAll();
    sfx.shutdown();

    ImGui_ImplSDLRenderer2_Shutdown();
    ImGui_ImplSDL2_Shutdown();
    ImGui::DestroyContext();

    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();
    return 0;   // Destruktor Dictionary membebaskan seluruh HashNode
}
