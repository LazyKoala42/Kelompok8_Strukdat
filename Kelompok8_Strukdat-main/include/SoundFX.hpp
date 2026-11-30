#pragma once

#include <SDL.h>
#include <cmath>
#include <cstdint>
#include <vector>

/**
 * ============================================================================
 * SOUND FX SYNTHESIZER (PURE SDL2 AUDIO)
 * ============================================================================
 * Menghasilkan efek suara retro langsung via SDL_QueueAudio tanpa file .wav
 * eksternal, sehingga aman dijalankan di mana saja (dengan toggle Sound di UI).
 * Jika perangkat audio tidak tersedia, semua fungsi play*() aman (tidak crash).
 */
class SoundFX {
private:
    SDL_AudioDeviceID deviceId = 0;
    bool enabled = true;
    static constexpr int SAMPLE_RATE = 44100;
    static constexpr double PI = 3.14159265358979323846;

    void queueTone(double startFreq, double endFreq, double durationSec, double volume, bool squareWave = false) {
        if (!enabled || deviceId == 0) return;
        int totalSamples = static_cast<int>(SAMPLE_RATE * durationSec);
        if (totalSamples <= 0) return;
        std::vector<int16_t> buffer(static_cast<size_t>(totalSamples));
        double phase = 0.0;

        for (int i = 0; i < totalSamples; ++i) {
            double t = static_cast<double>(i) / totalSamples;
            double freq = startFreq + (endFreq - startFreq) * t;
            double env = (1.0 - t);            // Decay envelope agar tidak klik
            if (t < 0.02) env *= t / 0.02;     // Attack singkat
            phase += 2.0 * PI * freq / SAMPLE_RATE;

            double wave = std::sin(phase);
            if (squareWave) {
                wave = (wave >= 0.0) ? 0.7 : -0.7;
            }
            buffer[static_cast<size_t>(i)] = static_cast<int16_t>(wave * env * volume * 32767.0);
        }

        SDL_QueueAudio(deviceId, buffer.data(), static_cast<Uint32>(buffer.size() * sizeof(int16_t)));
    }

    void queueSilence(double durationSec) {
        if (!enabled || deviceId == 0) return;
        std::vector<int16_t> buffer(static_cast<size_t>(SAMPLE_RATE * durationSec), 0);
        SDL_QueueAudio(deviceId, buffer.data(), static_cast<Uint32>(buffer.size() * sizeof(int16_t)));
    }

    bool ready() {
        if (deviceId == 0 || !enabled) return false;
        SDL_ClearQueuedAudio(deviceId);   // Potong suara sebelumnya
        return true;
    }

public:
    bool init() {
        if (SDL_InitSubSystem(SDL_INIT_AUDIO) != 0) {
            deviceId = 0;
            return false;
        }
        SDL_AudioSpec desired{};
        desired.freq = SAMPLE_RATE;
        desired.format = AUDIO_S16SYS;
        desired.channels = 1;
        desired.samples = 1024;
        deviceId = SDL_OpenAudioDevice(nullptr, 0, &desired, nullptr, 0);
        if (deviceId != 0) {
            SDL_PauseAudioDevice(deviceId, 0);
            return true;
        }
        return false;
    }

    void shutdown() {
        if (deviceId != 0) {
            SDL_CloseAudioDevice(deviceId);
            deviceId = 0;
        }
    }

    void setEnabled(bool state) { enabled = state; }
    bool isEnabled() const { return enabled; }
    bool isAvailable() const { return deviceId != 0; }

    // Roket: hitung mundur 3 beep lalu suara meluncur naik
    void playRocketLaunch() {
        if (!ready()) return;
        for (int i = 0; i < 3; ++i) {
            queueTone(660.0, 660.0, 0.12, 0.18, true);
            queueSilence(0.38);
        }
        queueTone(150.0, 1100.0, 0.70, 0.22);
    }

    // Koin masuk dompet: arpeggio "pling" naik
    void playCoinDrop() {
        if (!ready()) return;
        queueTone(988.0, 988.0, 0.06, 0.22);    // B5
        queueTone(1319.0, 1319.0, 0.06, 0.22);  // E6
        queueTone(1976.0, 1976.0, 0.22, 0.20);  // B6
    }

    void playCrashAlert() {
        if (!ready()) return;
        queueTone(620.0, 190.0, 0.30, 0.24, true);
        queueTone(300.0, 90.0, 0.40, 0.20, true);
    }

    void playPanicBeep() {
        if (!ready()) return;
        for (int i = 0; i < 3; ++i) {
            queueTone(880.0, 880.0, 0.10, 0.20, true);
            queueTone(660.0, 660.0, 0.12, 0.20, true);
        }
    }

    void playSonarPing() {
        if (!ready()) return;
        queueTone(1046.5, 1020.0, 0.32, 0.22);
        queueSilence(0.25);
        queueTone(1046.5, 1020.0, 0.20, 0.10);
    }

    // Sirene polisi naik-turun untuk peringatan penipuan
    void playSiren() {
        if (!ready()) return;
        for (int i = 0; i < 3; ++i) {
            queueTone(650.0, 1250.0, 0.35, 0.20);
            queueTone(1250.0, 650.0, 0.35, 0.20);
        }
    }

    void playClick() {
        if (!ready()) return;
        queueTone(1500.0, 1200.0, 0.04, 0.15, true);
    }

    void playSuccess() {
        if (!ready()) return;
        queueTone(523.3, 523.3, 0.10, 0.20);   // C5
        queueTone(659.3, 659.3, 0.10, 0.20);   // E5
        queueTone(784.0, 784.0, 0.10, 0.20);   // G5
        queueTone(1046.5, 1046.5, 0.35, 0.22); // C6
    }

    void playFail() {
        if (!ready()) return;
        queueTone(392.0, 392.0, 0.18, 0.22, true);
        queueTone(370.0, 370.0, 0.18, 0.22, true);
        queueTone(349.2, 200.0, 0.55, 0.22, true);
    }

    // Efek "boing" lucu untuk gimmick meme
    void playBoing() {
        if (!ready()) return;
        queueTone(220.0, 880.0, 0.12, 0.22);
        queueTone(880.0, 330.0, 0.25, 0.20);
    }
};
