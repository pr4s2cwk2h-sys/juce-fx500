#include "presets/PresetData.h"
#include "presets/PresetManager.h"

#include <array>
#include <iostream>

int runDSPRangeTests();

namespace
{
bool nearlyEqual (float a, float b, float epsilon = 0.0001f)
{
    return std::abs (a - b) <= epsilon;
}

int fail (const char* message)
{
    std::cerr << message << '\n';
    return 1;
}

bool inRange (float value, float low, float high)
{
    return value >= low && value <= high;
}

bool validatePresetRanges (const se500::Preset& preset)
{
    if (! inRange (preset.comp.thresholdDb, -60.0f, 0.0f) || preset.comp.ratioIndex < 0 || preset.comp.ratioIndex > 3
        || ! inRange (preset.comp.attackMs, 1.0f, 20.0f) || ! inRange (preset.comp.levelDb, -41.0f, 24.0f))
        return false;

    if (! inRange (preset.dist.drive, 0.0f, 100.0f) || ! inRange (preset.dist.gateDb, -80.0f, -30.0f)
        || ! inRange (preset.dist.lpfHz, 400.0f, 16000.0f) || ! inRange (preset.dist.levelDb, -41.0f, 6.0f))
        return false;

    if (! inRange (preset.eq.lowGainDb, -15.0f, 15.0f) || ! inRange (preset.eq.midGainDb, -15.0f, 15.0f)
        || ! inRange (preset.eq.midFreqHz, 400.0f, 6300.0f) || ! inRange (preset.eq.highGainDb, -15.0f, 15.0f)
        || ! inRange (preset.eq.levelDb, -41.0f, 6.0f))
        return false;

    const auto modType = static_cast<int> (preset.mod.type);
    if (modType < 0 || modType > static_cast<int> (se500::ModType::tremolo)
        || ! inRange (preset.mod.speedHz, 0.1f, 20.0f) || ! inRange (preset.mod.pmd, 0.0f, 100.0f)
        || ! inRange (preset.mod.amd, 0.0f, 100.0f) || ! inRange (preset.mod.depth, 0.0f, 100.0f)
        || ! inRange (preset.mod.delayMs, 0.2f, 15.0f) || ! inRange (preset.mod.feedback, 0.0f, 100.0f)
        || ! inRange (preset.mod.mix, 0.0f, 100.0f) || ! inRange (preset.mod.phase, -8.0f, 8.0f)
        || ! inRange (preset.mod.levelDb, -41.0f, 6.0f))
        return false;

    const auto revType = static_cast<int> (preset.rev.type);
    if (revType < 0 || revType > static_cast<int> (se500::ReverbType::delayIntoReverb)
        || ! inRange (preset.rev.reverbTimeSec, 0.3f, 40.0f) || ! inRange (preset.rev.hf, 1.0f, 10.0f)
        || ! inRange (preset.rev.preDelayMs, 0.1f, 400.0f) || ! inRange (preset.rev.earlySize, 0.1f, 20.0f)
        || ! inRange (preset.rev.earlyLiveness, 0.0f, 10.0f) || ! inRange (preset.rev.leftDelayMs, 0.1f, 740.0f)
        || ! inRange (preset.rev.rightDelayMs, 0.1f, 740.0f) || ! inRange (preset.rev.feedback, 0.0f, 100.0f)
        || ! inRange (preset.rev.balance, 0.0f, 100.0f) || ! inRange (preset.rev.reverbDelayBalance, 0.0f, 100.0f)
        || ! inRange (preset.rev.delayMix, 0.0f, 100.0f) || ! inRange (preset.rev.reverbMix, 0.0f, 100.0f)
        || ! inRange (preset.rev.mix, 0.0f, 100.0f) || ! inRange (preset.rev.levelDb, -41.0f, 6.0f))
        return false;

    return true;
}
} // namespace

int main()
{
    const auto& factories = se500::getFactoryPresets();
    if (factories.size() != 60)
        return fail ("Expected 60 factory presets.");

    const std::array<const char*, 60> expectedNames {
        "Broad Dist.", "Warm Strings", "Standard Jazz", "Soft Echo", "Power Pan",
        "Trad. Dist.", "Dark Dist.", "Ring Dist.", "Metal Overdrive", "Echo Dist.",
        "Tight Dist.", "Blue Dist.", "Fuzz", "Slap Dist.", "Power Leads",
        "Chasing Leads", "Power Stack", "Symphonic Dist.", "Turbo Drive", "Chasing Rhythm",
        "Stereo Dist.", "Fusion Dist.", "Boogie Room", "Buzz Backer", "Liquid Dist.",
        "Electric Chords", "Clean Repeat", "Sweet Swirl", "Mild Motion", "Pearly Chords",
        "Clip Chords", "Sharp Chops", "Tremolo", "Sweet Flange", "Chord-Clouds",
        "Light Symphonic", "Clean Acoustic", "Acoustic Solo", "Lush Strings", "Soft Focus",
        "Brass Room", "Brass Burst", "Trumpet Flange", "Brass Energizer", "Echo Rhythm",
        "Symphonic Hall", "Horror House", "Sitar", "Staccato Vibe", "Sweep Gate",
        "Monk Akka!", "Straight Bass", "Slap Bass", "Fretless Bass", "Trad. Bass",
        "Sax Solo", "Vocal Reverb", "Drum Gate/Rev", "Tight Snare", "Rock Drums"
    };

    for (size_t i = 0; i < factories.size(); ++i)
    {
        const auto& preset = factories[i];
        if (preset.programNumber != static_cast<int> (i + 1) || preset.name != expectedNames[i])
            return fail ("Factory preset identity mismatch.");

        if (! preset.exactManualValues)
            return fail ("Factory preset is not marked as manual-transcribed.");

        if (preset.transcriptionStatus.containsIgnoreCase ("pending")
            || preset.transcriptionStatus.containsIgnoreCase ("placeholder"))
            return fail ("Factory preset still has pending/placeholder status.");

        if (! validatePresetRanges (preset))
            return fail ("Factory preset value is outside supported ranges.");
    }

    const auto& softFocus = factories[39];
    if (softFocus.programNumber != 40 || softFocus.name != "Soft Focus" || ! softFocus.exactManualValues)
        return fail ("Program 40 identity is wrong.");

    if (softFocus.stages.distOn || ! softFocus.stages.compOn || ! softFocus.stages.eqOn
        || ! softFocus.stages.modOn || ! softFocus.stages.revOn || ! softFocus.stages.revBeforeMod)
        return fail ("Program 40 stage states are wrong.");

    if (! nearlyEqual (softFocus.comp.thresholdDb, -40.0f)
        || softFocus.comp.ratioIndex != 0
        || ! nearlyEqual (softFocus.comp.attackMs, 1.1f)
        || ! nearlyEqual (softFocus.comp.levelDb, 15.0f))
        return fail ("Program 40 compressor values are wrong.");

    if (! nearlyEqual (softFocus.eq.lowGainDb, 1.0f)
        || ! nearlyEqual (softFocus.eq.midGainDb, -5.0f)
        || ! nearlyEqual (softFocus.eq.midFreqHz, 1000.0f)
        || ! nearlyEqual (softFocus.eq.highGainDb, 0.0f)
        || ! nearlyEqual (softFocus.eq.levelDb, 0.0f))
        return fail ("Program 40 EQ values are wrong.");

    if (softFocus.rev.type != se500::ReverbType::delayIntoReverb
        || ! nearlyEqual (softFocus.rev.leftDelayMs, 250.0f)
        || ! nearlyEqual (softFocus.rev.rightDelayMs, 380.0f)
        || ! nearlyEqual (softFocus.rev.feedback, 72.0f)
        || ! nearlyEqual (softFocus.rev.balance, 50.0f)
        || ! nearlyEqual (softFocus.rev.delayMix, 70.0f)
        || ! nearlyEqual (softFocus.rev.reverbTimeSec, 3.4f)
        || ! nearlyEqual (softFocus.rev.reverbMix, 100.0f)
        || ! nearlyEqual (softFocus.rev.levelDb, 0.0f))
        return fail ("Program 40 reverb/delay values are wrong.");

    if (softFocus.mod.type != se500::ModType::symphonic
        || ! nearlyEqual (softFocus.mod.speedHz, 1.6f)
        || ! nearlyEqual (softFocus.mod.depth, 75.0f)
        || ! nearlyEqual (softFocus.mod.mix, 55.0f)
        || ! nearlyEqual (softFocus.mod.levelDb, 5.0f))
        return fail ("Program 40 modulation values are wrong.");

    return runDSPRangeTests();
}
