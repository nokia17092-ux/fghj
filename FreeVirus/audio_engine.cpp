#include "audio_engine.h"
#include <windows.h>
#include <cmath>

const int SAMPLE_RATE = 44100;
const int BITS = 16;
const int CHANNELS = 1;
const int BUFFER_SAMPLES = 2048;

void StartAudioEngine() {
    WAVEFORMATEX wfx = {};
    wfx.wFormatTag = WAVE_FORMAT_PCM;
    wfx.nChannels = CHANNELS;
    wfx.nSamplesPerSec = SAMPLE_RATE;
    wfx.wBitsPerSample = BITS;
    wfx.nBlockAlign = CHANNELS * BITS / 8;
    wfx.nAvgBytesPerSec = SAMPLE_RATE * wfx.nBlockAlign;

    HWAVEOUT hWave;
    waveOutOpen(&hWave, WAVE_MAPPER, &wfx, 0, 0, CALLBACK_NULL);

    short* buffer = new short[BUFFER_SAMPLES];
    double phase = 0.0;
    int tick = 0;

    while (true) {
        for (int i = 0; i < BUFFER_SAMPLES; i++) {
            double t = phase / SAMPLE_RATE;
            double baseTone = 0.3 * sin(2.0 * 3.141592653589793 * 220.0 * t);
            double pulse = 0.1 * sin(2.0 * 3.141592653589793 * (440.0 + 80.0 * sin(t * 5.0)) * t);
            double noise = ((rand() % 2000) - 1000) / 1000.0 * 0.05;
            double result = baseTone + pulse + noise;
            if (result > 0.95) result = 0.95;
            if (result < -0.95) result = -0.95;
            buffer[i] = static_cast<short>(result * 32767);
            phase += 1.0;
        }

        WAVEHDR header = {};
        header.lpData = reinterpret_cast<LPSTR>(buffer);
        header.dwBufferLength = BUFFER_SAMPLES * sizeof(short);
        waveOutPrepareHeader(hWave, &header, sizeof(header));
        waveOutWrite(hWave, &header, sizeof(header));
        while (!(header.dwFlags & WHDR_DONE)) {
            Sleep(5);
        }
        waveOutUnprepareHeader(hWave, &header, sizeof(header));
        tick++;
        if (tick % 50 == 0) {
            for (int i = 0; i < BUFFER_SAMPLES; i += 100) {
                buffer[i] = static_cast<short>(std::sin(2.0 * 3.141592653589793 * 80.0 * i / SAMPLE_RATE) * 16000);
            }
        }
    }

    delete[] buffer;
}
