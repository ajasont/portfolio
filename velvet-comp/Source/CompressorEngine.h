// Velvet Comp — core compressor DSP.
// Plain C++17, no JUCE dependency, so it can be unit-tested anywhere.

#pragma once

#include <algorithm>
#include <cmath>

namespace velvet
{

struct CompressorParams
{
    float thresholdDb = -18.0f;  // level above which compression starts
    float ratio       = 4.0f;    // input:output ratio above the knee
    float attackMs    = 10.0f;
    float releaseMs   = 120.0f;
    float kneeDb      = 6.0f;    // total soft-knee width
    float makeupDb    = 0.0f;    // gain applied to the wet signal
    float mix         = 1.0f;    // 0 = dry, 1 = fully compressed
};

class CompressorEngine
{
public:
    void prepare (double sampleRate)
    {
        fs = sampleRate > 0.0 ? sampleRate : 44100.0;
        grSmoothedDb = 0.0f;
        updateCoefficients();
    }

    void setParams (const CompressorParams& p)
    {
        params = p;
        updateCoefficients();
    }

    // Stereo-linked processing; pass right == nullptr for mono.
    void process (float* left, float* right, int numSamples)
    {
        const float makeupLin = dbToLin (params.makeupDb);
        const float mix       = params.mix;

        for (int i = 0; i < numSamples; ++i)
        {
            const float l = left[i];
            const float r = right != nullptr ? right[i] : l;

            const float detector = std::max (std::abs (l), std::abs (r));
            const float targetGrDb = computeGainDb (linToDb (detector));

            // Smooth in the log domain: fast when reduction increases (attack),
            // slow when it relaxes (release).
            const float alpha = targetGrDb < grSmoothedDb ? attackAlpha : releaseAlpha;
            grSmoothedDb = alpha * grSmoothedDb + (1.0f - alpha) * targetGrDb;

            const float wetGain = dbToLin (grSmoothedDb) * makeupLin;
            const float gain    = mix * wetGain + (1.0f - mix);

            left[i] = l * gain;
            if (right != nullptr)
                right[i] = r * gain;
        }
    }

    // Current reduction as a positive dB amount, for metering.
    float getGainReductionDb() const { return -grSmoothedDb; }

    static float dbToLin (float db)   { return std::pow (10.0f, db * 0.05f); }
    static float linToDb (float lin)  { return 20.0f * std::log10 (std::max (lin, 1.0e-6f)); }

private:
    // Soft-knee gain computer: returns the gain change in dB (always <= 0).
    float computeGainDb (float levelDb) const
    {
        const float over = levelDb - params.thresholdDb;
        const float knee = params.kneeDb;
        const float slope = 1.0f / params.ratio - 1.0f;

        if (2.0f * over <= -knee)
            return 0.0f;

        if (2.0f * over >= knee)
            return slope * over;

        const float t = over + knee * 0.5f;
        return slope * t * t / (2.0f * knee);
    }

    void updateCoefficients()
    {
        attackAlpha  = timeToAlpha (params.attackMs);
        releaseAlpha = timeToAlpha (params.releaseMs);
    }

    float timeToAlpha (float ms) const
    {
        const float seconds = std::max (ms, 0.01f) * 0.001f;
        return std::exp (-1.0f / (seconds * static_cast<float> (fs)));
    }

    CompressorParams params;
    double fs = 44100.0;
    float grSmoothedDb = 0.0f;
    float attackAlpha = 0.0f, releaseAlpha = 0.0f;
};

} // namespace velvet
