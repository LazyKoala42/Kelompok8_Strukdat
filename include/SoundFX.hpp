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
 * eksternal, sehingga aman dijalankan di mana saja (dengan tombol Mute di UI).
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
        std::vector<int16_t> buffer(static_cast<size_t>(totalSamples));
        double phase = 0.0;

        for (int i = 0; i < totalSamples; ++i) {
            double t = static_cast<double>(i) / totalSamples;
            double freq = startFreq + (endFreq - startFreq) * t;
            double env = (1.0 - t); // Decay envelope agar tidak klik
            phase += 2.0 * PI * freq / SAMPLE_RATE;

            double wave = std::sin(phase);
            if (squareWave) {
                wave = (wave >= 0.0) ? 0.7 : -0.7;
            }
            buffer[static_cast<size_t>(i)] = static_cast<int16_t>(wave * env * volume * 32767.0);
        }

        SDL_QueueAudio(deviceId, buffer.data(), static_cast<Uint32>(buffer.size() * sizeof(int16_t)));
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

    void playCashRegister() {
        if (deviceId == 0 || !enabled) return;
        SDL_ClearQueuedAudio(deviceId);
        queueTone(1318.5, 1318.5, 0.08, 0.25); // E6
        queueTone(2093.0, 2637.0, 0.24, 0.28); // C7 -> E7
    }

    void playRocketLaunch() {
        if (deviceId == 0 || !enabled) return;
        SDL_ClearQueuedAudio(deviceId);
        queueTone(180.0, 960.0, 0.35, 0.22);
    }

    void playCrashAlert() {
        if (deviceId == 0 || !enabled) return;
        SDL_ClearQueuedAudio(deviceId);
        queueTone(620.0, 190.0, 0.30, 0.24, true);
    }

    void playMarginBeep() {
        if (deviceId == 0 || !enabled) return;
        SDL_ClearQueuedAudio(deviceId);
        queueTone(880.0, 880.0, 0.10, 0.22, true);
        queueTone(660.0, 660.0, 0.14, 0.22, true);
    }

    void playSonarPing() {
        if (deviceId == 0 || !enabled) return;
        SDL_ClearQueuedAudio(deviceId);
        queueTone(1046.5, 1020.0, 0.32, 0.22);
    }
};
