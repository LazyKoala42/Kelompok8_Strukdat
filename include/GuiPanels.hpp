#pragma once

#include <algorithm>
#include <cctype>
#include <cmath>
#include <cstdio>
#include <string>
#include <vector>
#include "../libs/imgui/imgui.h"
#include "Benchmark.hpp"
#include "Dictionary.hpp"
#include "EasterEgg.hpp"
#include "HashMap.hpp"

/**
 * ============================================================================
 * PANEL GUI TAMBAHAN (integrasi fitur CLI & benchmark Christian ke GUI)
 * ============================================================================
 *  - drawTermListPanel  : daftar seluruh istilah (getAllEntries) + filter +
 *                         statistik kedua hash map (getMaxChainLength, dll.)
 *  - drawBenchmarkPanel : menjalankan benchmark Hash Map vs pencarian linear
 *                         langsung dari GUI dan menampilkan tabel + grafik
 */
namespace gui {

inline std::string lowerCopy(const std::string& s) {
    std::string out = s;
    for (char& ch : out) ch = static_cast<char>(std::tolower(static_cast<unsigned char>(ch)));
    return out;
}

// ---------------------------------------------------------------------------
// TAB: DAFTAR ISTILAH
// ---------------------------------------------------------------------------
struct TermListState {
    char filter[64] = "";
    int direction = 0;   // 0 = English -> Indonesia, 1 = Indonesia -> English
};

inline void drawMapStatsColumn(const char* title, const CustomHashMap& map) {
    ImGui::TextColored(ImVec4(0.98f, 0.80f, 0.22f, 1.0f), "%s", title);
    if (ImGui::BeginTable(title, 2, ImGuiTableFlags_RowBg | ImGuiTableFlags_BordersInnerH)) {
        auto row = [](const char* label, const std::string& value) {
            ImGui::TableNextRow();
            ImGui::TableSetColumnIndex(0);
            ImGui::TextDisabled("%s", label);
            ImGui::TableSetColumnIndex(1);
            ImGui::TextUnformatted(value.c_str());
        };
        char lf[16];
        std::snprintf(lf, sizeof(lf), "%.3f", map.getLoadFactor());
        row("Jumlah entri", std::to_string(map.getSize()));
        row("Kapasitas (prima)", std::to_string(map.getCapacity()));
        row("Load factor", lf);
        row("Total kolisi", std::to_string(map.getCollisionCount()));
        row("Rehash", std::to_string(map.getRehashCount()) + " kali");
        row("Rantai terpanjang", std::to_string(map.getMaxChainLength()) + " node");
        row("Bucket kosong", std::to_string(map.getEmptyBucketCount()));
        ImGui::EndTable();
    }
}

// Mengembalikan true jika pengguna mengklik sebuah istilah (untuk dicari)
inline bool drawTermListPanel(TermListState& st, const Dictionary& dict, std::string& outTerm, bool& outEnMode) {
    bool clicked = false;
    const CustomHashMap& map = (st.direction == 0) ? dict.enToId : dict.idToEn;

    // Kolom kiri: statistik kedua hash map
    ImGui::BeginChild("TermStats", ImVec2(300.0f, 0), ImGuiChildFlags_Borders);
    drawMapStatsColumn("HASH MAP English -> Indonesia", dict.enToId);
    ImGui::Spacing();
    ImGui::Separator();
    ImGui::Spacing();
    drawMapStatsColumn("HASH MAP Indonesia -> English", dict.idToEn);
    ImGui::Spacing();
    ImGui::TextWrapped("Kedua tabel selalu berisi jumlah entri yang sama karena setiap istilah "
                       "disimpan dua arah oleh Dictionary.");
    ImGui::EndChild();
    ImGui::SameLine();

    // Kolom kanan: daftar seluruh istilah dari getAllEntries()
    ImGui::BeginChild("TermList", ImVec2(0, 0), ImGuiChildFlags_Borders);
    ImGui::RadioButton("Urut English", &st.direction, 0);
    ImGui::SameLine();
    ImGui::RadioButton("Urut Indonesia", &st.direction, 1);
    ImGui::SameLine();
    ImGui::SetNextItemWidth(std::max(120.0f, ImGui::GetContentRegionAvail().x));
    ImGui::InputTextWithHint("##termfilter", "Filter istilah / kategori...", st.filter, sizeof(st.filter));

    std::vector<CustomHashMap::Entry> entries = map.getAllEntries();
    std::sort(entries.begin(), entries.end(), [](const CustomHashMap::Entry& a, const CustomHashMap::Entry& b) {
        return lowerCopy(a.displayKey) < lowerCopy(b.displayKey);
    });

    std::string f = lowerCopy(st.filter);
    size_t shown = 0;
    if (ImGui::BeginTable("AllTerms", 4, ImGuiTableFlags_Borders | ImGuiTableFlags_RowBg |
                                         ImGuiTableFlags_ScrollY | ImGuiTableFlags_Resizable,
                          ImVec2(0, ImGui::GetContentRegionAvail().y - 26.0f))) {
        ImGui::TableSetupScrollFreeze(0, 1);
        ImGui::TableSetupColumn(st.direction == 0 ? "English" : "Indonesia");
        ImGui::TableSetupColumn(st.direction == 0 ? "Indonesia" : "English");
        ImGui::TableSetupColumn("Kategori");
        ImGui::TableSetupColumn("Gimmick");
        ImGui::TableHeadersRow();

        for (size_t i = 0; i < entries.size(); ++i) {
            const CustomHashMap::Entry& e = entries[i];
            if (!f.empty() && lowerCopy(e.displayKey).find(f) == std::string::npos &&
                lowerCopy(e.translation).find(f) == std::string::npos &&
                lowerCopy(e.category).find(f) == std::string::npos) {
                continue;
            }
            ++shown;
            ImGui::TableNextRow();
            ImGui::TableSetColumnIndex(0);
            ImGui::PushID(static_cast<int>(i));
            if (ImGui::Selectable(e.displayKey.c_str(), false, ImGuiSelectableFlags_SpanAllColumns)) {
                outTerm = e.displayKey;
                outEnMode = (st.direction == 0);
                clicked = true;
            }
            ImGui::PopID();
            ImGui::TableSetColumnIndex(1);
            ImGui::TextUnformatted(e.translation.c_str());
            ImGui::TableSetColumnIndex(2);
            ImGui::TextDisabled("%s", e.category.c_str());
            ImGui::TableSetColumnIndex(3);
            if (e.gimmick) {
                ImGui::TextColored(ImVec4(0.98f, 0.80f, 0.22f, 1.0f), "%s", e.gimmick->getName());
            } else {
                ImGui::TextDisabled("-");
            }
        }
        ImGui::EndTable();
    }
    ImGui::TextDisabled("Menampilkan %zu dari %zu istilah (getAllEntries). Klik baris untuk membuka di tab Kamus.",
                        shown, entries.size());
    ImGui::EndChild();
    return clicked;
}

// ---------------------------------------------------------------------------
// TAB: BENCHMARK O(1)
// ---------------------------------------------------------------------------
struct BenchmarkState {
    static constexpr int COUNT = 5;
    size_t sizes[COUNT] = {100, 1000, 10000, 50000, 100000};
    bool enabled[COUNT] = {true, true, true, true, false};
    std::vector<BenchmarkResult> results;
    double lastRunMs = 0.0;
};

inline void drawBenchmarkChart(const std::vector<BenchmarkResult>& results) {
    ImVec2 pos = ImGui::GetCursorScreenPos();
    ImVec2 size(ImGui::GetContentRegionAvail().x, std::max(180.0f, ImGui::GetContentRegionAvail().y - 4.0f));
    ImDrawList* dl = ImGui::GetWindowDrawList();
    dl->AddRectFilled(pos, ImVec2(pos.x + size.x, pos.y + size.y), IM_COL32(12, 18, 28, 255), 8.0f);
    dl->AddRect(pos, ImVec2(pos.x + size.x, pos.y + size.y), IM_COL32(45, 60, 85, 255), 8.0f);

    // Sumbu Y logaritmik (ns per pencarian) agar O(1) dan O(N) terlihat dalam satu grafik
    double maxV = 1.0;
    for (const auto& r : results) maxV = std::max(maxV, std::max(r.hashNsPerSearch, r.linearNsPerSearch));
    double logMax = std::ceil(std::log10(maxV));
    if (logMax < 2.0) logMax = 2.0;
    float left = pos.x + 70.0f, right = pos.x + size.x - 20.0f;
    float top = pos.y + 34.0f, bottom = pos.y + size.y - 34.0f;
    auto yOf = [&](double v) {
        double lv = std::log10(std::max(1.0, v));
        return bottom - static_cast<float>(lv / logMax) * (bottom - top);
    };

    for (int p = 0; p <= static_cast<int>(logMax); ++p) {
        float y = yOf(std::pow(10.0, p));
        dl->AddLine(ImVec2(left, y), ImVec2(right, y), IM_COL32(40, 55, 75, 255));
        char lbl[24];
        if (p < 3) std::snprintf(lbl, sizeof(lbl), "%.0f ns", std::pow(10.0, p));
        else if (p < 6) std::snprintf(lbl, sizeof(lbl), "%.0f us", std::pow(10.0, p - 3));
        else std::snprintf(lbl, sizeof(lbl), "%.0f ms", std::pow(10.0, p - 6));
        dl->AddText(ImVec2(pos.x + 8.0f, y - 8.0f), IM_COL32(150, 165, 185, 255), lbl);
    }

    float groupW = (right - left) / std::max<size_t>(1, results.size());
    float barW = std::min(46.0f, groupW * 0.32f);
    for (size_t i = 0; i < results.size(); ++i) {
        const BenchmarkResult& r = results[i];
        float cx = left + groupW * (static_cast<float>(i) + 0.5f);
        float yh = yOf(r.hashNsPerSearch), yl = yOf(r.linearNsPerSearch);
        dl->AddRectFilled(ImVec2(cx - barW - 3.0f, yh), ImVec2(cx - 3.0f, bottom), IM_COL32(45, 210, 120, 255), 3.0f);
        dl->AddRectFilled(ImVec2(cx + 3.0f, yl), ImVec2(cx + barW + 3.0f, bottom), IM_COL32(235, 70, 80, 255), 3.0f);
        char v[24];
        std::snprintf(v, sizeof(v), "%.0f", r.hashNsPerSearch);
        dl->AddText(ImVec2(cx - barW - 3.0f, yh - 17.0f), IM_COL32(150, 255, 190, 255), v);
        std::snprintf(v, sizeof(v), "%.0f", r.linearNsPerSearch);
        dl->AddText(ImVec2(cx + 3.0f, yl - 17.0f), IM_COL32(255, 160, 160, 255), v);
        char n[24];
        std::snprintf(n, sizeof(n), "N = %zu", r.n);
        ImVec2 ts = ImGui::CalcTextSize(n);
        dl->AddText(ImVec2(cx - ts.x * 0.5f, bottom + 8.0f), IM_COL32(220, 230, 245, 255), n);
    }

    dl->AddRectFilled(ImVec2(left, pos.y + 10.0f), ImVec2(left + 12.0f, pos.y + 22.0f), IM_COL32(45, 210, 120, 255));
    dl->AddText(ImVec2(left + 18.0f, pos.y + 8.0f), IM_COL32(220, 230, 245, 255), "Custom Hash Map: O(1) rata-rata");
    dl->AddRectFilled(ImVec2(left + 260.0f, pos.y + 10.0f), ImVec2(left + 272.0f, pos.y + 22.0f), IM_COL32(235, 70, 80, 255));
    dl->AddText(ImVec2(left + 278.0f, pos.y + 8.0f), IM_COL32(220, 230, 245, 255), "Pencarian linear: O(N)");
    ImGui::Dummy(size);
}

inline void drawBenchmarkPanel(BenchmarkState& st) {
    ImGui::TextColored(ImVec4(0.98f, 0.80f, 0.22f, 1.0f), "BENCHMARK CUSTOM HASH MAP vs PENCARIAN LINEAR");
    ImGui::TextWrapped("Setiap N: masukkan N kata ke Custom Hash Map lalu cari semuanya, kemudian bandingkan dengan "
                       "mencari kata satu per satu dari awal array. Waktu per pencarian Hash Map tetap datar "
                       "(O(1)) sedangkan pencarian linear terus naik (O(N)). Sumbu grafik memakai skala log.");
    ImGui::Spacing();
    ImGui::TextDisabled("Ukuran data:");
    for (int i = 0; i < BenchmarkState::COUNT; ++i) {
        ImGui::SameLine();
        char label[32];
        std::snprintf(label, sizeof(label), "%zu##bn%d", st.sizes[i], i);
        ImGui::Checkbox(label, &st.enabled[i]);
    }
    ImGui::SameLine();
    if (ImGui::Button("  Jalankan Benchmark  ")) {
        auto t0 = std::chrono::high_resolution_clock::now();
        st.results.clear();
        for (int i = 0; i < BenchmarkState::COUNT; ++i) {
            if (st.enabled[i]) st.results.push_back(runHashMapBenchmark(st.sizes[i]));
        }
        auto t1 = std::chrono::high_resolution_clock::now();
        st.lastRunMs = std::chrono::duration<double, std::milli>(t1 - t0).count();
    }

    if (st.results.empty()) {
        ImGui::Spacing();
        ImGui::TextWrapped("Belum ada hasil. Pilih ukuran data lalu klik \"Jalankan Benchmark\" "
                           "(beberapa ratus milidetik; centang 100000 membuat sedikit lebih lama).");
        return;
    }

    ImGui::Spacing();
    if (ImGui::BeginTable("BenchTable", 8, ImGuiTableFlags_Borders | ImGuiTableFlags_RowBg)) {
        const char* heads[8] = {"N data", "Kapasitas", "Alpha", "Rehash", "Max chain",
                                "Insert total", "Hash ns/cari", "Linear ns/cari"};
        for (const char* h : heads) ImGui::TableSetupColumn(h);
        ImGui::TableHeadersRow();
        for (const BenchmarkResult& r : st.results) {
            ImGui::TableNextRow();
            ImGui::TableSetColumnIndex(0); ImGui::Text("%zu", r.n);
            ImGui::TableSetColumnIndex(1); ImGui::Text("%zu", r.capacity);
            ImGui::TableSetColumnIndex(2); ImGui::Text("%.3f", r.loadFactor);
            ImGui::TableSetColumnIndex(3); ImGui::Text("%zu", r.rehashCount);
            ImGui::TableSetColumnIndex(4); ImGui::Text("%zu", r.maxChain);
            ImGui::TableSetColumnIndex(5); ImGui::Text("%lld us", r.insertUs);
            ImGui::TableSetColumnIndex(6); ImGui::TextColored(ImVec4(0.3f, 1.0f, 0.55f, 1.0f), "%.0f", r.hashNsPerSearch);
            ImGui::TableSetColumnIndex(7); ImGui::TextColored(ImVec4(1.0f, 0.45f, 0.45f, 1.0f), "%.0f", r.linearNsPerSearch);
        }
        ImGui::EndTable();
    }
    bool ok = true;
    for (const auto& r : st.results) ok = ok && r.allFound;
    ImGui::TextColored(ok ? ImVec4(0.3f, 1.0f, 0.55f, 1.0f) : ImVec4(1.0f, 0.4f, 0.4f, 1.0f),
                       ok ? "Semua key ditemukan kembali setelah rehash." : "PERINGATAN: ada key yang tidak ditemukan!");
    ImGui::SameLine();
    ImGui::TextDisabled("  (total %.0f ms)", st.lastRunMs);
    ImGui::Spacing();
    drawBenchmarkChart(st.results);
}

} // namespace gui
