#pragma once
/**
 * @file Config.h
 * @brief Fixed *architecture* of the drummer network: layer sizes and the
 *        time base. Everything that is a learned-or-written number lives in
 *        Weights (and in the editable weights file) instead.
 *
 * Everything is sized in *time*, not samples: the frame rate is 100 Hz at any
 * host sample rate, so the recurrent layers (autocorrelation, phase-locked
 * loop, leaky integrators) see identical timing at 44.1 kHz and 96 kHz. Only
 * the front-end tables depend on the sample rate, and those are regenerated
 * from the weights spec whenever the host rate changes.
 */

#include <cstdint>

namespace drumalong {

// ---------------------------------------------------------------------------
// Time base
// ---------------------------------------------------------------------------

/// Analysis frames per second. 100 Hz = one frame every 10 ms.
constexpr int kFrameRate = 100;

// ---------------------------------------------------------------------------
// Spectral front-end sizes
// ---------------------------------------------------------------------------

/// Number of mel bands in the onset front end.
constexpr int kMelBands = 40;

/// Pitch classes in the chord channel (C, C#, D ... B).
constexpr int kChromaClasses = 12;

/// Frames of chroma history kept for the chord-change unit (0.64 s).
constexpr int kChromaHist = 64;

// ---------------------------------------------------------------------------
// Tempo bank
// ---------------------------------------------------------------------------

/// Beat periods (in frames) covered by the tempo readout.
/// 29 frames = 206.9 BPM, 120 frames = 50 BPM.
constexpr int kMinPeriodFrames = 29;
constexpr int kMaxPeriodFrames = 120;
constexpr int kNumPeriods = kMaxPeriodFrames - kMinPeriodFrames + 1;

/// Longest lag of the chord-change autocorrelation: 8 beats at the slowest
/// tempo, so two-bar chord cycles are visible to the tempo vote.
constexpr int kMaxHarmLag = 8 * kMaxPeriodFrames;

// ---------------------------------------------------------------------------
// Rhythm structure
// ---------------------------------------------------------------------------

/// Legacy 4/4 weight-table dimensions (kept for file compatibility).
constexpr int kBeatsPerBar   = 4;
constexpr int kStepsPerBeat  = 4;     ///< Sixteenth-note grid.
constexpr int kStepsPerBar   = kBeatsPerBar * kStepsPerBeat;
constexpr int kBarsPerPhrase = 8;     ///< Fills land at the end of an 8-bar phrase.

enum class Meter : int { FourFour, ThreeFour, SixEight, TwelveEight };
constexpr int kNumMeters = 4;
constexpr Meter meterFromIndex(int i) {
    return i >= 0 && i < kNumMeters ? static_cast<Meter>(i) : Meter::FourFour;
}
constexpr int beatsPerBar(Meter m) {
    return m == Meter::ThreeFour ? 3 : m == Meter::SixEight ? 2 : 4;
}
constexpr int stepsPerBeat(Meter m) {
    return m == Meter::SixEight || m == Meter::TwelveEight ? 6 : 4;
}
constexpr int stepsPerBar(Meter m) { return beatsPerBar(m) * stepsPerBeat(m); }
constexpr int positiveModulo(int64_t n, int d) {
    const int r = static_cast<int>(n % d);
    return r < 0 ? r + d : r;
}
constexpr const char* meterName(Meter m) {
    switch (m) {
        case Meter::ThreeFour: return "3/4";
        case Meter::SixEight: return "6/8";
        case Meter::TwelveEight: return "12/8";
        default: return "4/4";
    }
}
// Reuse the style-specific 4/4 tables as templates. In 3/4 the last
// two beats use the backbeat; in 6/8 the two beats are kick/backbeat.
// Compound eighths use steps 0,2,4; the first offbeat uses cymbals only.
constexpr int grooveRow(Meter m, int step) {
    const int beat = step / stepsPerBeat(m);
    const int sub = step % stepsPerBeat(m);
    const int base = m == Meter::ThreeFour && beat == 2 ? 3 : beat;
    if (stepsPerBeat(m) == 4) return base * 4 + sub;
    constexpr int rows[] = {0, 1, 2, -1, 2, 3};
    return rows[sub] < 0 ? -1 : base * 4 + rows[sub];
}
// Anchor fills at the end of the bar. Stretch each four-step source
// beat over the six-step compound grid without duplicating hits.
constexpr int fillRow(Meter m, int step) {
    const int beat = step / stepsPerBeat(m);
    const int sub = step % stepsPerBeat(m);
    const int base = 4 - beatsPerBar(m) + beat;
    if (stepsPerBeat(m) == 4) return base * 4 + sub;
    constexpr int rows[] = {0, -1, 1, 2, -1, 3};
    return rows[sub] < 0 ? -1 : base * 4 + rows[sub];
}
constexpr int meterFillStart(Meter m, int sourceStart) {
    for (int i = 0; i < stepsPerBar(m); ++i)
        if (fillRow(m, i) >= sourceStart) return i;
    return stepsPerBar(m);
}

// ---------------------------------------------------------------------------
// Drum vocabulary (General MIDI percussion map)
// ---------------------------------------------------------------------------

/// Index into the groove tables. Order matters: the tables are written
/// against this ordering, and the weights file uses the names below.
enum DrumIndex : int {
    kKick = 0,
    kSnare,
    kClosedHat,
    kOpenHat,
    kCrash,
    kRide,
    kTomHi,
    kTomMid,
    kTomLo,
    kPedalHat,
    kNumDrums
};

/// GM note numbers, indexed by DrumIndex.
constexpr uint8_t kDrumNotes[kNumDrums] = {
    36,  // kick
    38,  // snare
    42,  // closed hat
    46,  // open hat
    49,  // crash
    51,  // ride
    50,  // tom hi
    47,  // tom mid
    45,  // tom lo
    44   // hi-hat foot (pedal "chick")
};

/// Names used for each drum in the weights file.
constexpr const char* kDrumNames[kNumDrums] = {
    "kick", "snare", "closedHat", "openHat", "crash", "ride", "tomHi", "tomMid", "tomLo", "pedalHat"
};

} // namespace drumalong
