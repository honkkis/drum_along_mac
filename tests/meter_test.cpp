#include "drumalong/Config.h"
#include "drumalong/DrumAlongEngine.h"
#include <cstdio>
using namespace drumalong;
static_assert(stepsPerBar(Meter::FourFour) == 16);
static_assert(stepsPerBar(Meter::ThreeFour) == 12);
static_assert(stepsPerBar(Meter::SixEight) == 12);
static_assert(stepsPerBar(Meter::TwelveEight) == 24);
static_assert(positiveModulo(-1, 3) == 2);
static_assert(grooveRow(Meter::ThreeFour, 8) == 12);
static_assert(grooveRow(Meter::SixEight, 6) == 4);
static_assert(grooveRow(Meter::TwelveEight, 18) == 12);
static_assert(meterFillStart(Meter::SixEight, 12) == 6);
static_assert(meterFillStart(Meter::ThreeFour, 12) == 8);
int main() {
    for (int i = 0; i < kNumMeters; ++i) {
        const auto m = meterFromIndex(i);
        for (int s = 0; s < stepsPerBar(m); ++s) {
            const int g = grooveRow(m, s), f = fillRow(m, s);
            if (g < -1 || g >= 16 || f < -1 || f >= 16) return 1;
            if (i == 0 && (g != s || f != s)) return 2;
        }
        for (int start = 0; start < 16; ++start) {
            const int s = meterFillStart(m, start);
            if (s >= stepsPerBar(m) || fillRow(m, s) < start) return 3;
        }
    }
    DrumAlongEngine engine;
    if (!engine.prepare(48000, 128)) return 4;
    float silence[128] = {};
    const float* channels[] = {silence};
    MidiEvent events[64];
    for (int i = 0; i < kNumMeters; ++i) {
        engine.setMeter(meterFromIndex(i));
        if (engine.meter() != meterFromIndex(i)) return 5;
        if (engine.process(channels, 1, 128, events, 64) != 0) return 6;
    }
    std::puts("meter grids, fill mappings and silent meter switching passed");
}
