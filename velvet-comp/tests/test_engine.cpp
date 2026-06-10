// Unit tests for the JUCE-free compressor engine.
// Build:  g++ -std=c++17 -O2 -ISource tests/test_engine.cpp -o velvet_tests && ./velvet_tests

#include "../Source/CompressorEngine.h"

#include <cstdio>
#include <cmath>
#include <vector>

static int failures = 0;

#define CHECK_NEAR(actual, expected, tolerance, label)                                   \
    do {                                                                                 \
        const float a = (actual), e = (expected), t = (tolerance);                       \
        if (std::abs (a - e) > t) {                                                      \
            std::printf ("FAIL  %s: got %.4f, expected %.4f (+/- %.4f)\n", label, a, e, t); \
            ++failures;                                                                  \
        } else {                                                                         \
            std::printf ("ok    %s (%.4f)\n", label, a);                                 \
        }                                                                                \
    } while (0)

namespace
{
constexpr double sampleRate = 48000.0;
constexpr int oneSecond = (int) sampleRate;

// Run a constant-amplitude stereo signal through the engine and return final GR.
float settleGainReduction (velvet::CompressorEngine& engine, float amplitude)
{
    std::vector<float> left ((size_t) oneSecond, amplitude);
    std::vector<float> right ((size_t) oneSecond, amplitude);
    engine.process (left.data(), right.data(), oneSecond);
    return engine.getGainReductionDb();
}
} // namespace

int main()
{
    using velvet::CompressorEngine;
    using velvet::CompressorParams;

    // 1. Signal below threshold passes through untouched.
    {
        CompressorEngine engine;
        engine.prepare (sampleRate);
        CompressorParams p;
        p.thresholdDb = -18.0f;
        p.kneeDb = 0.0f;
        engine.setParams (p);

        std::vector<float> left ((size_t) oneSecond, 0.01f);  // -40 dBFS
        std::vector<float> right ((size_t) oneSecond, 0.01f);
        engine.process (left.data(), right.data(), oneSecond);

        CHECK_NEAR (left.back(), 0.01f, 1.0e-5f, "below threshold: signal unchanged");
        CHECK_NEAR (engine.getGainReductionDb(), 0.0f, 0.01f, "below threshold: zero GR");
    }

    // 2. Hard-knee maths: 0 dBFS input, threshold -20, ratio 4:1
    //    => over = 20 dB, output = -15 dB, reduction = 15 dB.
    {
        CompressorEngine engine;
        engine.prepare (sampleRate);
        CompressorParams p;
        p.thresholdDb = -20.0f;
        p.ratio = 4.0f;
        p.kneeDb = 0.0f;
        p.attackMs = 1.0f;
        p.releaseMs = 50.0f;
        engine.setParams (p);

        const float gr = settleGainReduction (engine, 1.0f);
        CHECK_NEAR (gr, 15.0f, 0.1f, "hard knee: 15 dB reduction at steady state");

        std::vector<float> left (512, 1.0f);
        engine.process (left.data(), nullptr, 512);  // also exercises the mono path
        CHECK_NEAR (left.back(), CompressorEngine::dbToLin (-15.0f), 0.005f,
                    "hard knee: output level is -15 dBFS");
    }

    // 3. Makeup gain is applied to the wet signal.
    {
        CompressorEngine engine;
        engine.prepare (sampleRate);
        CompressorParams p;
        p.thresholdDb = -20.0f;
        p.ratio = 4.0f;
        p.kneeDb = 0.0f;
        p.attackMs = 1.0f;
        p.makeupDb = 6.0f;
        engine.setParams (p);

        settleGainReduction (engine, 1.0f);
        std::vector<float> left (512, 1.0f);
        std::vector<float> right (512, 1.0f);
        engine.process (left.data(), right.data(), 512);
        CHECK_NEAR (left.back(), CompressorEngine::dbToLin (-9.0f), 0.005f,
                    "makeup: -15 dB GR + 6 dB makeup = -9 dBFS out");
    }

    // 4. Mix = 0 is a true bypass even when compressing hard.
    {
        CompressorEngine engine;
        engine.prepare (sampleRate);
        CompressorParams p;
        p.thresholdDb = -40.0f;
        p.ratio = 20.0f;
        p.mix = 0.0f;
        engine.setParams (p);

        std::vector<float> left (4096, 0.9f);
        std::vector<float> right (4096, 0.9f);
        engine.process (left.data(), right.data(), 4096);
        CHECK_NEAR (left.back(), 0.9f, 1.0e-5f, "mix 0%: dry passthrough");
    }

    // 5. Soft knee at the threshold reduces gain by half the hard-knee corner amount's curve:
    //    at level == threshold with knee width k, reduction = slope * (k/2)^2 / (2k) = -slope*k/8.
    {
        CompressorEngine engine;
        engine.prepare (sampleRate);
        CompressorParams p;
        p.thresholdDb = -20.0f;   // 0.1 linear amplitude
        p.ratio = 4.0f;
        p.kneeDb = 12.0f;
        p.attackMs = 1.0f;
        engine.setParams (p);

        const float gr = settleGainReduction (engine, 0.1f);
        const float expected = (1.0f - 1.0f / 4.0f) * 12.0f / 8.0f;  // 1.125 dB
        CHECK_NEAR (gr, expected, 0.05f, "soft knee: gentle reduction at threshold");
    }

    // 6. Release: after the loud passage ends, GR relaxes back toward zero.
    {
        CompressorEngine engine;
        engine.prepare (sampleRate);
        CompressorParams p;
        p.thresholdDb = -20.0f;
        p.ratio = 4.0f;
        p.kneeDb = 0.0f;
        p.attackMs = 1.0f;
        p.releaseMs = 50.0f;
        engine.setParams (p);

        settleGainReduction (engine, 1.0f);
        std::vector<float> quietL ((size_t) oneSecond, 0.001f);
        std::vector<float> quietR ((size_t) oneSecond, 0.001f);
        engine.process (quietL.data(), quietR.data(), oneSecond);
        CHECK_NEAR (engine.getGainReductionDb(), 0.0f, 0.05f, "release: GR returns to zero");
    }

    if (failures == 0)
        std::printf ("\nAll tests passed.\n");
    else
        std::printf ("\n%d test(s) FAILED.\n", failures);

    return failures == 0 ? 0 : 1;
}
