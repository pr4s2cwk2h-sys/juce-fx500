#include "PresetData.h"
namespace se500
{
namespace
{
Preset makeManualPreset (int programNumber, const char* name, bool revBeforeMod = false)
{
    Preset preset;
    preset.programNumber = programNumber;
    preset.name = name;
    preset.stages.compOn = false;
    preset.stages.distOn = false;
    preset.stages.eqOn = false;
    preset.stages.modOn = false;
    preset.stages.revOn = false;
    preset.stages.revBeforeMod = revBeforeMod;
    preset.ctrl1 = { ControllerTarget::volume, 0.0f, 1.0f };
    preset.ctrl2 = { ControllerTarget::none, 0.0f, 1.0f };
    preset.exactManualValues = true;
    preset.transcriptionStatus = "OCR best-effort transcription from scanned manual appendix.";
    return preset;
}

void setComp (Preset& preset, float thresholdDb, int ratioIndex, float attackMs, float levelDb)
{
    preset.stages.compOn = true;
    preset.comp = { thresholdDb, ratioIndex, attackMs, levelDb };
}

void setDist (Preset& preset, float drive, float gateDb, float lpfHz, bool lpfThru, float levelDb)
{
    preset.stages.distOn = true;
    preset.dist = { drive, gateDb, lpfHz, lpfThru, levelDb };
}

void setEq (Preset& preset, float lowGainDb, float midGainDb, float midFreqHz, float highGainDb, float levelDb)
{
    preset.stages.eqOn = true;
    preset.eq = { lowGainDb, midGainDb, midFreqHz, highGainDb, levelDb };
}

void setChorus (Preset& preset, float speedHz, float pmd, float amd, float mix, float levelDb)
{
    preset.stages.modOn = true;
    preset.mod.type = ModType::chorus;
    preset.mod.speedHz = speedHz;
    preset.mod.pmd = pmd;
    preset.mod.amd = amd;
    preset.mod.depth = pmd;
    preset.mod.mix = mix;
    preset.mod.levelDb = levelDb;
}

void setFlanger (Preset& preset, float speedHz, float depth, float delayMs, float feedback, float mix, float levelDb)
{
    preset.stages.modOn = true;
    preset.mod.type = ModType::flanger;
    preset.mod.speedHz = speedHz;
    preset.mod.depth = depth;
    preset.mod.delayMs = delayMs;
    preset.mod.feedback = feedback;
    preset.mod.mix = mix;
    preset.mod.levelDb = levelDb;
}

void setSymphonic (Preset& preset, float speedHz, float depth, float mix, float levelDb)
{
    preset.stages.modOn = true;
    preset.mod.type = ModType::symphonic;
    preset.mod.speedHz = speedHz;
    preset.mod.depth = depth;
    preset.mod.pmd = depth;
    preset.mod.mix = mix;
    preset.mod.levelDb = levelDb;
}

void setTremolo (Preset& preset, float speedHz, float depth, float phase, float mix, float levelDb)
{
    preset.stages.modOn = true;
    preset.mod.type = ModType::tremolo;
    preset.mod.speedHz = speedHz;
    preset.mod.depth = depth;
    preset.mod.phase = phase;
    preset.mod.mix = mix;
    preset.mod.levelDb = levelDb;
}

void setReverbBase (Preset& preset, ReverbType type, float levelDb)
{
    preset.stages.revOn = true;
    preset.rev.type = type;
    preset.rev.levelDb = levelDb;
}

void setReverb (Preset& preset, ReverbType type, float timeSec, float hf, float predelayMs, float mix, float levelDb)
{
    setReverbBase (preset, type, levelDb);
    preset.rev.reverbTimeSec = timeSec;
    preset.rev.hf = hf;
    preset.rev.preDelayMs = predelayMs;
    preset.rev.mix = mix;
}

void setEarly (Preset& preset, ReverbType type, float size, float liveness, float predelayMs, float mix, float levelDb)
{
    setReverbBase (preset, type, levelDb);
    preset.rev.earlySize = size;
    preset.rev.earlyLiveness = liveness;
    preset.rev.preDelayMs = predelayMs;
    preset.rev.mix = mix;
}

void setDelayLike (Preset& preset, ReverbType type, float leftMs, float rightMs, float feedback, float balance, float mix, float levelDb)
{
    setReverbBase (preset, type, levelDb);
    preset.rev.leftDelayMs = leftMs;
    preset.rev.rightDelayMs = rightMs;
    preset.rev.feedback = feedback;
    preset.rev.balance = balance;
    preset.rev.mix = mix;
}

void setParallelReverbDelay (Preset& preset, float leftMs, float rightMs, float feedback, float balance, float rdBalance, float mix, float levelDb)
{
    setReverbBase (preset, ReverbType::reverbPlusDelay, levelDb);
    preset.rev.leftDelayMs = leftMs;
    preset.rev.rightDelayMs = rightMs;
    preset.rev.feedback = feedback;
    preset.rev.balance = balance;
    preset.rev.reverbDelayBalance = rdBalance;
    preset.rev.delayMix = mix;
    preset.rev.reverbMix = mix;
    preset.rev.mix = mix;
}

void setSerialReverbDelay (Preset& preset, ReverbType type, float leftMs, float rightMs, float feedback, float balance, float delayMix, float timeSec, float reverbMix, float levelDb)
{
    setReverbBase (preset, type, levelDb);
    preset.rev.leftDelayMs = leftMs;
    preset.rev.rightDelayMs = rightMs;
    preset.rev.feedback = feedback;
    preset.rev.balance = balance;
    preset.rev.delayMix = delayMix;
    preset.rev.reverbTimeSec = timeSec;
    preset.rev.reverbMix = reverbMix;
    preset.rev.mix = 100.0f;
}

std::vector<Preset> buildFactoryPresets()
{
    std::vector<Preset> presets;
    presets.reserve (60);

    {
        auto preset = makeManualPreset (1, "Broad Dist.", false);
        setComp (preset, -10.0f, 3, 8.0f, 0.0f);
        setDist (preset, 80.0f, -45.0f, 16000.0f, true, -10.0f);
        setEq (preset, 0.0f, -5.0f, 1600.0f, 0.0f, 0.0f);
        setFlanger (preset, 0.1f, 66.0f, 1.3f, 77.0f, 40.0f, 0.0f);
        setDelayLike (preset, ReverbType::delay, 366.2f, 508.0f, 40.0f, 50.0f, 15.0f, 4.0f);
        preset.ctrl2 = { ControllerTarget::revMix, 0.0f, 1.0f };
        presets.push_back (preset);
    }

    {
        auto preset = makeManualPreset (2, "Warm Strings", false);
        setComp (preset, -4.0f, 3, 1.1f, 10.0f);
        setEq (preset, 1.0f, 4.0f, 6300.0f, 5.0f, 0.0f);
        setSymphonic (preset, 0.5f, 85.0f, 100.0f, 0.0f);
        setReverb (preset, ReverbType::reverbHall, 2.6f, 5.0f, 108.0f, 69.0f, 2.0f);
        preset.ctrl2 = { ControllerTarget::revMix, 0.0f, 1.0f };
        presets.push_back (preset);
    }

    {
        auto preset = makeManualPreset (3, "Standard Jazz", false);
        setComp (preset, -21.0f, 1, 18.0f, 1.0f);
        setEq (preset, 13.0f, -8.0f, 4500.0f, 1.0f, -8.0f);
        setReverb (preset, ReverbType::reverbRoom, 2.6f, 8.0f, 30.0f, 9.0f, 5.0f);
        preset.ctrl2 = { ControllerTarget::revMix, 0.0f, 1.0f };
        presets.push_back (preset);
    }

    {
        auto preset = makeManualPreset (4, "Soft Echo", false);
        setDist (preset, 0.0f, -70.0f, 16000.0f, true, 0.0f);
        setEq (preset, 0.0f, 2.0f, 5000.0f, 5.0f, -3.0f);
        setSymphonic (preset, 0.5f, 97.0f, 90.0f, 0.0f);
        setDelayLike (preset, ReverbType::echo, 361.0f, 364.0f, 25.0f, 50.0f, 10.0f, 6.0f);
        preset.ctrl2 = { ControllerTarget::revMix, 0.0f, 1.0f };
        presets.push_back (preset);
    }

    {
        auto preset = makeManualPreset (5, "Power Pan", true);
        setDist (preset, 96.0f, -54.0f, 16000.0f, true, -10.0f);
        setTremolo (preset, 0.7f, 100.0f, 8.0f, 100.0f, 0.0f);
        setEarly (preset, ReverbType::earlyHall, 20.0f, 10.0f, 290.0f, 73.0f, 4.0f);
        preset.ctrl2 = { ControllerTarget::modMix, 0.0f, 1.0f };
        presets.push_back (preset);
    }

    {
        auto preset = makeManualPreset (6, "Trad. Dist.", false);
        setComp (preset, -22.0f, 3, 11.0f, 10.0f);
        setDist (preset, 84.0f, -48.0f, 16000.0f, true, -10.0f);
        setDelayLike (preset, ReverbType::delay, 385.0f, 397.0f, 37.0f, 50.0f, 7.0f, 0.0f);
        preset.ctrl2 = { ControllerTarget::revMix, 0.0f, 1.0f };
        presets.push_back (preset);
    }

    {
        auto preset = makeManualPreset (7, "Dark Dist.", false);
        setComp (preset, -4.0f, 3, 1.1f, 0.0f);
        setDist (preset, 88.0f, -50.0f, 16000.0f, true, -6.0f);
        setEq (preset, 2.0f, 2.0f, 3200.0f, 2.0f, 0.0f);
        setChorus (preset, 0.4f, 55.0f, 35.0f, 42.0f, 0.0f);
        setReverb (preset, ReverbType::reverbHall, 2.6f, 8.0f, 60.0f, 17.0f, -5.0f);
        preset.ctrl2 = { ControllerTarget::revMix, 0.0f, 1.0f };
        presets.push_back (preset);
    }

    {
        auto preset = makeManualPreset (8, "Ring Dist.", false);
        setComp (preset, -20.0f, 3, 1.2f, 0.0f);
        setDist (preset, 90.0f, -50.0f, 16000.0f, true, -12.0f);
        setEq (preset, 6.0f, 4.0f, 2200.0f, 7.0f, 0.0f);
        setEarly (preset, ReverbType::earlyHall, 1.5f, 10.0f, 2.0f, 27.0f, -3.0f);
        preset.ctrl2 = { ControllerTarget::revMix, 0.0f, 1.0f };
        presets.push_back (preset);
    }

    {
        auto preset = makeManualPreset (9, "Metal Overdrive", false);
        setComp (preset, -38.0f, 3, 1.8f, 15.0f);
        setDist (preset, 100.0f, -52.0f, 16000.0f, true, -3.0f);
        setEq (preset, 0.0f, -10.0f, 1200.0f, 6.0f, 0.0f);
        setParallelReverbDelay (preset, 245.0f, 248.0f, 25.0f, 50.0f, 50.0f, 20.0f, -2.0f);
        preset.ctrl2 = { ControllerTarget::revMix, 0.0f, 1.0f };
        presets.push_back (preset);
    }

    {
        auto preset = makeManualPreset (10, "Echo Dist.", false);
        setComp (preset, -20.0f, 3, 2.2f, 0.0f);
        setDist (preset, 96.0f, -58.0f, 16000.0f, true, -10.0f);
        setEq (preset, 2.0f, 2.0f, 800.0f, 4.0f, 0.0f);
        setFlanger (preset, 1.6f, 30.0f, 6.0f, 0.0f, 50.0f, 0.0f);
        setDelayLike (preset, ReverbType::echo, 370.0f, 368.0f, 37.0f, 50.0f, 6.0f, 0.0f);
        preset.ctrl2 = { ControllerTarget::revMix, 0.0f, 1.0f };
        presets.push_back (preset);
    }

    {
        auto preset = makeManualPreset (11, "Tight Dist.", false);
        setDist (preset, 70.0f, -60.0f, 16000.0f, true, -12.0f);
        setEq (preset, 6.0f, 4.0f, 1600.0f, 3.0f, 0.0f);
        setEarly (preset, ReverbType::earlyPlate, 2.3f, 7.0f, 10.0f, 73.0f, 0.0f);
        preset.ctrl2 = { ControllerTarget::revMix, 0.0f, 1.0f };
        presets.push_back (preset);
    }

    {
        auto preset = makeManualPreset (12, "Blue Dist.", false);
        setDist (preset, 30.0f, -80.0f, 16000.0f, true, -10.0f);
        setEq (preset, 0.0f, 7.0f, 900.0f, 3.0f, -3.0f);
        setReverb (preset, ReverbType::reverbHall, 2.2f, 6.0f, 26.0f, 9.0f, 0.0f);
        preset.ctrl2 = { ControllerTarget::revMix, 0.0f, 1.0f };
        presets.push_back (preset);
    }

    {
        auto preset = makeManualPreset (13, "Fuzz", false);
        setDist (preset, 100.0f, -48.0f, 16000.0f, true, -16.0f);
        setEq (preset, -15.0f, 15.0f, 4000.0f, 10.0f, -2.0f);
        setParallelReverbDelay (preset, 120.0f, 126.0f, 43.0f, 50.0f, 50.0f, 15.0f, 5.0f);
        preset.ctrl2 = { ControllerTarget::revMix, 0.0f, 1.0f };
        presets.push_back (preset);
    }

    {
        auto preset = makeManualPreset (14, "Slap Dist.", false);
        setDist (preset, 100.0f, -35.0f, 4000.0f, false, -7.0f);
        setEq (preset, 0.0f, 5.0f, 2000.0f, 2.0f, -2.0f);
        setDelayLike (preset, ReverbType::delay, 38.7f, 200.0f, 0.0f, 50.0f, 30.0f, -2.0f);
        preset.ctrl2 = { ControllerTarget::revMix, 0.0f, 1.0f };
        presets.push_back (preset);
    }

    {
        auto preset = makeManualPreset (15, "Power Leads", false);
        setComp (preset, -30.0f, 1, 12.0f, 6.0f);
        setDist (preset, 100.0f, -50.0f, 5000.0f, false, -10.0f);
        setEq (preset, 6.0f, 9.0f, 4500.0f, 1.0f, -5.0f);
        setFlanger (preset, 0.6f, 75.0f, 1.8f, 12.0f, 20.0f, 0.0f);
        setReverb (preset, ReverbType::reverbVocal, 2.2f, 7.0f, 126.0f, 16.0f, 0.0f);
        preset.ctrl2 = { ControllerTarget::revMix, 0.0f, 1.0f };
        presets.push_back (preset);
    }

    {
        auto preset = makeManualPreset (16, "Chasing Leads", false);
        setDist (preset, 100.0f, -34.0f, 7000.0f, false, -8.0f);
        setEq (preset, 0.0f, 4.0f, 1200.0f, 3.0f, -3.0f);
        setChorus (preset, 1.1f, 87.0f, 0.0f, 40.0f, 0.0f);
        setDelayLike (preset, ReverbType::echo, 344.0f, 336.0f, 45.0f, 50.0f, 7.0f, 0.0f);
        preset.ctrl2 = { ControllerTarget::revMix, 0.0f, 1.0f };
        presets.push_back (preset);
    }

    {
        auto preset = makeManualPreset (17, "Power Stack", false);
        setComp (preset, -20.0f, 3, 20.0f, 3.0f);
        setDist (preset, 85.0f, -50.0f, 16000.0f, false, -10.0f);
        setEq (preset, 8.0f, -5.0f, 800.0f, 7.0f, -3.0f);
        setChorus (preset, 2.4f, 40.0f, 0.0f, 40.0f, 0.0f);
        setDelayLike (preset, ReverbType::delay, 417.0f, 740.0f, 30.0f, 50.0f, 15.0f, 4.0f);
        preset.ctrl2 = { ControllerTarget::revMix, 0.0f, 1.0f };
        presets.push_back (preset);
    }

    {
        auto preset = makeManualPreset (18, "Symphonic Dist.", false);
        setComp (preset, -20.0f, 3, 5.0f, 3.0f);
        setDist (preset, 85.0f, -45.0f, 16000.0f, true, -10.0f);
        setEq (preset, -7.0f, 2.0f, 2200.0f, 0.0f, 0.0f);
        setSymphonic (preset, 2.4f, 70.0f, 40.0f, 0.0f);
        setDelayLike (preset, ReverbType::delay, 417.0f, 740.0f, 36.0f, 50.0f, 15.0f, 3.0f);
        preset.ctrl2 = { ControllerTarget::revMix, 0.0f, 1.0f };
        presets.push_back (preset);
    }

    {
        auto preset = makeManualPreset (19, "Turbo Drive", false);
        setComp (preset, -20.0f, 3, 5.0f, 3.0f);
        setDist (preset, 88.0f, -45.0f, 16000.0f, true, -10.0f);
        setEq (preset, -5.0f, 5.0f, 2500.0f, 0.0f, -2.0f);
        setFlanger (preset, 0.3f, 100.0f, 2.4f, 72.0f, 50.0f, 0.0f);
        setDelayLike (preset, ReverbType::delay, 250.0f, 500.0f, 36.0f, 50.0f, 20.0f, 3.0f);
        preset.ctrl2 = { ControllerTarget::revMix, 0.0f, 1.0f };
        presets.push_back (preset);
    }

    {
        auto preset = makeManualPreset (20, "Chasing Rhythm", false);
        setComp (preset, -20.0f, 3, 5.0f, 3.0f);
        setDist (preset, 75.0f, -45.0f, 16000.0f, true, -10.0f);
        setEq (preset, -7.0f, 2.0f, 2200.0f, 0.0f, 0.0f);
        setDelayLike (preset, ReverbType::delay, 330.0f, 330.1f, 8.0f, 50.0f, 30.0f, 3.0f);
        preset.ctrl2 = { ControllerTarget::revMix, 0.0f, 1.0f };
        presets.push_back (preset);
    }

    {
        auto preset = makeManualPreset (21, "Stereo Dist.", false);
        setComp (preset, -19.0f, 2, 11.0f, 1.0f);
        setDist (preset, 100.0f, -40.0f, 9000.0f, false, -3.0f);
        setEq (preset, 6.0f, 6.0f, 5600.0f, 8.0f, 0.0f);
        setDelayLike (preset, ReverbType::delay, 0.1f, 27.0f, 0.0f, 72.0f, 100.0f, -4.0f);
        preset.ctrl2 = { ControllerTarget::revMix, 0.0f, 1.0f };
        presets.push_back (preset);
    }

    {
        auto preset = makeManualPreset (22, "Fusion Dist.", false);
        setDist (preset, 30.0f, -70.0f, 16000.0f, true, -3.0f);
        setEq (preset, 0.0f, 2.0f, 5000.0f, 5.0f, 0.0f);
        setSymphonic (preset, 0.5f, 97.0f, 90.0f, 0.0f);
        setDelayLike (preset, ReverbType::echo, 366.0f, 369.0f, 32.0f, 50.0f, 3.0f, 0.0f);
        preset.ctrl2 = { ControllerTarget::revMix, 0.0f, 1.0f };
        presets.push_back (preset);
    }

    {
        auto preset = makeManualPreset (23, "Boogie Room", false);
        setComp (preset, -15.0f, 3, 3.5f, 0.0f);
        setDist (preset, 75.0f, -34.0f, 9000.0f, false, -12.0f);
        setEq (preset, 0.0f, 6.0f, 3600.0f, 3.0f, 0.0f);
        setSymphonic (preset, 1.7f, 50.0f, 40.0f, 0.0f);
        setEarly (preset, ReverbType::earlyRandom, 3.0f, 2.0f, 75.0f, 35.0f, 0.0f);
        preset.ctrl2 = { ControllerTarget::revMix, 0.0f, 1.0f };
        presets.push_back (preset);
    }

    {
        auto preset = makeManualPreset (24, "Buzz Backer", false);
        setComp (preset, -14.0f, 1, 5.0f, 3.0f);
        setDist (preset, 65.0f, -50.0f, 16000.0f, true, -3.0f);
        setEq (preset, 0.0f, 2.0f, 2500.0f, 4.0f, 0.0f);
        setParallelReverbDelay (preset, 23.0f, 23.0f, 0.0f, 50.0f, 22.0f, 30.0f, -7.0f);
        preset.ctrl2 = { ControllerTarget::revMix, 0.0f, 1.0f };
        presets.push_back (preset);
    }

    {
        auto preset = makeManualPreset (25, "Liquid Dist.", false);
        setComp (preset, -20.0f, 3, 1.1f, 5.0f);
        setDist (preset, 25.0f, -57.0f, 16000.0f, true, -6.0f);
        setEq (preset, -2.0f, 2.0f, 5000.0f, 1.0f, 0.0f);
        setSymphonic (preset, 0.9f, 83.0f, 60.0f, 1.0f);
        setParallelReverbDelay (preset, 191.0f, 190.0f, 1.0f, 50.0f, 50.0f, 12.0f, 0.0f);
        preset.ctrl2 = { ControllerTarget::revMix, 0.0f, 1.0f };
        presets.push_back (preset);
    }

    {
        auto preset = makeManualPreset (26, "Electric Chords", false);
        setComp (preset, -22.0f, 0, 16.0f, 19.0f);
        setDist (preset, 3.0f, -51.0f, 16000.0f, true, -16.0f);
        setEq (preset, 13.0f, 9.0f, 4500.0f, 15.0f, -4.0f);
        setChorus (preset, 1.2f, 72.0f, 30.0f, 45.0f, 0.0f);
        setSerialReverbDelay (preset, ReverbType::delayIntoReverb, 380.0f, 370.0f, 50.0f, 50.0f, 40.0f, 2.6f, 21.0f, 4.0f);
        preset.ctrl2 = { ControllerTarget::revMix, 0.0f, 1.0f };
        presets.push_back (preset);
    }

    {
        auto preset = makeManualPreset (27, "Clean Repeat", false);
        setComp (preset, -30.0f, 1, 7.0f, 7.0f);
        setEq (preset, 5.0f, 3.0f, 4500.0f, -4.0f, 0.0f);
        setChorus (preset, 1.3f, 60.0f, 40.0f, 56.0f, 0.0f);
        setDelayLike (preset, ReverbType::delay, 466.6f, 470.0f, 23.0f, 46.0f, 10.0f, 1.0f);
        preset.ctrl2 = { ControllerTarget::revMix, 0.0f, 1.0f };
        presets.push_back (preset);
    }

    {
        auto preset = makeManualPreset (28, "Sweet Swirl", false);
        setComp (preset, -26.0f, 0, 14.0f, 1.0f);
        setEq (preset, 15.0f, -14.0f, 5000.0f, 11.0f, -8.0f);
        setSymphonic (preset, 1.5f, 83.0f, 50.0f, 0.0f);
        setReverb (preset, ReverbType::reverbHall, 3.1f, 10.0f, 45.0f, 21.0f, 6.0f);
        preset.ctrl2 = { ControllerTarget::revMix, 0.0f, 1.0f };
        presets.push_back (preset);
    }

    {
        auto preset = makeManualPreset (29, "Mild Motion", false);
        setComp (preset, -20.0f, 3, 1.1f, 5.0f);
        setEq (preset, 3.0f, 2.0f, 800.0f, 0.0f, 0.0f);
        setChorus (preset, 0.7f, 65.0f, 60.0f, 70.0f, 4.0f);
        setReverb (preset, ReverbType::reverbVocal, 2.0f, 6.0f, 30.0f, 25.0f, 0.0f);
        preset.ctrl2 = { ControllerTarget::revMix, 0.0f, 1.0f };
        presets.push_back (preset);
    }

    {
        auto preset = makeManualPreset (30, "Pearly Chords", false);
        setComp (preset, -10.0f, 3, 4.5f, 0.0f);
        setEq (preset, 0.0f, -4.0f, 4500.0f, 10.0f, 0.0f);
        setSerialReverbDelay (preset, ReverbType::delayIntoReverb, 33.0f, 8.0f, 25.0f, 50.0f, 25.0f, 2.6f, 20.0f, 6.0f);
        preset.ctrl2 = { ControllerTarget::revMix, 0.0f, 1.0f };
        presets.push_back (preset);
    }

    {
        auto preset = makeManualPreset (31, "Clip Chords", false);
        setComp (preset, -19.0f, 3, 7.0f, 2.0f);
        setEq (preset, -8.0f, -3.0f, 560.0f, 9.0f, 0.0f);
        setSymphonic (preset, 0.8f, 54.0f, 50.0f, 3.0f);
        setReverb (preset, ReverbType::reverbPlate, 2.4f, 8.0f, 54.0f, 15.0f, 2.0f);
        preset.ctrl2 = { ControllerTarget::revMix, 0.0f, 1.0f };
        presets.push_back (preset);
    }

    {
        auto preset = makeManualPreset (32, "Sharp Chops", false);
        setComp (preset, -18.0f, 1, 16.0f, 3.0f);
        setEq (preset, 0.0f, -7.0f, 800.0f, 8.0f, 2.0f);
        setSymphonic (preset, 1.1f, 90.0f, 30.0f, 0.0f);
        setEarly (preset, ReverbType::earlyPlate, 2.0f, 10.0f, 50.0f, 12.0f, 0.0f);
        preset.ctrl2 = { ControllerTarget::revMix, 0.0f, 1.0f };
        presets.push_back (preset);
    }

    {
        auto preset = makeManualPreset (33, "Tremolo", false);
        setDist (preset, 15.0f, -80.0f, 16000.0f, true, -8.0f);
        setEq (preset, 0.0f, 7.0f, 2000.0f, 4.0f, -5.0f);
        setTremolo (preset, 4.3f, 100.0f, 0.0f, 100.0f, 6.0f);
        setReverb (preset, ReverbType::reverbPlate, 2.3f, 8.0f, 4.0f, 15.0f, 2.0f);
        preset.ctrl2 = { ControllerTarget::revMix, 0.0f, 1.0f };
        presets.push_back (preset);
    }

    {
        auto preset = makeManualPreset (34, "Sweet Flange", false);
        setComp (preset, -10.0f, 3, 3.2f, 1.0f);
        setEq (preset, 2.0f, 2.0f, 2800.0f, 10.0f, 0.0f);
        setFlanger (preset, 1.0f, 92.0f, 1.8f, 35.0f, 50.0f, 0.0f);
        setReverb (preset, ReverbType::reverbRoom, 2.6f, 10.0f, 50.0f, 42.0f, 0.0f);
        preset.ctrl2 = { ControllerTarget::revMix, 0.0f, 1.0f };
        presets.push_back (preset);
    }

    {
        auto preset = makeManualPreset (35, "Chord-Clouds", true);
        setComp (preset, -15.0f, 3, 1.8f, 2.0f);
        setEq (preset, 6.0f, -10.0f, 1000.0f, 7.0f, 0.0f);
        setSymphonic (preset, 2.4f, 80.0f, 100.0f, 2.0f);
        setSerialReverbDelay (preset, ReverbType::reverbIntoDelay, 95.0f, 225.0f, 50.0f, 50.0f, 50.0f, 5.0f, 20.0f, 6.0f);
        preset.ctrl2 = { ControllerTarget::modMix, 0.0f, 1.0f };
        presets.push_back (preset);
    }

    {
        auto preset = makeManualPreset (36, "Light Symphonic", false);
        setComp (preset, -20.0f, 3, 1.1f, 5.0f);
        setEq (preset, -15.0f, -10.0f, 1100.0f, 4.0f, 5.0f);
        setSymphonic (preset, 1.8f, 83.0f, 60.0f, 1.0f);
        setParallelReverbDelay (preset, 150.0f, 292.0f, 1.0f, 50.0f, 50.0f, 41.0f, 6.0f);
        preset.ctrl2 = { ControllerTarget::revMix, 0.0f, 1.0f };
        presets.push_back (preset);
    }

    {
        auto preset = makeManualPreset (37, "Clean Acoustic", false);
        setComp (preset, -13.0f, 3, 11.0f, 1.0f);
        setEq (preset, -4.0f, 6.0f, 2200.0f, -3.0f, -1.0f);
        setSymphonic (preset, 0.8f, 60.0f, 48.0f, 0.0f);
        setReverb (preset, ReverbType::reverbHall, 1.8f, 7.0f, 18.0f, 17.0f, 0.0f);
        preset.ctrl2 = { ControllerTarget::revMix, 0.0f, 1.0f };
        presets.push_back (preset);
    }

    {
        auto preset = makeManualPreset (38, "Acoustic Solo", false);
        setComp (preset, -24.0f, 3, 1.0f, 0.0f);
        setEq (preset, 2.0f, 3.0f, 3600.0f, 3.0f, 6.0f);
        setChorus (preset, 1.4f, 50.0f, 40.0f, 40.0f, 0.0f);
        setReverb (preset, ReverbType::reverbVocal, 2.0f, 4.0f, 55.0f, 30.0f, 0.0f);
        preset.ctrl2 = { ControllerTarget::revMix, 0.0f, 1.0f };
        presets.push_back (preset);
    }

    {
        auto preset = makeManualPreset (39, "Lush Strings", false);
        setComp (preset, -40.0f, 0, 1.1f, 15.0f);
        setChorus (preset, 0.2f, 100.0f, 0.0f, 75.0f, 0.0f);
        setReverb (preset, ReverbType::reverbHall, 3.2f, 5.0f, 125.0f, 50.0f, 2.0f);
        preset.ctrl2 = { ControllerTarget::revMix, 0.0f, 1.0f };
        presets.push_back (preset);
    }

    {
        auto preset = makeManualPreset (40, "Soft Focus", true);
        preset.transcriptionStatus = "Exact manual appendix values supplied and visually verified.";
        setComp (preset, -40.0f, 0, 1.1f, 15.0f);
        setEq (preset, 1.0f, -5.0f, 1000.0f, 0.0f, 0.0f);
        setSymphonic (preset, 1.6f, 75.0f, 55.0f, 5.0f);
        setSerialReverbDelay (preset, ReverbType::delayIntoReverb, 250.0f, 380.0f, 72.0f, 50.0f, 70.0f, 3.4f, 100.0f, 0.0f);
        preset.ctrl2 = { ControllerTarget::modMix, 0.0f, 1.0f };
        presets.push_back (preset);
    }

    {
        auto preset = makeManualPreset (41, "Brass Room", false);
        setComp (preset, -4.0f, 3, 1.1f, 0.0f);
        setEq (preset, 8.0f, 5.0f, 3200.0f, 3.0f, 0.0f);
        setEarly (preset, ReverbType::earlyRandom, 2.0f, 3.0f, 0.1f, 40.0f, 0.0f);
        preset.ctrl2 = { ControllerTarget::revMix, 0.0f, 1.0f };
        presets.push_back (preset);
    }

    {
        auto preset = makeManualPreset (42, "Brass Burst", false);
        setComp (preset, -10.0f, 3, 20.0f, 0.0f);
        setDist (preset, 20.0f, -60.0f, 16000.0f, true, 0.0f);
        setEq (preset, 0.0f, 3.0f, 6300.0f, 2.0f, -4.0f);
        setReverb (preset, ReverbType::reverbRoom, 1.0f, 6.0f, 152.0f, 29.0f, -3.0f);
        preset.ctrl2 = { ControllerTarget::revMix, 0.0f, 1.0f };
        presets.push_back (preset);
    }

    {
        auto preset = makeManualPreset (43, "Trumpet Flange", false);
        setComp (preset, -17.0f, 1, 1.6f, 0.0f);
        setDist (preset, 0.0f, -42.0f, 8000.0f, false, 3.0f);
        setEq (preset, 6.0f, 2.0f, 6300.0f, 5.0f, -1.0f);
        setFlanger (preset, 2.5f, 25.0f, 1.3f, 60.0f, 40.0f, 0.0f);
        setReverb (preset, ReverbType::reverbRoom, 0.7f, 8.0f, 30.0f, 39.0f, 0.0f);
        preset.ctrl2 = { ControllerTarget::revMix, 0.0f, 1.0f };
        presets.push_back (preset);
    }

    {
        auto preset = makeManualPreset (44, "Brass Energizer", false);
        setComp (preset, -36.0f, 0, 1.1f, 8.0f);
        setEq (preset, 6.0f, 5.0f, 3600.0f, 1.0f, 0.0f);
        setEarly (preset, ReverbType::earlyRandom, 2.6f, 3.0f, 7.0f, 43.0f, 3.0f);
        preset.ctrl2 = { ControllerTarget::revMix, 0.0f, 1.0f };
        presets.push_back (preset);
    }

    {
        auto preset = makeManualPreset (45, "Echo Rhythm", false);
        setComp (preset, -36.0f, 0, 1.1f, 8.0f);
        setEq (preset, 1.0f, -3.0f, 500.0f, 10.0f, 0.0f);
        setFlanger (preset, 1.5f, 70.0f, 1.2f, 79.0f, 50.0f, 0.0f);
        setSerialReverbDelay (preset, ReverbType::delayIntoReverb, 180.0f, 360.0f, 1.0f, 50.0f, 50.0f, 3.2f, 42.0f, 6.0f);
        preset.ctrl2 = { ControllerTarget::revMix, 0.0f, 1.0f };
        presets.push_back (preset);
    }

    {
        auto preset = makeManualPreset (46, "Symphonic Hall", false);
        setComp (preset, -30.0f, 0, 1.6f, 12.0f);
        setEq (preset, 5.0f, -3.0f, 500.0f, 4.0f, -3.0f);
        setSymphonic (preset, 1.0f, 92.0f, 48.0f, 0.0f);
        setParallelReverbDelay (preset, 190.0f, 380.0f, 29.0f, 56.0f, 64.0f, 59.0f, 2.0f);
        preset.ctrl2 = { ControllerTarget::revMix, 0.0f, 1.0f };
        presets.push_back (preset);
    }

    {
        auto preset = makeManualPreset (47, "Horror House", true);
        setDist (preset, 100.0f, -48.0f, 16000.0f, true, -16.0f);
        setEq (preset, 4.0f, 5.0f, 4000.0f, 0.0f, 0.0f);
        setFlanger (preset, 0.3f, 87.0f, 1.3f, 43.0f, 50.0f, 0.0f);
        setSerialReverbDelay (preset, ReverbType::reverbIntoDelay, 120.0f, 126.0f, 43.0f, 50.0f, 50.0f, 2.3f, 15.0f, 0.0f);
        preset.ctrl2 = { ControllerTarget::modMix, 0.0f, 1.0f };
        presets.push_back (preset);
    }

    {
        auto preset = makeManualPreset (48, "Sitar", false);
        setComp (preset, -15.0f, 3, 7.0f, 1.0f);
        setDist (preset, 0.0f, -80.0f, 16000.0f, true, 1.0f);
        setEq (preset, -10.0f, 15.0f, 4500.0f, 0.0f, -2.0f);
        setFlanger (preset, 0.2f, 11.0f, 9.1f, 97.0f, 36.0f, -3.0f);
        setReverb (preset, ReverbType::reverbPlate, 3.0f, 10.0f, 43.0f, 58.0f, 4.0f);
        preset.ctrl2 = { ControllerTarget::revMix, 0.0f, 1.0f };
        presets.push_back (preset);
    }

    {
        auto preset = makeManualPreset (49, "Staccato Vibe", true);
        setComp (preset, -15.0f, 3, 1.8f, 0.0f);
        setEq (preset, 4.0f, -10.0f, 800.0f, 7.0f, 2.0f);
        setSymphonic (preset, 3.0f, 77.0f, 100.0f, 2.0f);
        setDelayLike (preset, ReverbType::delay, 471.0f, 467.0f, 20.0f, 50.0f, 11.0f, 5.0f);
        preset.ctrl2 = { ControllerTarget::modMix, 0.0f, 1.0f };
        presets.push_back (preset);
    }

    {
        auto preset = makeManualPreset (50, "Sweep Gate", true);
        setComp (preset, -20.0f, 3, 1.2f, 0.0f);
        setDist (preset, 50.0f, -64.0f, 16000.0f, true, -10.0f);
        setTremolo (preset, 0.6f, 100.0f, 8.0f, 100.0f, 5.0f);
        setEarly (preset, ReverbType::earlyHall, 18.0f, 10.0f, 2.0f, 66.0f, 4.0f);
        preset.ctrl2 = { ControllerTarget::modMix, 0.0f, 1.0f };
        presets.push_back (preset);
    }

    {
        auto preset = makeManualPreset (51, "Monk Akka!", true);
        setDist (preset, 96.0f, -52.0f, 16000.0f, true, -7.0f);
        setEq (preset, -2.0f, 7.0f, 4000.0f, 5.0f, 0.0f);
        setFlanger (preset, 1.5f, 84.0f, 10.0f, 35.0f, 50.0f, 0.0f);
        setDelayLike (preset, ReverbType::delay, 715.0f, 468.0f, 66.0f, 50.0f, 62.0f, -3.0f);
        preset.ctrl2 = { ControllerTarget::modMix, 0.0f, 1.0f };
        presets.push_back (preset);
    }

    {
        auto preset = makeManualPreset (52, "Straight Bass", false);
        setComp (preset, -26.0f, 3, 1.0f, 2.0f);
        setEq (preset, 8.0f, -8.0f, 800.0f, 1.0f, 0.0f);
        setSymphonic (preset, 0.7f, 82.0f, 100.0f, 5.0f);
        setEarly (preset, ReverbType::earlyRandom, 1.9f, 3.0f, 10.0f, 40.0f, 4.0f);
        preset.ctrl2 = { ControllerTarget::revMix, 0.0f, 1.0f };
        presets.push_back (preset);
    }

    {
        auto preset = makeManualPreset (53, "Slap Bass", false);
        setComp (preset, -24.0f, 2, 1.0f, 4.0f);
        setEq (preset, 6.0f, -4.0f, 800.0f, 3.0f, 4.0f);
        setSymphonic (preset, 1.4f, 80.0f, 100.0f, -3.0f);
        preset.ctrl2 = { ControllerTarget::modMix, 0.0f, 1.0f };
        presets.push_back (preset);
    }

    {
        auto preset = makeManualPreset (54, "Fretless Bass", false);
        setComp (preset, -20.0f, 3, 3.5f, 0.0f);
        setDist (preset, 0.0f, -78.0f, 16000.0f, true, 0.0f);
        setEq (preset, 6.0f, 8.0f, 800.0f, 3.0f, 0.0f);
        setSymphonic (preset, 1.7f, 50.0f, 100.0f, 0.0f);
        setReverb (preset, ReverbType::reverbHall, 2.0f, 2.0f, 80.0f, 24.0f, 2.0f);
        preset.ctrl2 = { ControllerTarget::revMix, 0.0f, 1.0f };
        presets.push_back (preset);
    }

    {
        auto preset = makeManualPreset (55, "Trad. Bass", false);
        setComp (preset, -20.0f, 2, 2.2f, 0.0f);
        setEq (preset, 8.0f, 0.0f, 1000.0f, 3.0f, 0.0f);
        setSymphonic (preset, 0.7f, 50.0f, 40.0f, 0.0f);
        setReverb (preset, ReverbType::reverbRoom, 2.6f, 8.0f, 30.0f, 20.0f, -3.0f);
        preset.ctrl2 = { ControllerTarget::revMix, 0.0f, 1.0f };
        presets.push_back (preset);
    }

    {
        auto preset = makeManualPreset (56, "Sax Solo", false);
        setComp (preset, -34.0f, 3, 1.1f, 8.0f);
        setEq (preset, 5.0f, 2.0f, 800.0f, 3.0f, 4.0f);
        setSerialReverbDelay (preset, ReverbType::delayIntoReverb, 40.0f, 380.0f, 40.0f, 50.0f, 25.0f, 2.6f, 20.0f, 0.0f);
        preset.ctrl2 = { ControllerTarget::revMix, 0.0f, 1.0f };
        presets.push_back (preset);
    }

    {
        auto preset = makeManualPreset (57, "Vocal Reverb", false);
        setComp (preset, -33.0f, 3, 1.1f, 17.0f);
        setEq (preset, -3.0f, -4.0f, 5600.0f, 0.0f, 2.0f);
        setReverb (preset, ReverbType::reverbVocal, 3.4f, 8.0f, 42.0f, 100.0f, -2.0f);
        preset.ctrl2 = { ControllerTarget::revMix, 0.0f, 1.0f };
        presets.push_back (preset);
    }

    {
        auto preset = makeManualPreset (58, "Drum Gate/Rev", false);
        setComp (preset, -13.0f, 3, 18.0f, 0.0f);
        setEq (preset, 5.0f, -4.0f, 800.0f, -7.0f, 0.0f);
        setEarly (preset, ReverbType::earlyReverse, 2.0f, 3.0f, 50.0f, 100.0f, 0.0f);
        preset.ctrl2 = { ControllerTarget::revMix, 0.0f, 1.0f };
        presets.push_back (preset);
    }

    {
        auto preset = makeManualPreset (59, "Tight Snare", false);
        setComp (preset, -20.0f, 3, 18.0f, 0.0f);
        setEq (preset, 4.0f, -4.0f, 2000.0f, -4.0f, 0.0f);
        setReverb (preset, ReverbType::reverbPlate, 1.1f, 5.0f, 30.0f, 100.0f, 0.0f);
        preset.ctrl2 = { ControllerTarget::revMix, 0.0f, 1.0f };
        presets.push_back (preset);
    }

    {
        auto preset = makeManualPreset (60, "Rock Drums", false);
        setComp (preset, -20.0f, 3, 5.0f, 4.0f);
        setEq (preset, 7.0f, -3.0f, 4000.0f, 0.0f, 0.0f);
        setReverb (preset, ReverbType::reverbRoom, 1.1f, 5.0f, 50.0f, 100.0f, 0.0f);
        preset.ctrl2 = { ControllerTarget::revMix, 0.0f, 1.0f };
        presets.push_back (preset);
    }

    return presets;
}
} // namespace

const std::vector<Preset>& getFactoryPresets()
{
    static const auto presets = buildFactoryPresets();
    return presets;
}

Preset makeInitialPreset()
{
    Preset preset;
    preset.programNumber = 0;
    preset.name = "Initial Data";
    preset.transcriptionStatus = "Neutral initial program.";
    preset.stages.compOn = false;
    preset.stages.distOn = false;
    preset.stages.eqOn = false;
    preset.stages.modOn = false;
    preset.stages.revOn = false;
    preset.stages.revBeforeMod = false;
    preset.comp.thresholdDb = -24.0f;
    preset.comp.ratioIndex = 0;
    preset.comp.attackMs = 5.0f;
    preset.comp.levelDb = 0.0f;
    preset.mod.type = ModType::chorus;
    preset.rev.type = ReverbType::reverbHall;
    preset.rev.mix = 0.0f;
    preset.mod.mix = 0.0f;
    preset.ctrl1 = { ControllerTarget::volume, 0.0f, 1.0f };
    preset.ctrl2 = { ControllerTarget::none, 0.0f, 1.0f };
    return preset;
}

Preset makeUserPreset (int programNumber)
{
    auto preset = makeInitialPreset();
    preset.programNumber = programNumber;
    preset.name = "User " + juce::String (programNumber);
    preset.transcriptionStatus = "User RAM slot.";
    return preset;
}

juce::StringArray getProgramNames()
{
    juce::StringArray names;
    names.add ("00 Initial Data");
    for (const auto& preset : getFactoryPresets())
        names.add (juce::String (preset.programNumber).paddedLeft ('0', 2) + " " + preset.name);
    for (int program = 61; program <= 90; ++program)
        names.add (juce::String (program).paddedLeft ('0', 2) + " User " + juce::String (program));
    return names;
}

juce::StringArray getModTypeNames()
{
    return { "Chorus", "Flanger", "Symphonic", "Tremolo" };
}

juce::StringArray getReverbTypeNames()
{
    return {
        "Rhl Reverb Hall",
        "Rrm Reverb Room",
        "Rvc Reverb Vocal",
        "Rpl Reverb Plate",
        "Ehl Early Hall",
        "Erd Early Random",
        "Erv Early Reverse",
        "Epl Early Plate",
        "Dly Delay",
        "Ech Echo",
        "R+D Reverb + Delay",
        "R->D Reverb -> Delay",
        "D->R Delay -> Reverb"
    };
}

juce::StringArray getControllerTargetNames()
{
    return {
        "None",
        "Volume",
        "Comp:LVL",
        "Dist:DST",
        "EQ:MiG",
        "Sym:MIX",
        "Mod:SPEED",
        "Rev:MIX",
        "Delay:FB",
        "Rev:RVT"
    };
}

} // namespace se500
