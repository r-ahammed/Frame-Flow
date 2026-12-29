#include "Audio/AudioEngine.hpp"

#include <cmath>
#include <cstdint>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <vector>

namespace {

int gFailures = 0;

void Expect(bool condition, const char* expr) {
    if (!condition) {
        std::cerr << "[FAIL] " << expr << '\n';
        ++gFailures;
    }
}

void WriteTestWav(const std::filesystem::path& path, int sampleRate, size_t sampleCount) {
    std::ofstream out(path, std::ios::binary);
    const uint32_t dataBytes = static_cast<uint32_t>(sampleCount * sizeof(int16_t));
    const uint32_t riffSize = 36 + dataBytes;
    const uint32_t fmtSize = 16;
    const uint16_t pcmFmt = 1;
    const uint16_t channels = 1;
    const uint32_t sr = static_cast<uint32_t>(sampleRate);
    const uint32_t byteRate = sr * channels * 2;
    const uint16_t blockAlign = channels * 2;
    const uint16_t bits = 16;

    out.write("RIFF", 4);
    out.write(reinterpret_cast<const char*>(&riffSize), 4);
    out.write("WAVE", 4);
    out.write("fmt ", 4);
    out.write(reinterpret_cast<const char*>(&fmtSize), 4);
    out.write(reinterpret_cast<const char*>(&pcmFmt), 2);
    out.write(reinterpret_cast<const char*>(&channels), 2);
    out.write(reinterpret_cast<const char*>(&sr), 4);
    out.write(reinterpret_cast<const char*>(&byteRate), 4);
    out.write(reinterpret_cast<const char*>(&blockAlign), 2);
    out.write(reinterpret_cast<const char*>(&bits), 2);
    out.write("data", 4);
    out.write(reinterpret_cast<const char*>(&dataBytes), 4);

    for (size_t i = 0; i < sampleCount; ++i) {
        const float s = std::sin(2.0f * 3.14159265f * 440.0f * static_cast<float>(i) / static_cast<float>(sampleRate));
        const int16_t sample = static_cast<int16_t>(s * 8000.0f);
        out.write(reinterpret_cast<const char*>(&sample), 2);
    }
}

}  // namespace

int main() {
    using namespace frameflow::audio;

    AudioEngine engine;
    if (!engine.Initialize()) {
        std::cout << "[AudioTests] Skipped OpenAL device checks (no audio output device).\n";
        return 0;
    }

    const std::filesystem::path tempWav =
        std::filesystem::temp_directory_path() / "frameflow_audio_test.wav";
    WriteTestWav(tempWav, 44100, 4410);

    AudioBuffer buffer;
    Expect(buffer.LoadWavFile(tempWav.string()), "AudioBuffer::LoadWavFile loads 16-bit PCM WAV");
    Expect(buffer.IsValid(), "AudioBuffer is valid");

    std::error_code ec;
    std::filesystem::remove(tempWav, ec);

    AudioSource source;
    Expect(source.Create(), "AudioSource::Create succeeds");
    source.SetGain(0.0f);  // Silent test
    source.Play(buffer, false, 0.0f);
    source.Stop();

    source.Shutdown();
    buffer.Shutdown();
    engine.Shutdown();

    if (gFailures > 0) {
        std::cerr << "[AudioTests] " << gFailures << " assertion(s) failed.\n";
        return 1;
    }

    std::cout << "[AudioTests] All OpenAL Soft audio assertions passed.\n";
    return 0;
}
