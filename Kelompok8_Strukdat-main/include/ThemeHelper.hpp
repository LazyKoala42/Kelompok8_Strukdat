#pragma once

#include "../libs/imgui/imgui.h"

/**
 * ============================================================================
 * THEME HELPER: CONTOH PRESET WARNA & STYLING SESUAI TEMA KELOMPOK
 * ============================================================================
 * Mahasiswa WAJIB memodifikasi tampilan UI agar sesuai dengan identitas tema.
 * Jangan biarkan aplikasi menggunakan tema abu-abu default!
 */
class ThemeHelper {
public:
    // Tema 1: The Programmer's Nightmare (Hacker Green / Matrix Terminal)
    static void applyProgrammerTheme() {
        ImGuiStyle& style = ImGui::GetStyle();
        style.WindowRounding = 0.0f; // Sudut lancip kaku ala terminal
        style.FrameRounding = 0.0f;
        style.FrameBorderSize = 1.0f;

        ImVec4* colors = style.Colors;
        colors[ImGuiCol_WindowBg]       = ImVec4(0.02f, 0.04f, 0.02f, 1.00f); // Hitam pekat
        colors[ImGuiCol_Text]           = ImVec4(0.00f, 1.00f, 0.20f, 1.00f); // Hijau fosfor
        colors[ImGuiCol_Border]         = ImVec4(0.00f, 0.80f, 0.20f, 0.80f);
        colors[ImGuiCol_FrameBg]        = ImVec4(0.05f, 0.10f, 0.05f, 1.00f);
        colors[ImGuiCol_Button]         = ImVec4(0.00f, 0.40f, 0.10f, 1.00f);
        colors[ImGuiCol_ButtonHovered]  = ImVec4(0.00f, 0.70f, 0.20f, 1.00f);
        colors[ImGuiCol_ButtonActive]   = ImVec4(0.00f, 1.00f, 0.30f, 1.00f);
        colors[ImGuiCol_CheckMark]      = ImVec4(0.00f, 1.00f, 0.20f, 1.00f);
    }

    // Tema 2: Gamers Assemble (Cyberpunk Neon / Retro Arcade)
    static void applyGamerTheme() {
        ImGuiStyle& style = ImGui::GetStyle();
        style.WindowRounding = 4.0f;
        style.FrameRounding = 3.0f;

        ImVec4* colors = style.Colors;
        colors[ImGuiCol_WindowBg]       = ImVec4(0.08f, 0.04f, 0.15f, 1.00f); // Ungu gelap
        colors[ImGuiCol_Text]           = ImVec4(0.00f, 0.95f, 1.00f, 1.00f); // Cyan neon
        colors[ImGuiCol_Border]         = ImVec4(1.00f, 0.00f, 0.50f, 0.80f); // Hot pink border
        colors[ImGuiCol_FrameBg]        = ImVec4(0.15f, 0.08f, 0.25f, 1.00f);
        colors[ImGuiCol_Button]         = ImVec4(0.80f, 0.00f, 0.45f, 1.00f);
        colors[ImGuiCol_ButtonHovered]  = ImVec4(1.00f, 0.10f, 0.60f, 1.00f);
        colors[ImGuiCol_ButtonActive]   = ImVec4(0.00f, 0.95f, 1.00f, 1.00f);
        colors[ImGuiCol_CheckMark]      = ImVec4(1.00f, 0.90f, 0.00f, 1.00f); // Kuning neon
    }

    // Tema 3: Jaksel Overthinking (Soft Pastel Aesthetic)
    static void applyJakselTheme() {
        ImGuiStyle& style = ImGui::GetStyle();
        style.WindowRounding = 12.0f; // Sangat melengkung / Modern Pill
        style.FrameRounding = 8.0f;

        ImVec4* colors = style.Colors;
        colors[ImGuiCol_WindowBg]       = ImVec4(0.96f, 0.94f, 0.92f, 1.00f); // Cream hangat
        colors[ImGuiCol_Text]           = ImVec4(0.20f, 0.18f, 0.18f, 1.00f); // Dark Charcoal
        colors[ImGuiCol_Border]         = ImVec4(0.85f, 0.75f, 0.70f, 0.80f);
        colors[ImGuiCol_FrameBg]        = ImVec4(1.00f, 1.00f, 1.00f, 1.00f);
        colors[ImGuiCol_Button]         = ImVec4(0.82f, 0.65f, 0.60f, 1.00f); // Muted Rose
        colors[ImGuiCol_ButtonHovered]  = ImVec4(0.90f, 0.72f, 0.68f, 1.00f);
        colors[ImGuiCol_ButtonActive]   = ImVec4(0.75f, 0.58f, 0.52f, 1.00f);
        colors[ImGuiCol_CheckMark]      = ImVec4(0.60f, 0.40f, 0.35f, 1.00f);
    }

    // Tema 8: To The Moon (Crypto / Finance Candlestick - Enhanced Trading Terminal)
    static void applyCryptoTheme() {
        ImGuiStyle& style = ImGui::GetStyle();
        style.WindowRounding    = 6.0f;
        style.ChildRounding     = 8.0f;
        style.FrameRounding     = 6.0f;
        style.PopupRounding     = 6.0f;
        style.ScrollbarRounding = 6.0f;
        style.GrabRounding      = 6.0f;
        style.TabRounding       = 6.0f;

        style.WindowBorderSize  = 1.0f;
        style.ChildBorderSize   = 1.0f;
        style.FrameBorderSize   = 1.0f;
        style.WindowPadding     = ImVec2(14.0f, 12.0f);
        style.FramePadding      = ImVec2(10.0f, 7.0f);
        style.ItemSpacing       = ImVec2(10.0f, 8.0f);
        style.IndentSpacing     = 18.0f;
        style.ScrollbarSize     = 13.0f;

        ImVec4* colors = style.Colors;
        colors[ImGuiCol_WindowBg]             = ImVec4(0.055f, 0.070f, 0.100f, 1.00f); // Obsidian Dark
        colors[ImGuiCol_ChildBg]              = ImVec4(0.080f, 0.102f, 0.145f, 1.00f); // Card Dark
        colors[ImGuiCol_PopupBg]              = ImVec4(0.075f, 0.095f, 0.135f, 0.98f);
        colors[ImGuiCol_Text]                 = ImVec4(0.930f, 0.945f, 0.970f, 1.00f);
        colors[ImGuiCol_TextDisabled]         = ImVec4(0.520f, 0.575f, 0.665f, 1.00f);
        colors[ImGuiCol_Border]               = ImVec4(0.180f, 0.230f, 0.310f, 1.00f);
        colors[ImGuiCol_Separator]            = ImVec4(0.180f, 0.230f, 0.310f, 0.85f);

        colors[ImGuiCol_FrameBg]              = ImVec4(0.105f, 0.135f, 0.190f, 1.00f);
        colors[ImGuiCol_FrameBgHovered]       = ImVec4(0.140f, 0.180f, 0.250f, 1.00f);
        colors[ImGuiCol_FrameBgActive]        = ImVec4(0.160f, 0.210f, 0.290f, 1.00f);

        colors[ImGuiCol_TitleBg]              = ImVec4(0.045f, 0.058f, 0.082f, 1.00f);
        colors[ImGuiCol_TitleBgActive]        = ImVec4(0.065f, 0.085f, 0.120f, 1.00f);
        colors[ImGuiCol_ScrollbarBg]          = ImVec4(0.050f, 0.065f, 0.090f, 1.00f);
        colors[ImGuiCol_ScrollbarGrab]        = ImVec4(0.220f, 0.280f, 0.370f, 1.00f);
        colors[ImGuiCol_ScrollbarGrabHovered] = ImVec4(0.300f, 0.380f, 0.500f, 1.00f);
        colors[ImGuiCol_ScrollbarGrabActive]  = ImVec4(0.940f, 0.720f, 0.160f, 1.00f);

        // Bull Green & Binance Gold Accents
        colors[ImGuiCol_Button]               = ImVec4(0.070f, 0.540f, 0.350f, 1.00f);
        colors[ImGuiCol_ButtonHovered]        = ImVec4(0.100f, 0.680f, 0.440f, 1.00f);
        colors[ImGuiCol_ButtonActive]         = ImVec4(0.940f, 0.720f, 0.160f, 1.00f);
        colors[ImGuiCol_CheckMark]            = ImVec4(0.120f, 0.850f, 0.500f, 1.00f);

        colors[ImGuiCol_Header]               = ImVec4(0.130f, 0.175f, 0.250f, 1.00f);
        colors[ImGuiCol_HeaderHovered]        = ImVec4(0.175f, 0.235f, 0.335f, 1.00f);
        colors[ImGuiCol_HeaderActive]         = ImVec4(0.080f, 0.520f, 0.340f, 1.00f);

        colors[ImGuiCol_Tab]                  = ImVec4(0.085f, 0.110f, 0.160f, 1.00f);
        colors[ImGuiCol_TabHovered]           = ImVec4(0.160f, 0.220f, 0.310f, 1.00f);
        colors[ImGuiCol_TabSelected]          = ImVec4(0.090f, 0.480f, 0.320f, 1.00f);
        colors[ImGuiCol_TabSelectedOverline]  = ImVec4(0.940f, 0.720f, 0.160f, 1.00f);
        colors[ImGuiCol_TabDimmed]            = ImVec4(0.070f, 0.090f, 0.130f, 1.00f);
        colors[ImGuiCol_TabDimmedSelected]    = ImVec4(0.085f, 0.340f, 0.230f, 1.00f);

        colors[ImGuiCol_TableHeaderBg]        = ImVec4(0.110f, 0.145f, 0.210f, 1.00f);
        colors[ImGuiCol_TableBorderStrong]    = ImVec4(0.200f, 0.260f, 0.350f, 1.00f);
        colors[ImGuiCol_TableBorderLight]     = ImVec4(0.140f, 0.180f, 0.250f, 0.80f);
        colors[ImGuiCol_TableRowBg]           = ImVec4(0.070f, 0.090f, 0.130f, 0.65f);
        colors[ImGuiCol_TableRowBgAlt]        = ImVec4(0.095f, 0.120f, 0.170f, 0.65f);

        colors[ImGuiCol_PlotHistogram]        = ImVec4(0.100f, 0.780f, 0.460f, 1.00f);
    }
};
